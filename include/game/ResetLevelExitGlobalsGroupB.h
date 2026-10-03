#ifndef _GAME_RESETLEVELEXITGLOBALSGROUPB
#define _GAME_RESETLEVELEXITGLOBALSGROUPB

#include <dolphin/types.h>

extern s32 g_actorCode03KindOneCount;
extern s32 g_actorCode03KindTwoCount;
#include "game/Actor.h"

void ResetLevelExitFlags(void);
s32 ResetActorCounterByte0x1EToOne_1(Actor *actor);

#endif
