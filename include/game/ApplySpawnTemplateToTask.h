#ifndef _GAME_APPLYSPAWNTEMPLATETOTASK
#define _GAME_APPLYSPAWNTEMPLATETOTASK

#include <dolphin/types.h>
#include "game/ParticleTask.h"

/* The spawn template ApplySpawnTemplateToTask copies into a ParticleTask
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
    f32 spare;          /* 0x34 */
    f32 spareSpread;    /* 0x38 */
    u32 colorStart;     /* 0x3C: four quantized components */
    u32 colorSpread;    /* 0x40 */
    u32 colorEnd;       /* 0x44 */
    s32 vertexArray;    /* 0x48 */
} PackedParticleTemplate;

/* An object whose event script drives up to four tasks. */
typedef struct TaskOwner {
    u8 pad00[0x68];
    ParticleTask *tasks[4]; /* +0x68 */
} TaskOwner;

void ApplySpawnTemplateToTask(ParticleTask *task, ParticleTemplate *tmpl);

#endif
