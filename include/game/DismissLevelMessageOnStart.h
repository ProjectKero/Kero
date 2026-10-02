#ifndef _GAME_DISMISSLEVELMESSAGEONSTART
#define _GAME_DISMISSLEVELMESSAGEONSTART

#include <dolphin/types.h>
#include "game/GameSystem.h"

void DismissLevelMessageOnStart(void *ctx_, PadSlot *activePad);
s32 IsLevelMessageHoldingDispatch(void *ctx_, PadSlot *pad, f32 dt);

#endif
