#ifndef _GAME_SETBUBBLEGHOSTPOINTTIER
#define _GAME_SETBUBBLEGHOSTPOINTTIER

#include <dolphin/types.h>

/* `index` is s32-wide although only its low byte is stored (extraData+0x28):
 * the caller forwards a raw argSlot word. */
void SetBubbleGhostPointTier(void *actor, s32 index);

/* Two rows of 4 s16 values: {150, 100, 70, 50}, {200, 150, 100, 70}
 * (game/BubbleGhost.c). */
extern s16 kBubbleGhostPointTable[2][4];

#endif
