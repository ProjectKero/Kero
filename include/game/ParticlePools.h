#ifndef GAME_PARTICLEPOOLS_H
#define GAME_PARTICLEPOOLS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BuildNoisePool.h"
#include "game/BuildRibbonPool.h"
#include "game/BuildWavePool.h"
#include "game/RibbonPool.h"
#include "game/TrailPool.h"
#include <dolphin/mtx.h>
#include "game/NoisePool.h"
#include "game/StepTrailPool.h"
#include "game/StepWavePool.h"
#include "game/WavePool.h"

/* Modes: 0 BuildNoisePool, 2 BuildRibbonPool, 4 BuildWavePool, 3 builds the trail pool
 * table[index] of `owner` from `params` (a TrailPoolParams); others do nothing. */
void StepTrailPool(Actor *owner, s32 index, s32 mode, void *params);

void BuildWavePool(Actor *owner, s32 index, void *params);
void DrawWavePool(struct SceneView *view, Actor *node, void *item);
s32 StepWavePool(void *pool, f32 dt);
void DrawTrailPool(struct SceneView *view, Actor *node, void *item);

/* The task callback of a TrailPool (see StepTrailPool). */
s32 UpdateTrailPoolEmitter(void *pool, f32 dt);

/* Steps every live particle by `dt` seconds, growing the pool's bounds to
 * hold them; returns how many were live. */
s32 StepParticlePool(TrailPool *pool, f32 dt);

/* Builds the ribbon pool table[index] of `owner` from `params` (a
 * RibbonPoolParams), the mode 2 of StepTrailPool. */
void BuildRibbonPool(Actor *owner, s32 index, void *params);

void DrawRibbonPool(struct SceneView *view, Actor *node, void *item);

/* The task callback of a RibbonPool (see BuildRibbonPool). */
s32 UpdateRibbonPool(void *pool, f32 dt);

void BuildNoisePool(Actor *owner, s32 index, void *params);
void DrawNoisePool(struct SceneView *view, Actor *node, void *item);

/* Steps the pool by `dt` seconds; returns 0. */
s32 StepNoisePool(void *pool, f32 dt);

#endif
