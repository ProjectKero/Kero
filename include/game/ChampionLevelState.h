#ifndef _GAME_CHAMPIONLEVELSTATE
#define _GAME_CHAMPIONLEVELSTATE

#include <dolphin/types.h>

/* The sound bank each character's voice lives in, indexed by character id. */
extern u8 g_characterVoiceBanks[20];

s32 SetupLevelStateTurn(void *arg0, void *arg1);

#endif
