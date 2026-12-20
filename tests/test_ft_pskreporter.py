"""Host tests. A local callback captures every IPFIX datagram; no sockets."""
from ctypes import (CDLL, CFUNCTYPE, POINTER, Structure, c_char_p, c_int,
                    c_size_t, c_uint, c_uint8, c_uint32, c_void_p, string_at)
from pathlib import Path
from shutil import which
from struct import unpack_from
from subprocess import run
from tempfile import TemporaryDirectory
from unittest import TestCase

ROOT = Path(__file__).resolve().parents[1]
UTC = 1797739200
SESSION = 0x12345678
DELAY = 300 + SESSION % 31
SEND = CFUNCTYPE(c_int, c_void_p, c_void_p, c_size_t)


class Slot(Structure):
    _fields_ = [('dial_hz', c_uint32), ('utc', c_uint32),
                ('mode', c_uint8), ('valid', c_uint8)]


def packet(data, previous=None):
    """Independent IPFIX set/template decoder; validate lengths and padding."""
    version, length, exported, sequence, session = unpack_from('!HHIII', data)
    assert version == 10 and length == len(data) <= 1400
    templates = dict(previous or {})
    new_templates = 0
    receiver, spots = [], []
    pos = 16
    while pos < len(data):
        setid, n = unpack_from('!HH', data, pos)
        assert n >= 4 and n % 4 == 0 and pos+n <= len(data)
        end, p = pos+n, pos+4
        if setid in (2, 3):
            template, count = unpack_from('!HH', data, p)
            p += 4
            if setid == 3:
                scope, = unpack_from('!H', data, p)
                assert scope == 1
                p += 2
            fields = []
            for _ in range(count):
                eid, size = unpack_from('!HH', data, p)
                p += 4
                if eid & 0x8000:
                    pen, = unpack_from('!I', data, p)
                    assert pen == 30351
                    eid &= 0x7fff
                    p += 4
                else:
                    assert eid == 150
                fields.append((eid, size))
            templates[template] = fields
            new_templates += 1
        else:
            assert setid in templates
            fields = templates[setid]
            while p < end and end-p > 3:
                row = {}
                for eid, size in fields:
                    if size == 65535:
                        size = data[p]
                        p += 1
                        assert size < 255
                        row[eid] = data[p:p+size].decode('ascii')
                    else:
                        row[eid] = int.from_bytes(data[p:p+size], 'big', signed=eid == 6)
                    p += size
                    assert p <= end
                (spots if 1 in row else receiver).append(row)
        assert 0 <= end-p <= 3 and not any(data[p:end])
        pos = end
    assert len(receiver) == 1 and spots
    return exported, sequence, session, receiver[0], spots, new_templates, templates


class PskReporterTests(TestCase):
    @classmethod
    def setUpClass(cls):
        if not which('gcc'):
            from unittest import SkipTest
            raise SkipTest('gcc not installed')
        cls.tmp = TemporaryDirectory()
        path = Path(cls.tmp.name)
        src = ROOT / 'samples/ftx'
        wrapper = path / 'wrap.c'
        wrapper.write_text('#include "pskreporter.h"\n'
                           'static struct pskr_state state;\n'
                           'void *state_ptr(void) { return &state; }\n'
                           'unsigned state_size(void) { return sizeof state; }\n')
        lib = path / 'pskr.so'
        run(['gcc', '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror',
             '-pedantic', '-shared', '-fPIC', '-fsanitize=undefined',
             '-fno-sanitize-recover=all', '-I', str(src),
             str(src/'pskreporter.c'), str(wrapper), '-o', str(lib)], check=True)
        cls.lib = CDLL(str(lib))
        cls.lib.state_ptr.restype = c_void_p
        cls.lib.state_size.restype = c_uint
        cls.lib.pskr_init.argtypes = [c_void_p, c_uint32]
        cls.lib.pskr_configure.argtypes = [c_void_p, c_int, c_char_p, c_char_p]
        cls.lib.pskr_network.argtypes = [c_void_p, c_int]
        cls.lib.pskr_ft_row.argtypes = [c_void_p, POINTER(Slot), c_char_p, c_size_t,
                                      c_int, c_uint, c_int, c_int, c_int, c_uint32]
        cls.lib.pskr_poll.argtypes = [c_void_p, c_uint32, c_uint32, SEND, c_void_p]

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def setUp(self):
        self.p = self.lib.state_ptr()
        self.lib.pskr_init(self.p, SESSION)
        self.datagrams = []
        self.fail = False

        @SEND
        def send(_, data, n):
            self.datagrams.append(string_at(data, n))
            return int(not self.fail)
        self.send = send
        self.lib.pskr_network(self.p, 1)
        self.enable()

    def enable(self, enabled=1, call=b'da0test', grid=b'JO31aa'):
        return self.lib.pskr_configure(self.p, enabled, call, grid)

    def row(self, text=b'CQ DL1ABC JO31', sender=3, grid=11,
            dial=14074000, utc=UTC, mode=0, valid=1, assisted=0,
            audio=1234, snr=-17, now=0, cap=None):
        slot = Slot(dial, utc, mode, valid)
        return self.lib.pskr_ft_row(self.p, slot, text, len(text)+1 if cap is None else cap,
                                    sender, grid, assisted, audio, snr, now)

    def poll(self, now, utc=None):
        return self.lib.pskr_poll(self.p, now, UTC+now if utc is None else utc,
                                  self.send, None)

    def test_exact_ipfix_fields_and_batched_timing(self):
        self.assertEqual(self.row(), 1)
        self.assertEqual(self.row(b'DL1ABC G1XYZ RR73', sender=7, grid=14, snr=5), 1)
        self.assertEqual(self.poll(DELAY-1), 0)
        self.assertEqual(self.poll(DELAY), 2)
        exported, seq, session, receiver, spots, templates, _ = packet(self.datagrams[0])
        self.assertEqual((exported, seq, session, templates), (UTC+DELAY, 0, SESSION, 2))
        self.assertEqual(receiver[2], 'DA0TEST')
        self.assertEqual(receiver[4], 'JO31AA')
        self.assertIn('BI1BIF', receiver[8])
        self.assertEqual(spots[0], {1:'DL1ABC', 5:14075234, 6:-17, 10:'FT8',
                                    11:1, 3:'JO31', 150:UTC})
        self.assertEqual(spots[1][1], 'G1XYZ')
        self.assertEqual(spots[1][3], '')
        self.assertEqual(spots[1][6], 5)

    def test_mode_band_and_frequency_snapshot(self):
        self.assertEqual(self.row(), 1)
        self.assertEqual(self.row(audio=1300), 0)
        self.assertEqual(self.row(mode=1, dial=14080000, utc=UTC+7), 1)
        self.assertEqual(self.row(dial=7074000, utc=UTC+15), 1)
        self.assertEqual(self.poll(DELAY), 3)
        spots = packet(self.datagrams[0])[4]
        self.assertEqual([(s[5], s[10], s[150]) for s in spots],
                         [(14075234,'FT8',UTC), (14081234,'FT4',UTC+7),
                          (7075234,'FT8',UTC+15)])
        self.assertEqual(self.row(now=DELAY+1, utc=UTC+DELAY+1), 0)
        self.assertEqual(self.row(now=DELAY+3600, utc=UTC+DELAY+3600), 1)

    def test_consent_identity_and_network(self):
        self.assertEqual(self.row(), 1)
        self.assertEqual(self.enable(0), 0)
        self.assertEqual(self.poll(DELAY), 0)
        self.assertEqual(self.row(), 0)
        self.assertEqual(self.enable(grid=b'XX99'), 0)
        self.assertEqual(self.enable(call=b'TEST'), 0)
        self.assertEqual(self.enable(), 1)
        self.assertEqual(self.row(), 1)
        self.lib.pskr_network(self.p, 0)
        self.assertEqual(self.row(), 0)
        self.assertEqual(self.poll(DELAY), 0)
        self.lib.pskr_network(self.p, 1)
        self.assertEqual(self.poll(DELAY), 0)
        self.assertEqual(self.row(now=DELAY, utc=UTC+DELAY), 1)
        self.assertEqual(self.enable(call=b'DA1TEST'), 1)
        self.assertEqual(self.poll(2*DELAY), 0)
        self.assertFalse(self.datagrams)

    def test_reject_invalid_decodes(self):
        for kwargs in (
            dict(sender=-1), dict(sender=4), dict(sender=500), dict(valid=0),
            dict(assisted=1), dict(audio=-1), dict(audio=4001), dict(snr=-128),
            dict(mode=2), dict(utc=10), dict(dial=0xffffffff),
            dict(dial=118000000), dict(cap=2),
            dict(text=b'CQ <...> JO31'), dict(text=b'CQ NOPE JO31'),
            dict(text=b'CQ DA0TEST JO31'), dict(text=b'CQ DL1//ABC JO31'),
        ):
            with self.subTest(kwargs=kwargs):
                self.assertEqual(self.row(**kwargs), 0)
        self.assertEqual(self.poll(DELAY), 0)
        self.assertEqual(self.row(b'CQ DX DL1ABC JO31', sender=6, grid=14), 1)
        self.assertEqual(self.poll(DELAY), 1)
        self.assertEqual(packet(self.datagrams[0])[4][0][1], 'DL1ABC')

    def test_retry_and_sequence(self):
        self.row()
        self.fail = True
        self.assertEqual(self.poll(DELAY), -1)
        self.assertEqual(self.poll(DELAY+59), 0)
        self.fail = False
        self.assertEqual(self.poll(DELAY+60), 1)
        self.assertEqual(packet(self.datagrams[0])[1], 0)
        self.assertEqual(packet(self.datagrams[1])[1], 0)
        self.row(b'CQ DL2ABC JO31', now=DELAY+61, utc=UTC+DELAY+61)
        self.assertEqual(self.poll(2*DELAY+61), 1)
        self.assertEqual(packet(self.datagrams[2])[1], 1)

    def test_stale_and_future_records(self):
        self.row()
        self.assertEqual(self.poll(601), 0)
        self.row(now=1000, utc=UTC+5000)
        self.assertEqual(self.poll(1000+DELAY), 0)
        self.assertFalse(self.datagrams)

    def test_timer_wraparound(self):
        start = 0xfffffff0
        self.row(now=start, utc=UTC)
        self.assertEqual(self.poll((start+DELAY-1)&0xffffffff, UTC+DELAY-1), 0)
        self.assertEqual(self.poll((start+DELAY)&0xffffffff, UTC+DELAY), 1)

    def test_templates_first_three_then_hourly_and_reconnect(self):
        templates = None
        for i in range(5):
            now = i*400
            self.assertEqual(self.row(f'CQ DL{i}ABC JO31'.encode(), now=now,
                                      utc=UTC+now), 1)
            self.assertEqual(self.poll(now+DELAY), 1)
            decoded = packet(self.datagrams[-1], templates)
            self.assertEqual(decoded[5], 2 if i<3 else 0)
            templates = decoded[6]
        now = 5000
        self.row(b'CQ DL9ABC JO31', now=now, utc=UTC+now)
        self.assertEqual(self.poll(now+DELAY), 1)
        self.assertEqual(packet(self.datagrams[-1])[5], 2)
        self.lib.pskr_network(self.p, 0)
        self.lib.pskr_network(self.p, 1)
        now += 400
        self.row(b'CQ DL8ABC JO31', now=now, utc=UTC+now)
        self.assertEqual(self.poll(now+DELAY), 1)
        self.assertEqual(packet(self.datagrams[-1])[5], 2)

    def test_capacity_and_packet_size(self):
        for i in range(64):
            # longest accepted call, six-character grid, worst-case record size
            self.assertEqual(self.row(f'CQ DL{i:02d}ABCDEFG JO31AA'.encode(), grid=16), 1)
        self.assertEqual(self.row(), 0)
        n = self.poll(1)  # early only because the datagram is actually full
        self.assertGreater(n, 0)
        decoded = packet(self.datagrams[-1])
        self.assertEqual(len(decoded[4]), n)
        self.assertLessEqual(len(self.datagrams[-1]), 1400)
        self.assertEqual(self.poll(2), 0)
        self.assertEqual(self.poll(DELAY+1), 64-n)

    def test_memory_bound(self):
        self.assertLessEqual(self.lib.state_size(), 10000)

    def test_dedup_cache_is_bounded_without_evicting_recent_calls(self):
        for batch in range(4):
            now = batch*400
            for i in range(64):
                call = f'CQ DL{batch*64+i:03d}XYZ JO31'.encode()
                self.assertEqual(self.row(call, grid=15, now=now, utc=UTC+now), 1)
            sent = self.poll(now+1)
            self.assertGreater(sent, 0)
            self.assertEqual(self.poll(now+DELAY+1), 64-sent)
        now = 1600
        self.assertEqual(self.row(b'CQ DL999XYZ JO31', grid=15,
                                  now=now, utc=UTC+now), 1)
        self.assertEqual(self.poll(now+DELAY), 0)
        self.assertEqual(self.row(b'CQ DL000XYZ JO31', grid=15,
                                  now=now, utc=UTC+now), 0)

    def test_loopback_udp_datagram(self):
        # Real local UDP socket; never connect to the external reporting server.
        from socket import socket, AF_INET, SOCK_DGRAM
        with socket(AF_INET, SOCK_DGRAM) as receiver, socket(AF_INET, SOCK_DGRAM) as sender:
            receiver.bind(('127.0.0.1', 0))
            receiver.settimeout(1)
            sender.connect(receiver.getsockname())

            @SEND
            def send(_, data, length):
                return int(sender.send(string_at(data, length)) == length)

            self.assertEqual(self.row(), 1)
            self.assertEqual(self.lib.pskr_poll(self.p, DELAY, UTC+DELAY,
                                               send, None), 1)
            data, peer = receiver.recvfrom(1400)
            self.assertEqual(peer[0], '127.0.0.1')
            self.assertEqual(packet(data)[4][0][1], 'DL1ABC')
