/* PSKReporter sender core. No radio, UI or socket dependency. */
#ifndef IC705_PSKREPORTER_H
#define IC705_PSKREPORTER_H
#include <stddef.h>
#include <stdint.h>

#define PSKR_HOST "report.pskreporter.info"
#define PSKR_PORT 4739
enum { PSKR_QUEUE = 64, PSKR_RECENT = 256, PSKR_PACKET = 1400 };
enum { PSKR_FT8 = 0, PSKR_FT4 = 1 };

struct pskr_slot {
    uint32_t dial_hz;    /* actual on-air USB dial at RX slot capture */
    uint32_t utc;        /* UTC epoch second INSIDE the received slot */
    uint8_t mode, valid; /* must be invalid after retune/clock loss */
};
struct pskr_spot {
    uint32_t frequency, utc, seen;
    char call[12], grid[7];
    int8_t snr;
    uint8_t mode, band;
};
struct pskr_recent {
    uint32_t seen;
    char call[12];
    uint8_t mode, band, used;
};
struct pskr_state {
    struct pskr_spot queue[PSKR_QUEUE];
    struct pskr_recent recent[PSKR_RECENT];
    uint8_t packet[PSKR_PACKET];
    char call[12], grid[7];
    uint32_t session, sequence, next_flush, retry_at, last_template;
    unsigned count, packets, enabled, online, scheduled, retry;
};

/* All APIs run in one owning worker, never in the audio interrupt.
   now is monotonic seconds (wrap-safe); utc is UTC epoch seconds.
   Caller supplies a nonzero, random per-session ID. */
void pskr_init(struct pskr_state *, uint32_t session);
int pskr_configure(struct pskr_state *, int enabled, const char *call,
                   const char *grid);
void pskr_network(struct pskr_state *, int online);
/* Decode metadata, NOT a guess based on a line of free text.
   sender is the sender token offset, grid_pos is grid offset + 1.
   Assisted decodes and missing SNR are deliberately not reported. */
int pskr_ft_row(struct pskr_state *, const struct pskr_slot *,
                const char *text, size_t text_capacity, int sender,
                unsigned grid_pos, int assisted, int audio_hz, int snr,
                uint32_t now);
/* send must return 1 for a complete datagram accepted by the independent
   UDP socket, otherwise 0. No partial datagrams or blocking RX calls.
   Keep the same source port; call pskr_network(0) on transport loss.
   No network operation is attempted when disabled/offline. */
typedef int (*pskr_send_fn)(void *, const uint8_t *, size_t);
int pskr_poll(struct pskr_state *, uint32_t now, uint32_t utc,
              pskr_send_fn send, void *arg);
#endif
