#ifndef _GAME_SETGADGETPOINTTIER
#define _GAME_SETGADGETPOINTTIER

#include <dolphin/types.h>

/* `index` is s32-wide although only its low byte is stored (extraData+0x28):
 * the caller forwards a raw argSlot word. */
void SetGadgetPointTier(void *actor, s32 index);

/* Two rows of 4 s16 values: {150, 100, 70, 50}, {200, 150, 100, 70}
 * (game/sweep_data/sweep_data_8016A5F8.c). */
extern s16 kGadgetPointTable[2][4];

#endif
