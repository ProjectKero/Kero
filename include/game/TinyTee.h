#ifndef GAME_TINYTEE_H
#define GAME_TINYTEE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/TinyTeeExtraData.h"
#include "game/Scene.h"

void SetTinyTeeLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

void AimTinyTeeLaunch(Actor *ctx, f32 targetX, f32 targetZ, f32 value, f32 angleDeg);

s32 HitTinyTee(Actor *target, Actor *mover, Vec *moverPos);

s32 TickTinyTee(Scene *scene, Actor *actor);

void TickTinyTeeHolding(Scene *scene, Actor *actor, TinyTeeBody *body);

void ResumeTinyTee(Actor *actor);

void PauseTinyTee(Actor *actor);

Actor *InitTinyTee(Actor *actor, Actor *link, s32 event, s32 childKind, s32 shapeA, s32 shapeB, s32 shapeC,
                       s32 shapeD, s32 shapeE, s32 shapeF, s32 shapeG);

extern Actor *g_actorCode07Sfx;

s32 CountActorChainLength(Actor *actor);

#endif
