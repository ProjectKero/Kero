#include <dolphin/types.h>
#include "game/ParticleEmitter.h"
#include "game/AddScaledVec4.h"

extern const f32 lbl_8029D1A0; /* 0.0f */
extern const f32 lbl_8029D1E4; /* -1.0f */

/**
 * @note Address: 0x80039BAC
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Steps every particle whose age is not negative: adds `dt` to its age and,
 * once that has reached its lifetime, retires it (age -1); otherwise
 * advances both colors (AddScaledVec4) and the four value channels by their
 * rates, and counts it. Returns the number of particles stepped.
 */
s32 UpdateEmitterParticles(ParticleEmitter *emitter, f32 dt) {
    f32 zero = lbl_8029D1A0;
    s32 i;
    s32 live = 0;
    EmitterParticle *particle = emitter->particles;

    for (i = 0; i < emitter->count; i++, particle++) {
        if (!(particle->age < zero)) {
            f32 age = particle->age + dt;

            particle->age = age;
            if (age >= particle->lifetime) {
                particle->age = lbl_8029D1E4;
            } else {
                AddScaledVec4(particle->colorA, particle->colorAStep, dt);
                AddScaledVec4(particle->colorB, particle->colorBStep, dt);
                live++;
                particle->channel[1].value = particle->channel[1].rate * dt + particle->channel[1].value;
                particle->channel[2].value = particle->channel[2].rate * dt + particle->channel[2].value;
                particle->channel[3].value = particle->channel[3].rate * dt + particle->channel[3].value;
                particle->channel[0].value = particle->channel[0].rate * dt + particle->channel[0].value;
            }
        }
    }
    return live;
}
