#ifndef GAME_TINYTEE_H
#define GAME_TINYTEE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/TinyTeeExtraData.h"
#include "game/Scene.h"

void SetTinyTeeLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

void AimTinyTeeLaunch(void *ctx, f32 targetX, f32 targetZ, f32 value, f32 angleDeg);

s32 HitTinyTee(Actor *target, Actor *mover, Vec *moverPos);

s32 TickTinyTee(Scene *scene, Actor *actor);

void TickTinyTeeHolding(Scene *scene, Actor *actor, ActorCode7Body *body);

void DecrementActorCounterByte0x32(Actor *actor);

void IncrementActorCounterByte0x32(Actor *actor);

Actor *InitTinyTee(Actor *actor, Actor *link, s32 event, s32 childKind, u16 shapeA, u16 shapeB, u16 shapeC,
                       u16 shapeD, u16 shapeE, u16 shapeF, u16 shapeG);

extern Actor *g_actorCode07Sfx;

#endif
