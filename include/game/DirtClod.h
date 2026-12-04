#ifndef GAME_DIRTCLOD_H
#define GAME_DIRTCLOD_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/ParticleEmitter.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>

void *InitDirtClod(Actor *ctx, Actor *dustSource);


struct Actor;

struct TaskParticle;

void DrawParticleBillboards(SceneView *view, Actor *node, void *item);
void AddPerpendicularXZ3C(struct Actor *origin, Vec *point, Vec *out);
void SetDirtClodDustColor(struct Actor *owner, struct TaskParticle *particle, f32 scale);
s32 IsDirtClodDustDone(Actor *node, AnimationFollow *follow);
s32 StopDirtClodDust(Actor *node, AnimationFollow *follow);
s32 TickDirtClod(Scene *scene, Actor *actor);

#endif
