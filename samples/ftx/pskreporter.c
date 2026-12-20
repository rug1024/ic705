/* Independent implementation of the public PSKReporter IPFIX protocol.
   Architecture inspired by SQ6EMM ICAP @SPOT (loader-owned reporting).
   https://pskreporter.info/pskdev.html
   https://github.com/sq6emm/icap-sdk#spotting-pskreporter---spot
   No code from the proprietary/undistributed loader is included. */
#include "pskreporter.h"
#include <string.h>

enum { FLUSH_SECONDS=300, DEDUP_SECONDS=3600, MAX_AGE=600,
       RETRY_SECONDS=60, RECEIVER_ID=0x9992, SENDER_ID=0x9993 };
#define SOFTWARE "IC-705 BI1BIF PSKR prototype"

static int due(uint32_t now, uint32_t when) { return now-when < 0x80000000u; }
static int valid_utc(uint32_t utc) { return utc >= 1577836800u; }
static int letter(char c) { return c >= 'A' && c <= 'Z'; }
static int digit(char c) { return c >= '0' && c <= '9'; }
static char upper(char c) { return c >= 'a' && c <= 'z' ? (char)(c-'a'+'A') : c; }

static int call_copy(char dst[12], const char *s, size_t n)
{
    int letters=0, digits=0;
    if (!s || n<3 || n>11 || s[0]=='/' || s[n-1]=='/') return 0;
    for (size_t i=0;i<n;++i) {
        char c=upper(s[i]);
        if (letter(c)) ++letters;
        else if (digit(c)) ++digits;
        else if (c!='/' || (i && s[i-1]=='/')) return 0;
        dst[i]=c;
    }
    dst[n]=0;
    return letters && digits;
}
static int grid_copy(char dst[7], const char *s, size_t n)
{
    if (!s || (n!=4 && n!=6)) return 0;
    for (size_t i=0;i<n;++i) dst[i]=upper(s[i]);
    dst[n]=0;
    return dst[0]>='A' && dst[0]<='R' && dst[1]>='A' && dst[1]<='R' &&
        digit(dst[2]) && digit(dst[3]) && strcmp(dst,"RR73") &&
        (n==4 || (dst[4]>='A' && dst[4]<='X' && dst[5]>='A' && dst[5]<='X'));
}
static size_t bounded_len(const char *s, size_t max)
{
    size_t i=0;
    if (s) while (i<max && s[i]) ++i;
    return i;
}

/* Frequency grouping for duplicate suppression, not TX permissions. */
static unsigned band_of(uint32_t f)
{
    static const uint32_t bounds[][2] = {
        {1800000,2000000}, {3500000,4000000}, {5000000,5500000},
        {7000000,7300000}, {10100000,10150000}, {14000000,14350000},
        {18068000,18168000}, {21000000,21450000}, {24890000,24990000},
        {28000000,29700000}, {50000000,54000000}, {69000000,75000000},
        {144000000,148000000}, {219000000,225000000}, {420000000,450000000}
    };
    for (unsigned i=0;i<sizeof(bounds)/sizeof(bounds[0]);++i)
        if (f>=bounds[i][0] && f<=bounds[i][1]) return i+1;
    return 0; /* skip unknown bands rather than send an incorrectly grouped report */
}

void pskr_init(struct pskr_state *p, uint32_t session)
{
    memset(p,0,sizeof(*p));
    p->session=session;
}

int pskr_configure(struct pskr_state *p, int enabled, const char *call, const char *grid)
{
    char c[12]={0}, g[7]={0};
    int ok=enabled && p->session &&
        call_copy(c,call,bounded_len(call,sizeof c)) &&
        grid_copy(g,grid,bounded_len(grid,sizeof g));
    if (p->enabled && ok && !strcmp(p->call,c) && !strcmp(p->grid,g)) return 1;
    /* Identity/consent changes invalidate pending reception reports. Preserve
       sequence and session on the same socket, but resend templates. */
    p->count=p->scheduled=p->retry=p->packets=0;
    memset(p->recent,0,sizeof p->recent);
    p->enabled=ok;
    memset(p->call,0,sizeof p->call);
    memset(p->grid,0,sizeof p->grid);
    if (ok) { memcpy(p->call,c,sizeof c); memcpy(p->grid,g,sizeof g); }
    return ok;
}
void pskr_network(struct pskr_state *p, int online)
{
    if (!online) {
        /* Do not upload offline or stale captures after reconnect. */
        p->count=p->scheduled=p->retry=p->packets=0;
    }
    p->online=!!online;
}

int pskr_ft_row(struct pskr_state *p, const struct pskr_slot *slot,
                const char *text, size_t cap, int sender,
                unsigned grid_pos, int assisted, int audio_hz, int snr, uint32_t now)
{
    if (!p->enabled || !p->online || !slot || !slot->valid || !valid_utc(slot->utc) ||
        slot->mode>PSKR_FT4 || assisted || snr < -127 || snr > 127 ||
        !text || !cap || sender<0 || audio_hz<0 || audio_hz>4000 ||
        slot->dial_hz>UINT32_MAX-(unsigned)audio_hz || p->count==PSKR_QUEUE) return 0;
    size_t n=bounded_len(text,cap);
    if (n==cap || (size_t)sender>=n || (sender && text[sender-1]!=' ')) return 0;
    struct pskr_spot s={0};
    size_t k=(size_t)sender;
    while (k<n && text[k]!=' ') ++k;
    if (!call_copy(s.call,text+sender,k-(size_t)sender) || !strcmp(s.call,p->call)) return 0;
    if (grid_pos && grid_pos-1<n && grid_pos-1>=k && text[grid_pos-2]==' ') {
        size_t pos=grid_pos-1;
        if (!grid_copy(s.grid,text+pos,n-pos)) s.grid[0]=0;
    }
    s.frequency=slot->dial_hz+(unsigned)audio_hz; s.utc=slot->utc; s.seen=now;
    s.snr=(int8_t)snr; s.mode=slot->mode; s.band=(uint8_t)band_of(s.frequency);
    if (!s.band) return 0;
    /* An entry still queued is always a duplicate. */
    for (unsigned i=0;i<p->count;++i)
        if (p->queue[i].band==s.band && p->queue[i].mode==s.mode &&
            !strcmp(p->queue[i].call,s.call)) return 0;
    for (unsigned i=0;i<PSKR_RECENT;++i) {
        const struct pskr_recent *r=&p->recent[i];
        if (r->used && now-r->seen<DEDUP_SECONDS && r->mode==s.mode &&
            r->band==s.band && !strcmp(r->call,s.call)) return 0;
    }
    p->queue[p->count++]=s;
    if (!p->scheduled) {
        /* Spread clients starting on the same FT slot across 31 seconds. */
        p->next_flush=now+FLUSH_SECONDS+(p->session%31);
        p->scheduled=1;
    }
    return 1;
}

struct writer { uint8_t *b; size_t n; };
static void byte(struct writer *w, unsigned x) { w->b[w->n++]=(uint8_t)x; }
static void word(struct writer *w, unsigned x) { byte(w,x>>8); byte(w,x); }
static void dword(struct writer *w, uint32_t x) { word(w,x>>16); word(w,x); }
static void at_word(struct writer *w, size_t at, size_t x) {
    w->b[at]=(uint8_t)(x>>8); w->b[at+1]=(uint8_t)x;
}
static void str(struct writer *w, const char *s) {
    size_t n=strlen(s); byte(w,n); memcpy(w->b+w->n,s,n); w->n+=n;
}
static void field(struct writer *w, unsigned id, unsigned len) {
    word(w,0x8000|id); word(w,len); dword(w,30351);
}
static size_t begin_set(struct writer *w, unsigned id) {
    size_t at=w->n; word(w,id); word(w,0); return at;
}
static void end_set(struct writer *w, size_t at) {
    while (w->n%4) byte(w,0);
    at_word(w,at+2,w->n-at);
}
static void templates(struct writer *w)
{
    size_t at=begin_set(w,3);
    word(w,RECEIVER_ID); word(w,3); word(w,1);
    field(w,2,65535); field(w,4,65535); field(w,8,65535);
    end_set(w,at);
    at=begin_set(w,2);
    word(w,SENDER_ID); word(w,7);
    field(w,1,65535); field(w,5,4); field(w,6,1);
    field(w,10,65535); field(w,11,1); field(w,3,65535);
    word(w,150); word(w,4); end_set(w,at);
}
static size_t record_size(const struct pskr_spot *s) {
    return 1+strlen(s->call)+4+1+1+3+1+1+strlen(s->grid)+4;
}
static void record(struct writer *w, const struct pskr_spot *s) {
    str(w,s->call); dword(w,s->frequency); byte(w,(uint8_t)s->snr);
    str(w,s->mode==PSKR_FT4?"FT4":"FT8"); byte(w,1); str(w,s->grid); dword(w,s->utc);
}

static unsigned recent_free(const struct pskr_state *p, uint32_t now)
{
    unsigned free_count=0;
    for (unsigned i=0;i<PSKR_RECENT;++i)
        free_count+=(!p->recent[i].used || now-p->recent[i].seen>=DEDUP_SECONDS);
    return free_count;
}
static void mark_sent(struct pskr_state *p, const struct pskr_spot *s, uint32_t now)
{
    for (unsigned i=0;i<PSKR_RECENT;++i) {
        struct pskr_recent *r=&p->recent[i];
        if (!r->used || now-r->seen>=DEDUP_SECONDS) {
            r->used=1; r->seen=now; r->band=s->band; r->mode=s->mode;
            memcpy(r->call,s->call,sizeof r->call); return;
        }
    }
}
int pskr_poll(struct pskr_state *p, uint32_t now, uint32_t utc,
              pskr_send_fn send, void *arg)
{
    if (!p->enabled || !p->online || !send || !valid_utc(utc)) return 0;
    unsigned kept=0;
    for (unsigned i=0;i<p->count;++i) {
        struct pskr_spot *s=&p->queue[i];
        /* A clock correction invalidates future or stale reports. */
        if (now-s->seen<=MAX_AGE && s->utc<=utc && utc-s->utc<=MAX_AGE)
            p->queue[kept++]=*s;
    }
    p->count=kept;
    if (!kept) { p->scheduled=p->retry=0; return 0; }
    if (p->retry && !due(now,p->retry_at)) return 0;
    unsigned space=recent_free(p,now);
    if (!space) return 0; /* bounded cache: never evict a still-live dedup entry */
    int describe=p->packets<3 || now-p->last_template>=DEDUP_SECONDS;
    struct writer w={p->packet,0};
    word(&w,10); word(&w,0); dword(&w,utc); dword(&w,p->sequence); dword(&w,p->session);
    if (describe) templates(&w);
    size_t at=begin_set(&w,RECEIVER_ID);
    str(&w,p->call); str(&w,p->grid); str(&w,SOFTWARE); end_set(&w,at);
    at=begin_set(&w,SENDER_ID);
    unsigned used=0;
    while (used<p->count && used<space &&
           w.n+record_size(&p->queue[used])+3<=PSKR_PACKET)
        record(&w,&p->queue[used++]);
    if (!used) return 0;
    /* An early flush is allowed only if the next queued report would not fit
       in this datagram, not merely because the conservative cache is full. */
    int full=used<p->count && w.n+record_size(&p->queue[used])+3>PSKR_PACKET;
    if (!full && !due(now,p->next_flush)) return 0;
    end_set(&w,at); at_word(&w,2,w.n);
    if (send(arg,w.b,w.n)!=1) {
        p->retry=1; p->retry_at=now+RETRY_SECONDS;
        return -1;
    }
    p->retry=0;
    for (unsigned i=0;i<used;++i) mark_sent(p,&p->queue[i],now);
    p->sequence+=used; ++p->packets;
    if (describe) p->last_template=now;
    p->count-=used;
    memmove(p->queue,p->queue+used,p->count*sizeof(p->queue[0]));
    p->next_flush=now+FLUSH_SECONDS;
    p->scheduled=p->count!=0;
    return (int)used;
}
