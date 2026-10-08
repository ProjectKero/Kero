#ifndef GAME_UPDATEBLACKHOLETRANSFER_H
#define GAME_UPDATEBLACKHOLETRANSFER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/BlackHoleExtraData.h"

s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);

s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);

#endif
