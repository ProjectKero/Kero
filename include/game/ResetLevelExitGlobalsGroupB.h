#ifndef _GAME_RESETLEVELEXITGLOBALSGROUPB
#define _GAME_RESETLEVELEXITGLOBALSGROUPB

#include <dolphin/types.h>

extern s32 lbl_8029C0B4;
extern s32 lbl_8029C0B0;
#include "game/Actor.h"

void ResetLevelExitFlags(void);
s32 ResetActorCounterByte0x1EToOne_1(Actor *actor);

#endif
