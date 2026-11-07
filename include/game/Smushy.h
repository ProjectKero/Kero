#ifndef GAME_SMUSHY_H
#define GAME_SMUSHY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/Scene.h"

void SetSmushySpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
void SetSmushyLaunch(Actor *actor, f32 launchSpeed, f32 angleDeg);
Actor *SpawnSmushyEmitter(Actor *owner, f32 value);

/* The two sub-state callbacks SpawnSmushyEmitter installs. */
s32 AreEmitterTasksIdle(Actor *node, AnimationFollow *follow);

s32 PauseEmitterTasks(Actor *node, AnimationFollow *follow);
s32 TickSmushy(Scene *scene, Actor *actor);
void ResumeSmushy(Actor *actor);
void PauseSmushy(Actor *actor);
Actor *InitSmushy(Actor *actor, s32 *slotIds, s32 eventCode);

#endif
