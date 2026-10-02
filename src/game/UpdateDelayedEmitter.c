#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AddScaledVec4.h"
#include "game/IntegrateClampedValue.h"
#include "game/ParticleEmitter.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/UpdateDelayedEmitter.h"

/**
 * @note Address: 0x80039784
 * @note Size: 0x430
 * @note Match: 97.61% (fuzzy)
 *
 * The emitter callback of a delayed emitter: counts `delay` down by `dt` and,
 * while it is still above zero, does nothing. After that it steps its live
 * particles (colors and the four channels advance by their rates, a particle
 * past its lifetime is freed), counts them in liveCount, and starts a new
 * particle in each free slot (unless paused, flags bit 4), each with a
 * lifetime and the values of its channels and two colors drawn from the
 * emitter's ranges and the rates that carry them to their end values over the
 * lifetime. Returns 0.
 */
s32 UpdateDelayedEmitter(void *arg0, f32 dt) {
    ParticleEmitter *emitter = (ParticleEmitter *) arg0;
    EmitterParticle *p;
    Vec emitVel;
    f32 owed;
    f32 remaining;
    f32 age;
    s32 spawn;
    s32 i;

    remaining = emitter->delay - dt;
    emitter->delay = remaining;
    if (remaining > lbl_8029D1A0) {
        return 0;
    }
    spawn = 0;
    p = emitter->particles;
    for (i = spawn; i < emitter->count; i++, p++) {
        if (p->age < lbl_8029D1A0) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = lbl_8029D1E4;
            continue;
        }
        AddScaledVec4(p->colorA, p->colorAStep, dt);
        AddScaledVec4(p->colorB, p->colorBStep, dt);
        spawn++;
        p->channel[1].value = p->channel[1].rate * dt + p->channel[1].value;
        p->channel[2].value = p->channel[2].rate * dt + p->channel[2].value;
        p->channel[3].value = p->channel[3].rate * dt + p->channel[3].value;
        p->channel[0].value = p->channel[0].rate * dt + p->channel[0].value;
    }
    emitter->liveCount = spawn;

    spawn = emitter->count;
    owed = (f32) emitter->emitRate * dt + emitter->emitAccum;
    if (!(emitter->flags & 4)) {
        emitter->emitAccum = owed - (f32) spawn;
        SubVec(&emitVel, &emitter->pos, &emitter->prevPos);
        ScaleVec(&emitVel, &emitVel, lbl_8029D1AC / dt);
    } else {
        emitter->emitAccum = owed;
        spawn = 0;
    }

    p = emitter->particles;
    for (i = 0; spawn > 0 && i < emitter->count; i++, p++) {
        f32 invLife;

        if (p->age >= lbl_8029D1A0) {
            continue;
        }
        p->age = lbl_8029D1A0;
        p->lifetime = IntegrateClampedValue(emitter->life, emitter->lifeSpread, lbl_8029D1A4, lbl_8029D1A8);
        invLife = lbl_8029D1AC / p->lifetime;
        p->channel[1].value = IntegrateClampedValue(lbl_8029D1A0, emitter->channel1Spread, lbl_8029D1A0, lbl_8029D1F0);
        p->channel[1].rate = emitter->channel1Rate * invLife;
        p->channel[0].value = IntegrateClampedValue(emitter->channel0Start, emitter->channel0Spread, lbl_8029D1A0, lbl_8029D1F0);
        p->channel[0].rate = emitter->channel0Start * invLife;
        p->colorA[0] = IntegrateClampedValue(emitter->colorAStart[0], emitter->colorASpread[0], lbl_8029D1A0, lbl_8029D1AC);
        p->colorA[1] = IntegrateClampedValue(emitter->colorAStart[1], emitter->colorASpread[1], lbl_8029D1A0, lbl_8029D1AC);
        p->colorA[2] = IntegrateClampedValue(emitter->colorAStart[2], emitter->colorASpread[2], lbl_8029D1A0, lbl_8029D1AC);
        p->colorA[3] = IntegrateClampedValue(emitter->colorAStart[3], emitter->colorASpread[3], lbl_8029D1A0, lbl_8029D1AC);
        p->colorB[0] = IntegrateClampedValue(emitter->colorBStart[0], emitter->colorBSpread[0], lbl_8029D1A0, lbl_8029D1AC);
        p->colorB[1] = IntegrateClampedValue(emitter->colorBStart[1], emitter->colorBSpread[1], lbl_8029D1A0, lbl_8029D1AC);
        p->colorB[2] = IntegrateClampedValue(emitter->colorBStart[2], emitter->colorBSpread[2], lbl_8029D1A0, lbl_8029D1AC);
        p->colorB[3] = IntegrateClampedValue(emitter->colorBStart[3], emitter->colorBSpread[3], lbl_8029D1A0, lbl_8029D1AC);
        SubScaleFloat4(p->colorAStep, emitter->colorAEnd, p->colorA, invLife);
        SubScaleFloat4(p->colorBStep, emitter->colorBEnd, p->colorB, invLife);
        p->channel[3].value = IntegrateClampedValue(emitter->channel3Start, emitter->channel3Spread, lbl_8029D1A0, lbl_8029D1E8);
        spawn--;
        p->channel[3].rate = invLife * (emitter->channel3End - emitter->channel3Start);
        p->channel[2].value = emitter->channel2Start;
        p->channel[2].rate = invLife * (emitter->channel2End - emitter->channel2Start);
        emitter->liveCount++;
    }
    emitter->prevPos = emitter->pos;
    return 0;
}
