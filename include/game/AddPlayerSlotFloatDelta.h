#ifndef GAME_ADDPLAYERSLOTFLOATDELTA
#define GAME_ADDPLAYERSLOTFLOATDELTA

#include <dolphin/types.h>

void AddPlayerSlotFloatDelta(s32 index, f32 delta);
/* Clears g_levelData's pending event id when it is `id`; returns whether it did. */
s32 CancelPendingLevelEventId(s32 id);

#endif
