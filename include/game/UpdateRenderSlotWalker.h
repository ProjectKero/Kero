#ifndef GAME_UPDATERENDERSLOTWALKER_H
#define GAME_UPDATERENDERSLOTWALKER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

void UpdateRenderSlotWalker(Actor *actor, RenderSlotExtraData *extra, f32 dt);

#endif
