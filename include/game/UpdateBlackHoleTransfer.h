#ifndef GAME_UPDATEGADGETHANDOFFSTATE_H
#define GAME_UPDATEGADGETHANDOFFSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/BlackHoleExtraData.h"

s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);

s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);

#endif
