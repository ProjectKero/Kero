#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/StepParticleTask.h"
#include "game/UpdateParticleBoxEmitter.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x80038044
 * @note Size: 0x4D8
 *
 * An emitter tick for a ParticleTask (the callback AllocTask gets, no tick of
 * its own to run first): steps the particles (StepParticleTask), then starts
 * the ones owed this frame (emitRate and the unspent fraction in emitAccum,
 * none while paused) in free slots. It draws its ranges the way
 * UpdateParticleEmitter does, but a particle starts at the emitter's position
 * moved a random amount inside the box `prevPos.x` by `prevPos.z` (the task
 * keeps the box's sides there), not along the way the emitter moved. Always
 * returns 0.
 *
 * NonMatching: retail keeps one float fewer live across the loop (saves f25-f31,
 * this compile f24-f31), and the register numbering follows.
 */
s32 UpdateParticleBoxEmitter(void *arg0, f32 dt) {
    ParticleTask *task = (ParticleTask *) arg0;
    s32 spawn;
    s32 i;
    f32 owed;
    TaskParticle *p;

    task->liveCount = StepParticleTask(task, dt);
    owed = (f32) task->emitRate * dt + task->emitAccum;
    spawn = (s32) owed;
    if (task->bounds != NULL && !(task->flags & PARTICLE_TASK_FIXED_POS)) {
        task->pos = task->bounds->pos;
    }
    if (!(task->flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - (f32) spawn;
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

        if (p->age >= lbl_8029D1A0) {
            continue;
        }
        p->age = lbl_8029D1A0;
        p->lifetime = IntegrateClampedValue(task->life, task->lifeSpread, lbl_8029D1A4, lbl_8029D1A8);
        invLife = lbl_8029D1AC / p->lifetime;
        p->color[0] = IntegrateClampedValue(task->colorStart[0], task->colorSpread[0], lbl_8029D1A0, lbl_8029D1AC);
        p->color[1] = IntegrateClampedValue(task->colorStart[1], task->colorSpread[1], lbl_8029D1A0, lbl_8029D1AC);
        p->color[2] = IntegrateClampedValue(task->colorStart[2], task->colorSpread[2], lbl_8029D1A0, lbl_8029D1AC);
        p->color[3] = IntegrateClampedValue(task->colorStart[3], task->colorSpread[3], lbl_8029D1A0, lbl_8029D1AC);
        SubScaleFloat4(p->colorStep, task->colorEnd, p->color, invLife);
        p->size = IntegrateClampedValue(task->size, task->sizeSpread, lbl_8029D1B0, lbl_8029D1A8);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = lbl_8029D1B4 * IntegrateClampedValue(task->gravity, task->gravitySpread, lbl_8029D1B8, lbl_8029D1BC);
        p->gravityRate = invLife * (lbl_8029D1B4 * task->gravityEnd - p->gravityScale);
        p->spare = IntegrateClampedValue(task->spare, task->spareSpread, lbl_8029D1C0, lbl_8029D1C4);
        p->spareRate = task->spareSpread * lbl_8029D1C8 + task->spareSpread * MTRandomFloat();

        p->pos.x = task->prevPos.x * (MTRandomFloat() - lbl_8029D1C8);
        p->pos.y = lbl_8029D1A0;
        p->pos.z = task->prevPos.z * (MTRandomFloat() - lbl_8029D1C8);
        p->prevPos = task->pos;

        azimuth = lbl_8029D1CC * (lbl_8029D1C4 * MTRandomFloat());
        elevation = (lbl_8029D1C4 * fabsf(task->cone)) / lbl_8029D1D0;
        if (!(task->flags & PARTICLE_TASK_CONE_EDGE)) {
            elevation *= MTRandomFloat();
        }
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        if (task->cone < lbl_8029D1A0) {
            p->velocity.x = -p->velocity.x;
            p->velocity.y = -p->velocity.y;
            p->velocity.z = -p->velocity.z;
        }

        if (fabsf(task->radius) > lbl_8029D1A0) {
            if (!(task->flags & PARTICLE_TASK_JITTER_ALONG_VELOCITY)) {
                p->pos.x = task->radius * (lbl_8029D1C8 - MTRandomFloat()) + p->pos.x;
                p->pos.y = task->radius * (lbl_8029D1C8 - MTRandomFloat()) + p->pos.y;
                p->pos.z = task->radius * (lbl_8029D1C8 - MTRandomFloat()) + p->pos.z;
            } else {
                ScaleAddVec(&p->pos, &p->velocity, task->radius, &p->pos);
            }
        }
        if (task->flags & PARTICLE_TASK_ROTATE_VELOCITY) {
            RotatePoint(&p->velocity, &p->velocity, task->transform);
        }

        ScaleVec(&p->velocity, &p->velocity, IntegrateClampedValue(task->speed, task->speedSpread, lbl_8029D1A0, lbl_8029D1D4));
        spawn--;
        task->liveCount++;
    }
    return 0;
}
