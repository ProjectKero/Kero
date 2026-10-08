#ifndef GAME_QUADPARTICLETASK_H
#define GAME_QUADPARTICLETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* One particle of a QuadParticleTask (0x5C bytes), drawn as a camera-facing
 * quad. A negative age means the slot is free. */
typedef struct QuadParticle {
    f32 age;            /* 0x00 */
    f32 lifetime;       /* 0x04 */
    f32 size;           /* 0x08: half the quad's side */
    f32 sizeRate;       /* 0x0C */
    Vec prevPos;        /* 0x10 */
    Vec pos;            /* 0x1C */
    Vec velocity;       /* 0x28: a direction; the particle moves `speed` along it each second */
    f32 speed;          /* 0x34 */
    f32 speedRate;      /* 0x38 */
    f32 alpha;          /* 0x3C: 0-1, drawn as a byte over white */
    f32 alphaRate;      /* 0x40 */
    s16 tick;           /* 0x44: steps counted toward the next frame */
    s16 frame;          /* 0x46: which cell of the texture-coordinate table the quad shows */
    s16 unk48;          /* 0x48 */
    u8 pad4A[2];
    f32 gravityScale;   /* 0x4C: how hard gravity pulls the direction */
    f32 gravityRate;    /* 0x50 */
    f32 angle;          /* 0x54: radians the quad is turned by; 0 draws it square */
    f32 angleRate;      /* 0x58 */
} QuadParticle;

/* The task body of particles AllocTask makes 0x5C bytes each: a 0x10C-byte
 * header, then `count` particles. The header describes an emitter the way
 * ParticleTask's does; each "x / xSpread" pair is a value and how far a
 * random draw may move it. */
typedef struct QuadParticleTask {
    Actor *bounds;      /* 0x00: its extents grow to hold every live particle; its position is the emitter's */
    u8 pad04[4];
    u16 textureName;    /* 0x08: the texture of the spawning actor's shape */
    u16 vertexArray;    /* 0x0A: from the template */
    u16 kind;           /* 0x0C: g_particleItemDrawFns index; the event script ops that spawn the task set it */
    s16 count;          /* 0x0E */
    u8 pad10[8];
    u16 flags;          /* 0x18: PARTICLE_TASK_*; 0x20 puts the particles in the node's own space */
    u8 pad1A[0x34 - 0x1A];
    s32 emitRate;       /* 0x34: particles per second */
    s32 liveCount;      /* 0x38 */
    f32 speed;          /* 0x3C */
    f32 speedSpread;    /* 0x40 */
    f32 speedEnd;       /* 0x44 */
    u8 pad48[4];
    f32 emitAccum;      /* 0x4C: the fraction of a particle not yet emitted */
    f32 radius;         /* 0x50: spawn jitter radius; the repel radius */
    f32 cone;           /* 0x54: half-angle of the spawn cone in degrees; negative flips it */
    f32 field58;        /* 0x58: from the template's field14 */
    f32 life;           /* 0x5C */
    f32 lifeSpread;     /* 0x60 */
    f32 gravity;        /* 0x64 */
    f32 gravitySpread;  /* 0x68 */
    f32 gravityEnd;     /* 0x6C */
    f32 size;           /* 0x70 */
    f32 sizeSpread;     /* 0x74 */
    f32 sizeEnd;        /* 0x78 */
    u8 pad7C[8];
    f32 roll;           /* 0x84: radians */
    f32 rollSpread;     /* 0x88 */
    Vec prevPos;        /* 0x8C: pos when the emitter last ran */
    Vec pos;            /* 0x98: the emitter's position; where every particle is drawn while `drawFlags` bit 2 is set */
    u8 padA4[0xB0 - 0xA4];
    Mtx44 transform;    /* 0xB0: turns spawn directions (PARTICLE_TASK_ROTATE_VELOCITY) */
    f32 alpha;          /* 0xF0 */
    f32 alphaSpread;    /* 0xF4 */
    f32 alphaEnd;       /* 0xF8 */
    u8 padFC[4];
    s16 table;          /* 0x100: 3 picks the second texture-coordinate table and animates the frames */
    u16 drawFlags;      /* 0x102 */
    s16 frameRows;      /* 0x104: frames the animation runs through */
    s16 frameDelay;     /* 0x106: steps a frame is held */
    u8 pad108[4];
    QuadParticle particles[1]; /* 0x10C: really `count` */
} QuadParticleTask;

/* The spawn template the extended-spawn event ops copy into a
 * QuadParticleTask (an event script's relocated entry). */
typedef struct QuadParticleTemplate {
    u8 pad00[4];
    s32 emitRate;       /* 0x04 */
    f32 life;           /* 0x08 */
    f32 lifeSpread;     /* 0x0C */
    f32 cone;           /* 0x10 */
    f32 field14;        /* 0x14: copied to the task's field58 */
    f32 speed;          /* 0x18 */
    f32 speedEnd;       /* 0x1C */
    f32 gravity;        /* 0x20 */
    f32 gravityEnd;     /* 0x24 */
    f32 size;           /* 0x28 */
    f32 sizeEnd;        /* 0x2C */
    f32 roll;           /* 0x30: degrees */
    f32 rollSpread;     /* 0x34: degrees */
    u8 pad38[8];
    f32 alpha;          /* 0x40 */
    f32 alphaSpread;    /* 0x44 */
    f32 alphaEnd;       /* 0x48 */
    s32 vertexArray;    /* 0x4C */
} QuadParticleTemplate;

/* (0, -9.8, 0): the direction a QuadParticle's gravity pulls its direction toward. */
extern Vec g_quadParticleGravity;

#endif
