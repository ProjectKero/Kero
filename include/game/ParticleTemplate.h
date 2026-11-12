#ifndef GAME_PARTICLETEMPLATE_H
#define GAME_PARTICLETEMPLATE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include "game/ParticleEmitter.h"

/* The spawn template ApplySpawnTemplateToTask copies into a ParticleEmitter
 * (an event script's relocated entry). */
typedef struct ParticleTemplate {
    u8 pad00[4];
    s32 emitRate;      /* 0x04 */
    f32 life;          /* 0x08 */
    f32 lifeSpread;    /* 0x0C */
    f32 cone;          /* 0x10 */
    f32 speed;         /* 0x14 */
    f32 gravity;       /* 0x18 */
    f32 gravityEnd;    /* 0x1C */
    f32 size;          /* 0x20 */
    f32 sizeEnd;       /* 0x24 */
    f32 colorStart[4]; /* 0x28 */
    f32 colorEnd[4];   /* 0x38 */
    s32 vertexArray;   /* 0x48 */
} ParticleTemplate;

/* The fuller spawn template OpAllocTaskAndApplySpawnTemplateInlineQuantized1
 * reads: every range with its spread, and the three colors packed as
 * GQR2-quantized pairs. */
typedef struct PackedParticleTemplate {
    u8 pad00[4];
    s32 emitRate;       /* 0x04 */
    f32 life;           /* 0x08 */
    f32 lifeSpread;     /* 0x0C */
    f32 cone;           /* 0x10 */
    f32 speed;          /* 0x14 */
    f32 speedSpread;    /* 0x18 */
    f32 gravity;        /* 0x1C */
    f32 gravitySpread;  /* 0x20 */
    f32 gravityEnd;     /* 0x24 */
    f32 size;           /* 0x28 */
    f32 sizeSpread;     /* 0x2C */
    f32 sizeEnd;        /* 0x30 */
    f32 roll;           /* 0x34 */
    f32 rollSpread;     /* 0x38 */
    GXColor colorStart; /* 0x3C */
    GXColor colorSpread; /* 0x40 */
    GXColor colorEnd;   /* 0x44 */
    s32 vertexArray;    /* 0x48 */
} PackedParticleTemplate;

/* An object whose event script drives up to four tasks. */
#ifdef KERO_PORT_64BIT
/* Really an Actor (its particleTasks); this view's padding is the 32-bit layout's. */
#include <stddef.h>
#include "game/Actor.h"
#define TASK_OWNER_TASKS_OFFSET offsetof(Actor, particleTasks)
#else
#define TASK_OWNER_TASKS_OFFSET 0x68
#endif
typedef struct TaskOwner {
    u8 pad00[TASK_OWNER_TASKS_OFFSET];
    ParticleEmitter *tasks[4]; /* +0x68 */
} TaskOwner;

#endif
