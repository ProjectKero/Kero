#include <dolphin/types.h>
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/StepParticleTask.h"
#include "game/UpdateParticleEmitter.h"
#include "game/fabsf.h"

/* Deferred code generation emits this file's functions in reverse
 * definition order (IntegrateClampedValue is inlined into the emitter and
 * emitted after it), so IntegrateClampedValue is defined first. */
#pragma defer_codegen on

/**
 * @note Address: 0x80137018
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Draws a value around `value`: unless `rate` is exactly zero, adds `rate *
 * MTRandomFloat()`, then clamps the result to [min, max]. Everything that
 * gives a spawned object a random size, lifetime or color uses it.
 */
f32 IntegrateClampedValue(f32 value, f32 rate, f32 min, f32 max) {
    f32 result = value;

    if (kZeroFloat != rate) {
        result += rate * MTRandomFloat();
    }
    if (result < min) {
        result = min;
    } else if (result > max) {
        result = max;
    }
    return result;
}

/**
 * @note Address: 0x80136918
 * @note Size: 0x700
 * @note Match: 97.29% (fuzzy)
 *
 * Runs a ParticleTask as an emitter. Its own tick, if it has one, goes first
 * (a negative result ends the task and returns 0, zero skips the rest);
 * then the particles are stepped (StepParticleTask) and the emission owed
 * this frame is worked out from emitRate and the unspent fraction in
 * emitAccum. Unless PARTICLE_TASK_PAUSED, that many free slots are started:
 * each takes a lifetime, a color, a size, a gravity scale and a spare value
 * drawn from the task's ranges (IntegrateClampedValue), the rates that
 * carry them to their end values over the lifetime, a position at a random
 * point of the way the emitter moved since last time (jittered by `radius`),
 * and a velocity picked inside the spawn cone and scaled by a drawn speed.
 * Returns 0 if the task's tick ended it, 1 otherwise.
 *
 * NonMatching: retail stores the emitter's velocity (position change over dt)
 * unscaled before scaling it in place, where SubScaleVec stores once; and the
 * task and spawn count swap r30/r31.
 */
s32 UpdateParticleEmitter(void *arg0, f32 dt) {
    ParticleTask *task = (ParticleTask *) arg0;
    s32 spawn;
    s32 i;
    f32 owed;
    TaskParticle *p;
    Vec emitVel;

    if (task->tick != NULL) {
        s32 result = task->tick(task, dt);

        if (result < 0) {
            return 0;
        }
        if (result == 0) {
            goto done;
        }
    }

    task->liveCount = StepParticleTask(task, dt);
    owed = (f32) task->emitRate * dt + task->emitAccum;
    spawn = (s32) owed;
    if (task->bounds != NULL && !(task->flags & PARTICLE_TASK_FIXED_POS)) {
        task->pos = task->bounds->pos;
    }
    if (!(task->flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - (f32) spawn;
        SubScaleVec(&emitVel, &task->pos, &task->prevPos, kParticleOne / dt);
    } else {
        task->emitAccum = owed;
        spawn = 0;
    }

    p = task->particles;
    for (i = 0; spawn > 0 && i < task->count; i++, p++) {
        f32 invLife;
        f32 azimuth;
        f32 elevation;
        f32 elevationSin;
        f32 elevationCos;
        f32 azimuthSin;
        f32 azimuthCos;

        if (p->age >= kZeroFloat) {
            continue;
        }
        p->age = kZeroFloat;
        p->lifetime = IntegrateClampedValue(task->life, task->lifeSpread, kParticleLifeMin, kParticleTen);
        invLife = kParticleOne / p->lifetime;
        p->color[0] = IntegrateClampedValue(task->colorStart[0], task->colorSpread[0], kZeroFloat, kParticleOne);
        p->color[1] = IntegrateClampedValue(task->colorStart[1], task->colorSpread[1], kZeroFloat, kParticleOne);
        p->color[2] = IntegrateClampedValue(task->colorStart[2], task->colorSpread[2], kZeroFloat, kParticleOne);
        p->color[3] = IntegrateClampedValue(task->colorStart[3], task->colorSpread[3], kZeroFloat, kParticleOne);
        SubScaleFloat4(p->colorStep, task->colorEnd, p->color, invLife);
        p->size = IntegrateClampedValue(task->size, task->sizeSpread, kParticleSizeMin, kParticleTen);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = kParticleGravity * IntegrateClampedValue(task->gravity, task->gravitySpread, kParticleGravityScaleMin, kParticleGravityScaleMax);
        p->gravityRate = invLife * (kParticleGravity * task->gravityEnd - p->gravityScale);
        p->spare = IntegrateClampedValue(task->spare, task->spareSpread, kParticleMinusPi, kParticlePi);
        p->spareRate = task->spareSpread * kParticleHalf + task->spareSpread * MTRandomFloat();

        ScaleAddVec(&p->pos, &emitVel, dt * MTRandomFloat(), &task->prevPos);
        p->prevPos = task->pos;

        azimuth = kParticleTwo * (kParticlePi * MTRandomFloat());
        elevation = (kParticlePi * fabsf(task->cone)) / kParticleHalfCircleDegrees;
        if (!(task->flags & PARTICLE_TASK_CONE_EDGE)) {
            elevation *= MTRandomFloat();
        }
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        if (task->cone < kZeroFloat) {
            p->velocity.x = -p->velocity.x;
            p->velocity.y = -p->velocity.y;
            p->velocity.z = -p->velocity.z;
        }

        if (fabsf(task->radius) > kZeroFloat) {
            if (!(task->flags & PARTICLE_TASK_JITTER_ALONG_VELOCITY)) {
                p->pos.x = task->radius * (kParticleHalf - MTRandomFloat()) + p->pos.x;
                p->pos.y = task->radius * (kParticleHalf - MTRandomFloat()) + p->pos.y;
                p->pos.z = task->radius * (kParticleHalf - MTRandomFloat()) + p->pos.z;
            } else {
                ScaleAddVec(&p->pos, &p->velocity, task->radius, &p->pos);
            }
        }
        if (task->flags & PARTICLE_TASK_ROTATE_VELOCITY) {
            RotatePoint(&p->velocity, &p->velocity, task->transform);
        }

        ScaleVec(&p->velocity, &p->velocity, IntegrateClampedValue(task->speed, task->speedSpread, kZeroFloat, kParticleSpeedMax));
        spawn--;
        task->liveCount++;
    }

    task->prevPos = task->pos;
done:
    return 1;
}
