#ifndef GAME_UPDATEGADGETHANDOFFSTATE_H
#define GAME_UPDATEGADGETHANDOFFSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/GadgetHandoffContext.h"

s32 UpdateGadgetHandoffState(ActorTick *tick, Actor *actor, GadgetHandoffContext *ctx);

#endif
