#ifndef GAME_FROGEFFECTS_H
#define GAME_FROGEFFECTS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ParticleEmitter.h"
#include "game/ParticleHeader.h"

struct TaskParticle;

struct ParticleEmitter;

/* Four floats, copied as a block. */
typedef struct Float4 {
    f32 v[4];
} Float4;

/* One particle of a RipplePool (0x50 bytes): a quad drawn in its own color
 * with two textures (rows of the texture-coordinate table). A negative age
 * means the slot is free. */
typedef struct RippleParticle {
    f32 age;         /* 0x00: seconds, counted up to `lifetime` */
    f32 lifetime;    /* 0x04 */
    f32 size;        /* 0x08: grows by growth each second */
    f32 growth;      /* 0x0C */
    f32 angle;       /* 0x10: radians the quad is turned by about the vertical */
    Vec pos;         /* 0x14: where it was spawned */
    Float4 color;    /* 0x20: starts as the pool's `start` color */
    Float4 colorStep; /* 0x30: (pool `end` color - start) / lifetime */
    u16 rowA;        /* 0x40: the first texture's row of g_ringUvRows (13 or 14) */
    u16 rowB;        /* 0x42: the second texture's (1 or 5) */
    u8 pad44[0x50 - 0x44];
} RippleParticle;

/* The particle pool that is LevelData.effectsNode's first item (SpawnFrogEffectsNode's
 * ripple pool), drawn by DrawRippleQuads: spawn ranges and the slots. Each
 * "x / xSpread" pair is a value and how far a random draw may move it. Only the
 * fields its users touch are named. */
typedef struct RipplePool {
    ParticleHeader header; /* 0x00 */
    u8 pad1C[0x34 - 0x1C];
    s32 liveCount;       /* 0x34: how many particles the last step kept alive */
    f32 life;            /* 0x38: a particle's lifetime in seconds */
    f32 lifeSpread;      /* 0x3C */
    f32 size;            /* 0x40 */
    f32 sizeSpread;      /* 0x44 */
    f32 sizeEnd;         /* 0x48: the size a particle grows to by the end of its life */
    u8 pad4C[4];
    Float4 start;        /* 0x50: a particle's starting color */
    Float4 end;          /* 0x60: its color at the end of the lifetime */
    u8 pad70[0x110 - 0x70];
    RippleParticle particles[1]; /* 0x110: really `count` */
} RipplePool;

void StopSmokePuffs(void);

s32 StartSmokePuffs(void *pos, Actor *follow, f32 duration);
s32 FadeSmokePuffTail(struct ParticleEmitter *task, struct TaskParticle *f, f32 dt);
s32 TickSmokePuffs(void *data, f32 dt);
s32 StartDustCloud(Actor *actor, f32 duration);
void StopDustCloud(void);
s32 IsDustCloudActive(void);
s32 StartDustCloudAt(void *pos, void *actor, f32 duration);
s32 PullDustCloudParticles(struct ParticleEmitter *unused, struct TaskParticle *particle, f32 t);
s32 TickDustCloud(void *data, f32 dt);
s32 StartSplash(Actor *actor);
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item);
void DrawRingStrip(s32 rowIndex, s32 color, f32 outer, f32 inner, f32 height, f32 fade);
s32 TickSplash(void *data, f32 dt);
void DrawRippleQuads(struct SceneView *view, Actor *node, void *item);
BOOL SpawnRipple(f32 *v);

/* Steps every live particle of the RipplePool `task` by `dt` seconds (the task
 * function of the effects node's ripple pool): ages it, grows it, advances its
 * color (AddScaledVec4) and grows the pool's bounds to hold it. Returns 0. */
s32 StepRipplePool(void *data, f32 dt);

Actor *SpawnFrogEffectsNode(void);

#endif
