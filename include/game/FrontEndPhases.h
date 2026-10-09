#ifndef GAME_FRONTENDPHASES_H
#define GAME_FRONTENDPHASES_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/FrontEndState.h"
#include "game/MainMenuState.h"
#include "game/FrontEnd.h"
#include "game/FrontEndLayout.h"

s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

#endif
