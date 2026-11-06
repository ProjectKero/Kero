#ifndef GAME_DISPATCHACTORHIT_H
#define GAME_DISPATCHACTORHIT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

s32 DispatchActorHit(Actor *target, Actor *mover, Vec *moverPos);
s32 DispatchActorTick(Scene *scene, Actor *actor);

void InitCtxSubtypeAndAllocExtraData(Actor *ctx, s32 code);

#endif
