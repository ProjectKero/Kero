#ifndef _GAME_CHAMPIONLEVELSTATE
#define _GAME_CHAMPIONLEVELSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameState.h"

/* The sound bank each character's voice lives in, indexed by character id. */
extern u8 g_characterVoiceBanks[20];

s32 SetupLevelStateTurn(LevelData *arg0, PadSlot *arg1, f32 dt);

#endif
