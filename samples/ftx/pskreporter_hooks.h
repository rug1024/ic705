#ifndef IC705_PSKREPORTER_HOOKS_H
#define IC705_PSKREPORTER_HOOKS_H
#include "pskreporter.h"
#include "device_memory.h"

/* Staged integration, intentionally not enabled by either regional build.
   An actual platform must provide the following two nonblocking functions.
   RX_START is invoked on the receive worker at the beginning of a whole
   slot. The platform must resolve the slot's start to UTC epoch (including
   date, midnight rollover and RTC offset), snapshot the true USB dial, and
   return a valid flag only when that information is trustworthy. */
int pskr_platform_snapshot(struct pskr_slot *, unsigned ft4,
                           unsigned slot_id, uint32_t first_sample);
/* Called for each NEW successfully decoded row, not UI repaint/history.
   Must copy values synchronously and never perform socket I/O here. */
void pskr_platform_row(const struct pskr_slot *, const struct DecodedRow *);
/* The reporting worker calls this on its copied row, using its monotonic
   clock. Do not share mutable pskr_state between worker and decoder. */
static inline int pskr_submit_decoded(struct pskr_state *p,
        const struct pskr_slot *slot, const struct DecodedRow *row, uint32_t now)
{
    return pskr_ft_row(p,slot,row->text,sizeof row->text,row->sender,
                      row->grid_pos,row->assisted,row->hz,row->snr,now);
}
/* Internal slot handoff between live_rx.c and station.c. */
void rx_pskr_begin(unsigned ft4, unsigned slot_id, uint32_t first_sample);
#endif
