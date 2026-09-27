#ifndef _GAME_NOP_800AA830
#define _GAME_NOP_800AA830

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* Real canonical signature is 3-arg - the function is a total no-op
 * regardless, but its sole real caller (game/RenderSlotItems.c)
 * genuinely sets up 3 real (non-garbage) arguments before calling it,
 * the widest available evidence for its true historical signature. */
void Nop_800AA830(CollisionNode *node, void *item, u32 drawHandle);

#endif
