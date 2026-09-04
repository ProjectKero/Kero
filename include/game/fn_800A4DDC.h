#ifndef _GAME_FN_800A4DDC
#define _GAME_FN_800A4DDC

#include <dolphin/types.h>

/* Still-unclaimed (0xFC bytes) - real 11-arg signature confirmed via its
 * sole real caller (game/ShopStateUpdate.c, a rotating-background-quad
 * spawner), per-arg meaning unconfirmed. */
void fn_800A4DDC(void *entry, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, f32 scale, f32 dx, f32 dCenterY, f32 dRight);

#endif
