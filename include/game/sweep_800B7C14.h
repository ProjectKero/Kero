#ifndef _GAME_SWEEP_800B7C14
#define _GAME_SWEEP_800B7C14

#include <dolphin/types.h>

/* Real definition (game/sweep/sweep_800B7C14.c) returns void - its sole
 * real caller (game/UpdateGroundProbeMovementState.c) never uses a
 * return value from this call either. */
void fn_800B7C14(f32 *arg0, f32 *arg1, f32 farg0);

#endif
