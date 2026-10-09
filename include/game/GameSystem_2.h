#ifndef GAME_GAMESYSTEM_2_H
#define GAME_GAMESYSTEM_2_H

#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameSystem.h"

void InitPadSystem(int unused);
PadSlot *UpdatePadSystem(s32 port);
void UpdatePadSlot(PADStatus *status, PadSlot *slot);

#endif
