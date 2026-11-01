#ifndef GAME_PARTICLETASK_H
#define GAME_PARTICLETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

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
    f32 color[4];       /* 0x40: advanced by colorStep (AddScaledVec4) */
    f32 colorStep[4];   /* 0x50 */
    f32 gravityScale;   /* 0x60: scales the gravity pull, changes by gravityRate */
    f32 gravityRate;    /* 0x64 */
    f32 roll;           /* 0x68: the quad's roll angle; changes by rollRate */
    f32 rollRate;       /* 0x6C */
} TaskParticle;

/* The body AllocParticleTask makes when the elements are 0x70 bytes: a 0x110-byte
 * header and `count` particles. The header describes an emitter: where the
 * particles start (`pos`, following `bounds`' node unless a
 * PARTICLE_TASK_FIXED_POS flag is set) and the ranges they are given: each
 * "x / xSpread" pair is a value and how far a random draw may move it. */
typedef struct ParticleTask {
    Actor *bounds;  /* 0x00: its extents grow to hold every live particle; its position is the emitter's */
    u32 texture;            /* 0x04: -1 until ResolveParticleTaskManagerTexture finds the task's texture */
    u16 textureName;        /* 0x08 */
    u16 vertexArray;        /* 0x0A: which texture-coordinate row the quad draws use */
    u16 kind;               /* 0x0C: g_particleItemDrawFns index; the event script ops that spawn the task set it */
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
    f32 timer;              /* 0x44: the glow rings' countdown (TickFadeOutCountdown); DrawGlowRings draws while it is above 0 */
    f32 emitAccum;          /* 0x48: the fraction of a particle not yet emitted */
    f32 radius;             /* 0x4C: spawn jitter radius; the repel radius */
    f32 cone;               /* 0x50: half-angle of the spawn cone in degrees; negative flips it */
    f32 life;               /* 0x54: lifetime in seconds */
    f32 lifeSpread;         /* 0x58 */
    f32 gravity;            /* 0x5C: starting gravityScale (multiples of 9.8) */
    f32 gravitySpread;      /* 0x60 */
    f32 gravityEnd;         /* 0x64: gravityScale at the end of the lifetime */
    f32 size;               /* 0x68 */
    union {
        f32 sizeSpread;     /* 0x6C */
        u8 flipbookFrame;   /* a flipbook draw (DrawParticleFlipbookQuads) counts its frame here instead, 0 to 3 */
    };
    f32 sizeEnd;            /* 0x70: size at the end of the lifetime */
    f32 roll;               /* 0x74: radians: each particle's starting roll ... */
    f32 rollSpread;         /* 0x78: ... plus up to this at random; also its spin rate */
    Vec prevPos;            /* 0x7C: pos when the emitter last ran */
    Vec pos;                /* 0x88: the emitter's position */
    u8 pad94[0xA0 - 0x94];
    union {
        Mtx44 transform;    /* 0xA0: turns spawn velocities (PARTICLE_TASK_ROTATE_VELOCITY) */
        struct Actor *follow; /* 0xA0: the sparkle tasks' actor, whose position `pos` tracks (TickSmokePuffs) */
    };
    f32 colorStart[4];      /* 0xE0 */
    f32 colorSpread[4];     /* 0xF0 */
    f32 colorEnd[4];        /* 0x100: the color at the end of the lifetime */
    TaskParticle particles[1]; /* 0x110: really `count` */
} ParticleTask;

#define PARTICLE_TASK_REPEL_FROM_POS 0x2        /* push particles away from `pos` within `radius` (x and z) */

#define PARTICLE_TASK_PAUSED 0x4                /* spawn nothing; the unspent emission keeps adding up */

#define PARTICLE_TASK_ROTATE_VELOCITY 0x10      /* turn each spawn velocity by `transform` */

#define PARTICLE_TASK_LOCAL_SPACE 0x20         /* particles are in the node's space, drawn through its local-to-world matrix */

#define PARTICLE_TASK_WORLD_FIXED 0x40         /* `pos` is left as it is, in world space (LOCAL_SPACE is the other way to be fixed) */
#define PARTICLE_TASK_FIXED_POS 0x60            /* either bit: `pos` is left as it is, not copied from `bounds` */

#define PARTICLE_TASK_AT_MIN_Z 0x80             /* a node's task is drawn at the depth of the node's world-bounds min z */

#define PARTICLE_TASK_AT_MAX_Z 0x100            /* ...and/or at its max z (without either, at its centre) */

#define PARTICLE_TASK_CONE_EDGE 0x400           /* spawn on the cone's edge, not inside it */

#define PARTICLE_TASK_JITTER_ALONG_VELOCITY 0x800 /* offset a spawn along its velocity by `radius`, not randomly */

#define PARTICLE_TASK_NOISE_DRIFT 0x1000        /* drift particles with noise1 of their x and z */

#define PARTICLE_TASK_Z_WRITE 0x2000            /* the draw writes depth (read as `flags >> 13 & 1`) */

#endif
