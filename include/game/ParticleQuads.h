#ifndef GAME_PARTICLEQUADS_H
#define GAME_PARTICLEQUADS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void DrawParticleSpinQuads(struct SceneView *view, Actor *node, void *item);
void DrawParticleFacingQuads(struct SceneView *view, Actor *node, void *item);

/* Fills task `index` of particle node `node` with one particle per point of
 * `actor`'s shape. */
void FillBurstPoolFromShape(Actor *node, s32 index, Actor *actor);

s32 SetBurstPoolOwnerExtents(void *task, f32 dt);
void DrawParticleFlipbookQuads(struct SceneView *view, Actor *node, void *item);

#endif
