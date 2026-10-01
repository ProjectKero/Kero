#ifndef GAME_PARTICLETASK_H
#define GAME_PARTICLETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/* One particle of a ParticleTask (0x70 bytes). A negative age means the slot is free. */
typedef struct TaskParticle {
    f32 age;            /* 0x00: seconds, counted up to `lifetime` */
    f32 lifetime;       /* 0x04 */
    f32 size;           /* 0x08: grows by sizeRate each second */
    f32 sizeRate;       /* 0x0C */
    Vec prevPos;        /* 0x10: where it was last step */
    Vec pos;            /* 0x1C */
    Vec velocity;       /* 0x28 */
    u8 pad34[0xC];
    f32 color[4];       /* 0x40: advanced by colorStep (fn_80140FF4) */
    f32 colorStep[4];   /* 0x50 */
    f32 gravityScale;   /* 0x60: scales the gravity pull, changes by gravityRate */
    f32 gravityRate;    /* 0x64 */
    f32 spare;          /* 0x68: changes by spareRate; nothing in this step reads it */
    f32 spareRate;      /* 0x6C */
} TaskParticle;

/* The body AllocTask makes when the elements are 0x70 bytes: a 0x110-byte
 * header and `count` particles. Only the fields StepParticleTask reads are
 * named. */
typedef struct ParticleTask {
    CollisionNode *bounds;  /* 0x00: its extents grow to hold every live particle */
    u8 pad04[0x0E - 0x04];
    s16 count;              /* 0x0E */
    s32 (*tick)(void *task, f32 dt); /* 0x10 */
    s32 (*hook)(struct ParticleTask *task, TaskParticle *particle, f32 dt); /* 0x14: returns 0 to retire the particle */
    u16 flags;              /* 0x18: PARTICLE_TASK_* */
    u8 pad1A[0x4C - 0x1A];
    f32 repelRadius;        /* 0x4C */
    u8 pad50[0x88 - 0x50];
    Vec anchor;             /* 0x88 */
    u8 pad94[0x110 - 0x94];
    TaskParticle particles[1]; /* 0x110: really `count` */
} ParticleTask;

/* Gravity for TaskParticle.gravityScale; [1] is zero and unread. */
extern Vec g_particleGravity[2];
extern const f32 kParticleFreeAge;        /* -1.0f: the age of a free slot */
extern const f32 kParticleNoiseMinLength; /* 1e-7f: shortest noise drift that still moves a particle */

#define PARTICLE_TASK_REPEL_FROM_ANCHOR 0x2 /* push particles away from the anchor within repelRadius (x and z) */
#define PARTICLE_TASK_NOISE_DRIFT 0x1000    /* drift particles with noise1 of their x and z */

#endif
