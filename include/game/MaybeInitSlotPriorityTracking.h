#ifndef GAME_MAYBEINITSLOTPRIORITYTRACKING
#define GAME_MAYBEINITSLOTPRIORITYTRACKING

#include <dolphin/types.h>

/* Real 0-arg signature ground-truth-confirmed via this function's own
 * sole real caller (0x80109db8, in a still-unclaimed gap): it's called
 * back-to-back right after fn_80111BEC/vidInit
 * (`bl fn_80111BEC; bl vidInit; bl synthInitAllocationAids`), with no register
 * setup before the call - a 3rd sibling one-time init routine. */
void synthInitAllocationAids(void);

#endif
