#ifndef GAME_PARTICLEQUADS_H
#define GAME_PARTICLEQUADS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BurstPool.h"
#include "game/Scene.h"

void DrawParticleSpinQuads(struct SceneView *view, Actor *node, void *item);
void DrawParticleFacingQuads(struct SceneView *view, Actor *node, void *item);

/* Fills the particle pool table[index] (a BurstPool, at table+0x68+index*4)
 * from the point list of `actor`'s shape. */
void FillBurstPoolFromShape(void *table, s32 index, Actor *actor);

s32 SetBurstPoolOwnerExtents(BurstPool *pool, f32 dt);
void DrawParticleFlipbookQuads(struct SceneView *view, Actor *node, void *item);

#endif
