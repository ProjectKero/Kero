#ifndef GAME_SMUSHY_H
#define GAME_SMUSHY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void SetSmushySpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
void SetProjectileVelocity(Actor *actor, f32 horizontalSpeed, f32 verticalSpeed);
Actor *SpawnSmushyEmitter(Actor *actor, f32 value);

/* The two sub-state callbacks SpawnSmushyEmitter installs. */
s32 AreEmitterTasksIdle(void *owner);

s32 PauseEmitterTasks(void *arg0);
s32 TickSmushy(Scene *scene, Actor *actor);
void ResumeSmushy(Actor *actor);
void PauseSmushy(Actor *actor);
Actor *InitSmushy(Actor *actor, s32 *slotIds, s32 eventCode);

#endif
