#ifndef _GAME_DRIVERUMBLEMOTOR
#define _GAME_DRIVERUMBLEMOTOR

#include <dolphin/types.h>

/* `a`'s real parameter type is a pointer (game/InitRumbleChannelPattern.c's own
 * 4-entry channel array base) - a plain `!= 0` null check on it
 * compiles to a signed `cmpwi`/`cmplwi` pointer-compare shape, matching
 * ground-truth disasm; `s32` here previously produced the wrong
 * (unsigned scalar) compare form. `b` is loaded but never read inside
 * the function body - confirmed dead via disasm, not a bug; kept in
 * the signature since callers already pass it. */
void DriveRumbleMotor(void *a, s32 b);

#endif
