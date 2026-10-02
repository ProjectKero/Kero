#ifndef GAME_PARTICLEEMITTER_H
#define GAME_PARTICLEEMITTER_H

#include <dolphin/types.h>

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
    u8 pad00[0xE];
    s16 count;                 /* +0x0E */
    u8 pad10[0x100];
    EmitterParticle particles[1]; /* +0x110 */
} ParticleEmitter;

/* Steps every live particle by `dt` seconds; returns how many were live. */
s32 UpdateEmitterParticles(ParticleEmitter *emitter, f32 dt);

#endif
