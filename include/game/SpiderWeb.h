#ifndef GAME_SPIDERWEB_H
#define GAME_SPIDERWEB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/TrampolineExtraData.h"
#include "game/Scene.h"

struct Scene;

s32 HitSpiderWeb(Actor *target, Actor *mover, Vec *moverPos);
void TickSpiderWeb(struct Scene *scene, Actor *actor);
s32 TickSpiderWebLaunch(void *scene, Actor *actor, TrampolineExtraData *sub);

struct Actor;

void InitSpiderweb(struct Actor *actor, f32 radius, f32 launchPower);

#endif
