#ifndef GAME_UPDATEGADGETSPINSTATE_H
#define GAME_UPDATEGADGETSPINSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/ActorTick.h"

s32 UpdateGadgetSpinState(ActorTick *tick, Actor *actor, ActorCode32ExtraData *extra);

#endif
