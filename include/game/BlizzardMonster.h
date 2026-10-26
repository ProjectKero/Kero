#ifndef GAME_BLIZZARDMONSTER_H
#define GAME_BLIZZARDMONSTER_H

#include <dolphin/types.h>
#include "game/AnimationNodeState.h"
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/BlizzardMonsterExtraData.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/Scene.h"

void SetBlizzardMonsterLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

void AddBlizzardMonsterLaunch(Actor *monster, f32 x, f32 z, f32 speed, f32 angleDeg);

void SetParticleRotateHook(Actor *node, s32 index);

/* A ParticleTask hook (see ParticleTask.hook); `dt` is not read. */
s32 RotateParticleAboutEmitter(ParticleTask *task, TaskParticle *particle, f32 dt);

s32 HitBlizzardMonster(Actor *target, Actor *mover, Vec *moverPos);

s32 TickBlizzardMonster(Scene *scene, Actor *actor);

void TickBlizzardMonsterSwirl(Scene *scene, Actor *actor, BlizzardMonsterBody *body);

void UpdateWobbleSpring(Scene *scene, Actor *actor, BlizzardMonsterBody *body);

void TickBlizzardMonsterIdle(Scene *scene, Actor *actor, BlizzardMonsterBody *body);

void ResumeBlizzardMonster(Actor *actor);

void PauseBlizzardMonster(Actor *actor);

Actor *InitBlizzardMonster(Actor *owner, BlizzardMonsterSlots *slots, s32 eventIndex);

void TickBlizzardMonsterFunnelA(AnimationFrames *seq, void *arg);

void TickBlizzardMonsterFunnelB(AnimationFrames *seq, void *arg);

void TickBlizzardMonsterFace(AnimationFrames *seq, void *arg);

#endif
