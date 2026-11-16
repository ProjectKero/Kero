#ifndef GAME_PARTICLEPOOLS_H
#define GAME_PARTICLEPOOLS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/NoisePool.h"
#include "game/RibbonPool.h"
#include "game/WavePool.h"
#include "game/TrailPool.h"
#include "game/Scene.h"

struct WavePoolParams;

struct RibbonPoolParams;

struct NoisePoolParams;

struct WavePool;

struct TrailPool;

struct RibbonPool;

struct NoisePool;

struct SceneView;

/* The kinds of particle pool BuildParticlePool builds. */
typedef enum ParticlePoolKind {
    POOL_BUILD_NOISE = 0,  /* BuildNoisePool */
    POOL_BUILD_RIBBON = 2, /* BuildRibbonPool */
    POOL_BUILD_TRAIL = 3,  /* a TrailPool */
    POOL_BUILD_WAVE = 4    /* BuildWavePool */
} ParticlePoolKind;

/* Builds the pool table[index] of `owner` of kind `kind` (a ParticlePoolKind)
 * from `params`, the kind's own params block; any other kind builds nothing. */
void BuildParticlePool(Actor *owner, s32 index, s32 kind, void *params);

void BuildWavePool(Actor *owner, s32 index, struct WavePoolParams *params);
void DrawWavePool(struct SceneView *view, Actor *node, void *item);
s32 StepWavePool(void *data, f32 dt);
void DrawTrailPool(struct SceneView *view, Actor *node, void *item);

/* The task callback of a TrailPool (see BuildParticlePool). */
s32 UpdateTrailPoolEmitter(void *data, f32 dt);

/* Steps every live particle by `dt` seconds, growing the pool's bounds to
 * hold them; returns how many were live. */
s32 StepParticlePool(TrailPool *pool, f32 dt);

/* Builds the ribbon pool table[index] of `owner` from `params` (a
 * RibbonPoolParams), BuildParticlePool's POOL_BUILD_RIBBON. */
void BuildRibbonPool(Actor *owner, s32 index, struct RibbonPoolParams *params);

void DrawRibbonPool(struct SceneView *view, Actor *node, void *item);

/* The task callback of a RibbonPool (see BuildRibbonPool). */
s32 UpdateRibbonPool(void *data, f32 dt);

void BuildNoisePool(Actor *owner, s32 index, struct NoisePoolParams *params);
void DrawNoisePool(struct SceneView *view, Actor *node, void *item);

/* Steps the pool by `dt` seconds; returns 0. */
s32 StepNoisePool(void *data, f32 dt);

#endif
