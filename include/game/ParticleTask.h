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
    f32 spare;          /* 0x68: changes by spareRate; nothing in the step reads it */
    f32 spareRate;      /* 0x6C */
} TaskParticle;

/* The body AllocTask makes when the elements are 0x70 bytes: a 0x110-byte
 * header and `count` particles. The header describes an emitter: where the
 * particles start (`pos`, following `bounds`' node unless a
 * PARTICLE_TASK_FIXED_POS flag is set) and the ranges they are given: each
 * "x / xSpread" pair is a value and how far a random draw may move it. */
typedef struct ParticleTask {
    CollisionNode *bounds;  /* 0x00: its extents grow to hold every live particle; its position is the emitter's */
    u8 pad04[0x0E - 0x04];
    s16 count;              /* 0x0E */
    s32 (*tick)(void *task, f32 dt); /* 0x10 */
    s32 (*hook)(struct ParticleTask *task, TaskParticle *particle, f32 dt); /* 0x14: returns 0 to retire the particle */
    u16 flags;              /* 0x18: PARTICLE_TASK_* */
    u16 stride;             /* 0x1A: size of a particle */
    u8 pad1C[0x34 - 0x1C];
    s32 emitRate;           /* 0x34: particles per second */
    s32 liveCount;          /* 0x38: how many the last step kept alive */
    f32 speed;              /* 0x3C */
    f32 speedSpread;        /* 0x40 */
    u8 pad44[4];
    f32 emitAccum;          /* 0x48: the fraction of a particle not yet emitted */
    f32 radius;             /* 0x4C: spawn jitter radius; the repel radius */
    f32 cone;               /* 0x50: half-angle of the spawn cone in degrees; negative flips it */
    f32 life;               /* 0x54: lifetime in seconds */
    f32 lifeSpread;         /* 0x58 */
    f32 gravity;            /* 0x5C: starting gravityScale (multiples of kParticleGravity) */
    f32 gravitySpread;      /* 0x60 */
    f32 gravityEnd;         /* 0x64: gravityScale at the end of the lifetime */
    f32 size;               /* 0x68 */
    f32 sizeSpread;         /* 0x6C */
    f32 sizeEnd;            /* 0x70: size at the end of the lifetime */
    f32 spare;              /* 0x74: radians */
    f32 spareSpread;        /* 0x78 */
    Vec prevPos;            /* 0x7C: pos when the emitter last ran */
    Vec pos;                /* 0x88: the emitter's position */
    u8 pad94[0xA0 - 0x94];
    Mtx44 transform;        /* 0xA0: turns spawn velocities (PARTICLE_TASK_ROTATE_VELOCITY) */
    f32 colorStart[4];      /* 0xE0 */
    f32 colorSpread[4];     /* 0xF0 */
    f32 colorEnd[4];        /* 0x100: the color at the end of the lifetime */
    TaskParticle particles[1]; /* 0x110: really `count` */
} ParticleTask;

#define PARTICLE_TASK_REPEL_FROM_POS 0x2        /* push particles away from `pos` within `radius` (x and z) */
#define PARTICLE_TASK_PAUSED 0x4                /* spawn nothing; the unspent emission keeps adding up */
#define PARTICLE_TASK_ROTATE_VELOCITY 0x10      /* turn each spawn velocity by `transform` */
#define PARTICLE_TASK_FIXED_POS 0x60            /* either bit: `pos` is left as it is, not copied from `bounds` */
#define PARTICLE_TASK_CONE_EDGE 0x400           /* spawn on the cone's edge, not inside it */
#define PARTICLE_TASK_JITTER_ALONG_VELOCITY 0x800 /* offset a spawn along its velocity by `radius`, not randomly */
#define PARTICLE_TASK_NOISE_DRIFT 0x1000        /* drift particles with noise1 of their x and z */

/* Gravity for TaskParticle.gravityScale; [1] is zero and unread. */
extern Vec g_particleGravity[2];
extern const f32 kParticleFreeAge;        /* -1.0f: the age of a free slot */
extern const f32 kParticleNoiseMinLength; /* 1e-7f: shortest noise drift that still moves a particle */
extern const f32 kParticleOne;            /* 1.0f */
extern const f32 kParticleLifeMin;        /* 0.01f */
extern const f32 kParticleTen;            /* 10.0f: longest lifetime, largest size */
extern const f32 kParticleSizeMin;        /* 0.001f */
extern const f32 kParticleGravityScaleMin; /* -5.0f */
extern const f32 kParticleGravityScaleMax; /* 5.0f */
extern const f32 kParticleGravity;        /* 9.8f */
extern const f32 kParticleMinusPi;        /* -pi */
extern const f32 kParticlePi;             /* pi */
extern const f32 kParticleHalf;           /* 0.5f */
extern const f32 kParticleTwo;            /* 2.0f */
extern const f32 kParticleHalfCircleDegrees; /* 180.0f */
extern const f32 kParticleSpeedMax;       /* 250.0f */

#endif
