#ifndef GAME_ADDPLAYERSLOTFLOATDELTA
#define GAME_ADDPLAYERSLOTFLOATDELTA

#include <dolphin/types.h>

void AddPlayerSlotFloatDelta(s32 index, f32 delta);
/* Ends item `id` if it is the active one (g_levelData->activeItem); returns whether it did. */
s32 CancelActiveItem(s32 id);

#endif
