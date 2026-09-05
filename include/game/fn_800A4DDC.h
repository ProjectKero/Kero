#ifndef _GAME_FN_800A4DDC
#define _GAME_FN_800A4DDC

#include <dolphin/types.h>

/* Still-unclaimed (0xFC bytes) - real 10-arg signature (entry pointer + 8
 * SinCosPoly-rotated corner coordinates + 1 scale float) confirmed via its
 * sole real caller (game/ShopStateUpdate.c, a rotating-background-quad
 * spawner) - corrected from an earlier "11-arg" guess (7 corners + 3
 * trailing floats) that was itself an unconfirmed m2c call-site
 * misattribution: real disasm has exactly 8 `fctiwz` int conversions (the
 * 8th spills to the caller's outgoing-arg stack slot, r1+0x8, since only 8
 * GPRs - r3..r10 - are available for the pointer + 8 ints), and ends with
 * NO further float-register setup beyond the one `fmr f1, <scale>` done
 * far earlier - the 3 "extra" floats a prior pass guessed (sinScaled,
 * sumA, tiltPlus) were just live leftover registers at the call site, the
 * same "grabbed a live-but-unread register" bug class as this file's other
 * 2 confirmed misattributions. Per-arg meaning unconfirmed. */
void fn_800A4DDC(void *entry, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, f32 scale);

#endif
