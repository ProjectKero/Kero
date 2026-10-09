#ifndef GAME_BLIZZARDMONSTER_H
#define GAME_BLIZZARDMONSTER_H

#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/BlizzardMonsterExtraData.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/Scene.h"

void SetActorSubStateAnglesAt0x80(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

void AddActorCode1CLaunch(Actor *actor, f32 b, f32 c, f32 d, f32 e);

void SetParticleRotateHook(Actor *node, s32 index);

/* A ParticleTask hook (see ParticleTask.hook); `dt` is not read. */
s32 RotateParticleAboutEmitter(ParticleTask *task, TaskParticle *particle, f32 dt);

s32 HitBlizzardMonster(Actor *target, Actor *mover, Vec *moverPos);

s32 TickBlizzardMonster(Scene *scene, Actor *actor);

void TickActorCode1CSwirl(Scene *scene, Actor *actor, ActorCode1CBody *body);

void UpdateWobbleSpring(Scene *scene, Actor *actor, ActorCode1CBody *body);

void TickActorCode1CIdle(Scene *scene, Actor *actor, ActorCode1CBody *body);

void DecrementActorCounterByte0x1D_5(Actor *actor);

void IncrementActorCounterByte0x1D_5(Actor *actor);

Actor *InitBlizzardMonster(Actor *owner, ActorCode1CSlots *slots, s32 param);

void TickActorCode1CFunnelA(MotionFrames *seq, void *arg);

void TickActorCode1CFunnelB(MotionFrames *seq, void *arg);

void TickActorCode1CFace(MotionFrames *seq, void *arg);

extern const f32 kWobbleResetZero; /* 0.0f */

#endif
