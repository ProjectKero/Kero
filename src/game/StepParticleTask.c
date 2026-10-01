#include <dolphin/types.h>
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/SkinBoundsSeed.h"
#include "game/StepParticleTask.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80140FF4.h"
#include "perlin/noise.h"

#pragma explicit_zero_data on
Vec g_particleGravity[2] = { { 0.0f, -9.8f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
#pragma explicit_zero_data off

/**
 * @note Address: 0x80136544
 * @note Size: 0x358
 * @note Match: 99.07% (fuzzy)
 *
 * Steps every live particle of `task` (age not negative) by `dt` seconds. A
 * particle that has reached its lifetime is retired (age -1). Otherwise its
 * position moves along its velocity (remembering where it was), gravity
 * pulls the velocity by gravityScale, noise drifts it when the task's
 * PARTICLE_TASK_NOISE_DRIFT flag is set, and PARTICLE_TASK_REPEL_FROM_ANCHOR
 * pushes it away from the anchor on x and z by how far inside repelRadius it
 * is. The task's own hook may then retire it (by returning 0); a survivor
 * advances its color, size, gravityScale and spare value, is counted, and
 * grows the task's bounds by its size on every axis. The bounds are held in
 * registers across the loop and written back at the end when the task has
 * any (an empty box seeds them otherwise). Returns how many were stepped.
 *
 * The bounds fold is paired-single min/max (ps_sel), which has no C
 * spelling; it is one asm block on the loop's register variables, as in
 * SkinShapePrimitive.
 */
s32 StepParticleTask(void *arg0, f32 dt) {
    ParticleTask *task = (ParticleTask *) arg0;
    register CollisionNode *bounds;
    f32 zero;
    f32 pull;
    register f32 minXY;
    register f32 minZ;
    register f32 maxXY;
    register f32 maxZ;
    TaskParticle *p;
    s32 i;
    s32 live = 0;

    bounds = task->bounds;
    if (bounds != NULL) {
        asm {
            psq_l minXY, 0x20(bounds), 0, 0
            psq_l minZ, 0x28(bounds), 1, 0
            psq_l maxXY, 0x2c(bounds), 0, 0
            psq_l maxZ, 0x34(bounds), 1, 0
        }
    } else {
        register f32 *seed = lbl_8029C004;

        asm {
            psq_l maxXY, 0(seed), 0, 0
            psq_l minXY, 8(seed), 0, 0
            ps_mr maxZ, maxXY
            ps_mr minZ, minXY
        }
    }

    zero = kZeroFloat;
    p = task->particles;
    for (i = 0; i < task->count; i++, p++) {
        f32 age;

        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = kParticleFreeAge;
            continue;
        }

        p->prevPos = p->pos;
        ScaleAddVec(&p->pos, &p->velocity, dt, &p->pos);
        pull = p->gravityScale * dt;
        ScaleAddVec(&p->velocity, &g_particleGravity[0], pull, &p->velocity);

        if (task->flags & PARTICLE_TASK_NOISE_DRIFT) {
            Vec drift;

            drift.x = noise1(p->pos.x);
            drift.y = kZeroFloat;
            drift.z = noise1(p->pos.z);
            if (NormalizeVec3(&drift) > kParticleNoiseMinLength) {
                ScaleAddVec(&p->velocity, &drift, dt, &p->velocity);
            }
        }
        if (task->flags & PARTICLE_TASK_REPEL_FROM_ANCHOR) {
            Vec away;
            f32 strength;

            SubVecXZ(&away, &p->pos, &task->anchor);
            strength = task->repelRadius - NormalizeVec3(&away);
            ScaleAddVec(&p->velocity, &away, strength, &p->velocity);
        }

        if (task->hook != NULL && task->hook(task, p, dt) == 0) {
            p->age = kParticleFreeAge;
            continue;
        }

        fn_80140FF4(p->color, p->colorStep, dt);
        live++;
        p->size = p->sizeRate * dt + p->size;
        p->gravityScale = p->gravityRate * dt + p->gravityScale;
        p->spare = p->spareRate * dt + p->spare;

        {
            register f32 size = p->size;
            register f32 *pos = &p->pos.x;
            register f32 posXY;
            register f32 posZ;
            register f32 loXY;
            register f32 loZ;
            register f32 diffXY;
            register f32 diffZ;

            asm {
                psq_l     posXY, 0(pos), 0, 0
                psq_l     posZ, 8(pos), 1, 0
                ps_sub    loXY, posXY, size
                ps_sub    loZ, posZ, size
                ps_sub    diffXY, minXY, loXY
                ps_sub    diffZ, minZ, loZ
                ps_sel    minXY, diffXY, loXY, minXY
                ps_sel    minZ, diffZ, loZ, minZ
                ps_add    loXY, posXY, size
                ps_add    loZ, posZ, size
                ps_sub    diffXY, maxXY, loXY
                ps_sub    diffZ, maxZ, loZ
                ps_sel    maxXY, diffXY, maxXY, loXY
                ps_sel    maxZ, diffZ, maxZ, loZ
            }
        }
    }

    {
        register CollisionNode *out = task->bounds;

        if (out != NULL) {
            asm {
                psq_st minXY, 0x20(out), 0, 0
                psq_st minZ, 0x28(out), 1, 0
                psq_st maxXY, 0x2c(out), 0, 0
                psq_st maxZ, 0x34(out), 1, 0
            }
        }
    }
    return live;
}
