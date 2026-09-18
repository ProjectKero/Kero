#ifndef GAME_MAYBEINITSLOTPRIORITYTRACKING
#define GAME_MAYBEINITSLOTPRIORITYTRACKING

#include <dolphin/types.h>

/* Real 0-arg signature ground-truth-confirmed via this function's own
 * sole real caller (0x80109db8, in a still-unclaimed gap): it's called
 * back-to-back right after fn_80111BEC/fn_80111C54
 * (`bl fn_80111BEC; bl fn_80111C54; bl MaybeInitSlotPriorityTracking`), with no register
 * setup before the call - a 3rd sibling one-time init routine. */
void MaybeInitSlotPriorityTracking(void);

#endif
