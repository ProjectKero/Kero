#ifndef _GAME_FN_800C5A74
#define _GAME_FN_800C5A74

#include <dolphin/types.h>

/* Real 2-arg signature (a 2nd m2c-inferred pointer arg was a spurious
 * argument-count bug, fixed by hand - see game/PicwickState.c's own
 * comment on its real caller). See src/game/fn_800C5A74.c for the full
 * writeup. */
void fn_800C5A74(void *dst, f32 value);

/* The "fade DOWN" mirror of fn_800C5A74 above, address-contiguous and
 * defined in the same file - see src/game/fn_800C5A74.c's own comment on
 * fn_800C5A2C for the full writeup. */
void fn_800C5A2C(void *dst, f32 value);

#endif
