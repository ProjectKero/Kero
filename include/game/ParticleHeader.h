#ifndef GAME_PARTICLEHEADER_H
#define GAME_PARTICLEHEADER_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct ParticleEmitter;
struct TaskParticle;

/* A task's per-particle hook (see ParticleHeader.hook). */
typedef s32 (*ParticleHookFn)(struct ParticleEmitter *task, struct TaskParticle *particle, f32 dt);

/* What every particle task starts with (ParticleEmitter, QuadParticleTask,
 * RipplePool): the words AllocParticleTask fills, the task manager steps, and the
 * particle-item draw table dispatches on (`kind`). */
typedef struct ParticleHeader {
    Actor *bounds;          /* 0x00: its extents grow to hold every live particle; its position is the emitter's */
    u32 texture;            /* 0x04: -1 until ResolveParticleTaskManagerTexture finds the task's texture */
    u16 textureName;        /* 0x08: for the event-script tasks, the texture of the spawning actor's shape */
    u16 vertexArray;        /* 0x0A: which texture-coordinate row the quad draws use */
    u16 kind;               /* 0x0C: g_particleItemDrawFns index; the event script ops that spawn the task set it */
    s16 count;              /* 0x0E: particle slots after the body */
    s32 (*tick)(void *task, f32 dt); /* 0x10 */
    ParticleHookFn hook;    /* 0x14: returns 0 to retire the particle */
    u16 flags;              /* 0x18: PARTICLE_TASK_* */
    u16 stride;             /* 0x1A: size of a particle */
} ParticleHeader; /* 0x1C */

#endif
