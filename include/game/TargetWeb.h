#ifndef GAME_TARGETWEB_H
#define GAME_TARGETWEB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/TrampolineExtraData.h"
#include "game/Scene.h"

struct Scene;

s32 HitTargetWeb(Actor *target, Actor *mover, Vec *moverPos);
void TickTargetWeb(struct Scene *scene, Actor *actor);
s32 TickTargetWebLaunch(Scene *scene, Actor *actor, TrampolineExtraData *sub);

struct Actor;

void InitTargetWeb(struct Actor *actor, f32 radius, f32 launchPower);

#endif
