#ifndef GAME_PARTICLEEMITTER_H
#define GAME_PARTICLEEMITTER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A value and the rate it changes at, per second. */
typedef struct RateValue {
    f32 value;
    f32 rate;
} RateValue;

/* One particle of an emitter (0x70 bytes). A negative age means unused. */
typedef struct EmitterParticle {
    f32 age;              /* +0x00: seconds, counted up to `lifetime` */
    f32 lifetime;         /* +0x04 */
    RateValue channel[4]; /* +0x08: four values that advance every step */
    u8 pad28[8];
    f32 colorA[4];        /* +0x30: advanced toward colorAStep (AddScaledVec4) */
    f32 colorAStep[4];    /* +0x40 */
    f32 colorB[4];        /* +0x50 */
    f32 colorBStep[4];    /* +0x60 */
} EmitterParticle;

/* The emitter state UpdateEmitterParticles steps: the actor extra data with
 * `count` particles from +0x110. */
typedef struct ParticleEmitter {
    struct Actor *bounds;      /* +0x00: the node whose script spawned it (OpSpawnTaskWithResolvedOffset) */
    u8 pad04[6];
    u16 vertexArray;           /* +0x0A: from the template (InitTaskFromSpawnTemplate) */
    u16 kind;                  /* +0x0C: g_particleItemDrawFns index; InitTaskFromSpawnTemplate sets 2 */
    s16 count;                 /* +0x0E */
    u8 pad10[8];
    u16 flags;                 /* +0x18: 0x4 paused */
    u16 stride;                /* +0x1A: size of a particle */
    u8 pad1C[0x34 - 0x1C];
    s32 emitRate;              /* +0x34: particles per second */
    s32 liveCount;             /* +0x38 */
    f32 channel0Start;         /* +0x3C: channel 0's start value, which it falls from over the lifetime */
    f32 channel0Spread;        /* +0x40 */
    f32 field44;               /* +0x44: zeroed by InitTaskFromSpawnTemplate */
    f32 emitAccum;             /* +0x48: the fraction of a particle not yet emitted */
    f32 field4C;               /* +0x4C: zeroed by InitTaskFromSpawnTemplate */
    f32 channel3Start;         /* +0x50 */
    f32 life;                  /* +0x54 */
    f32 lifeSpread;            /* +0x58 */
    f32 channel1Rate;          /* +0x5C */
    f32 channel1Spread;        /* +0x60 */
    f32 channel2Start;         /* +0x64 */
    f32 channel3End;           /* +0x68 */
    f32 delay;                 /* +0x6C: seconds before it starts to emit */
    f32 channel2End;           /* +0x70 */
    u8 pad74[8];
    Vec prevPos;               /* +0x7C: pos when the emitter last ran */
    Vec pos;                   /* +0x88 */
    u8 pad94[0xA0 - 0x94];
    f32 colorBStart[4];        /* +0xA0 */
    f32 colorBSpread[4];       /* +0xB0 */
    f32 colorBEnd[4];          /* +0xC0 */
    f32 channel3Spread;        /* +0xD0 */
    u8 padD4[0xE0 - 0xD4];
    f32 colorAStart[4];        /* +0xE0 */
    f32 colorASpread[4];       /* +0xF0 */
    f32 colorAEnd[4];          /* +0x100 */
    EmitterParticle particles[1]; /* +0x110 */
} ParticleEmitter;

/* The spawn template InitTaskFromSpawnTemplate copies into a ParticleEmitter
 * (an event script's relocated entry); channel 3's three values are degrees. */
typedef struct EmitterTemplate {
    u8 pad00[4];
    s32 emitRate;              /* +0x04 */
    f32 life;                  /* +0x08 */
    f32 lifeSpread;            /* +0x0C */
    f32 channel3Start;         /* +0x10 */
    f32 channel3Spread;        /* +0x14 */
    f32 channel3End;           /* +0x18 */
    f32 channel0Start;         /* +0x1C */
    f32 channel0Spread;        /* +0x20 */
    f32 channel1Rate;          /* +0x24 */
    f32 channel1Spread;        /* +0x28 */
    f32 channel2Start;         /* +0x2C */
    f32 channel2End;           /* +0x30 */
    f32 colorAStart[4];        /* +0x34 */
    f32 colorASpread[4];       /* +0x44 */
    f32 colorAEnd[4];          /* +0x54 */
    f32 colorBStart[4];        /* +0x64 */
    f32 colorBSpread[4];       /* +0x74 */
    f32 colorBEnd[4];          /* +0x84 */
    f32 delay;                 /* +0x94 */
    s32 vertexArray;           /* +0x98 */
} EmitterTemplate;

/* Steps every live particle by `dt` seconds; returns how many were live. */
s32 UpdateEmitterParticles(ParticleEmitter *emitter, f32 dt);

/* The emitter callback of the delayed emitters the event handlers build
 * (steps the particles and starts new ones once `delay` has run out). */
s32 UpdateDelayedEmitter(void *emitter, f32 dt);

#endif
