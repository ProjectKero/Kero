#ifndef GAME_DIRTCLOD_H
#define GAME_DIRTCLOD_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ParticleTask.h"
#include "game/Scene.h"

void DrawParticleBillboards(SceneView *view, Actor *node, void *item);
void AddPerpendicularXZ3C(void *a, void *b, void *out);
void SetDirtClodDustColor(void *owner, void *dst, f32 scale);
s32 IsDirtClodDustDone(void *arg0);
s32 StopDirtClodDust(void *arg0);
s32 TickDirtClod(Scene *scene, Actor *actor);

#endif
