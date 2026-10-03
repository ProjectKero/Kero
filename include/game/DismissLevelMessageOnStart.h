#ifndef _GAME_DISMISSLEVELMESSAGEONSTART
#define _GAME_DISMISSLEVELMESSAGEONSTART

#include <dolphin/types.h>
#include "game/GameSystem.h"

struct LevelData;
void DismissLevelMessageOnStart(struct LevelData *level, PadSlot *activePad);
s32 IsLevelMessageHoldingDispatch(struct LevelData *level, PadSlot *pad, f32 dt);

#endif
