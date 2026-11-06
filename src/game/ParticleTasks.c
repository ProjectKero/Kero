#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/Mtx44.h"
#include "game/TexBindingCache.h"
#include "game/ParticleTasks.h"
#include "game/ParticleTaskManager.h"
#include "game/MathConstants.h"
#include "game/ParticleEmitter.h"
#include "game/PsVec.h"
#include "game/Vec3Math.h"
#include "perlin/noise.h"
#include "game/Actor.h"
#include "game/TextureCacheEntry.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/TrigPoly.h"
#include "game/fabsf.h"
#include <stddef.h>

#pragma explicit_zero_data on

#pragma explicit_zero_data off

ParticleTaskManager *g_particleTaskManager;

Vec g_particleGravity[2] = { { 0.0f, -9.8f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

/**
 * @note Address: 0x80137018
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Draws a value around `value`: unless `rate` is exactly zero, adds `rate *
 * MTRandomFloat()`, then clamps the result to [min, max]. Everything that
 * gives a spawned object a random size, lifetime or color uses it.
 */
f32 RandomSpreadClamped(f32 value, f32 rate, f32 min, f32 max) {
    f32 result = value;

    if (0.0f != rate) {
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
 * @note Match: 100%
 *
 * Runs a ParticleEmitter as an emitter. Its own tick, if it has one, goes first
 * (a negative result ends the task and returns 0, zero skips the rest);
 * then the particles are stepped (StepParticleTask) and the emission owed
 * this frame is worked out from emitRate and the unspent fraction in
 * emitAccum. Unless PARTICLE_TASK_PAUSED, that many free slots are started:
 * each takes a lifetime, a color, a size, a gravity scale and a roll
 * drawn from the task's ranges (RandomSpreadClamped), the rates that
 * carry them to their end values over the lifetime, a position at a random
 * point of the way the emitter moved since last time (jittered by `radius`),
 * and a velocity picked inside the spawn cone and scaled by a drawn speed.
 * Returns 0 if the task's tick ended it, 1 otherwise.
 */
s32 UpdateParticleEmitter(ParticleEmitter *task, f32 dt) {
    s32 spawn;
    s32 i;
    f32 owed;
    TaskParticle *p;
    Vec emitVel;

    if (task->header.tick != NULL) {
        s32 result = task->header.tick(task, dt);

        if (result < 0) {
            return 0;
        }
        if (result == 0) {
            goto done;
        }
    }

    task->liveCount = StepParticleTask(task, dt);
    owed = task->emitRate * dt + task->emitAccum;
    spawn = owed;
    if (task->header.bounds != NULL && !(task->header.flags & PARTICLE_TASK_FIXED_POS)) {
        task->pos = task->header.bounds->pos;
    }
    if (!(task->header.flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - spawn;
        SubVec(&emitVel, &task->pos, &task->prevPos);
        ScaleVec(&emitVel, &emitVel, 1.0f / dt);
    } else {
        task->emitAccum = owed;
        spawn = 0;
    }

    p = task->particles;
    for (i = 0; spawn > 0 && i < task->header.count; i++, p++) {
        f32 invLife;
        f32 azimuth;
        f32 elevation;
        f32 elevationSin;
        f32 elevationCos;
        f32 azimuthSin;
        f32 azimuthCos;

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = RandomSpreadClamped(task->life, task->lifeSpread, 0.01f, 10.0f);
        invLife = 1.0f / p->lifetime;
        p->color[0] = RandomSpreadClamped(task->colorStart[0], task->colorSpread[0], 0.0f, 1.0f);
        p->color[1] = RandomSpreadClamped(task->colorStart[1], task->colorSpread[1], 0.0f, 1.0f);
        p->color[2] = RandomSpreadClamped(task->colorStart[2], task->colorSpread[2], 0.0f, 1.0f);
        p->color[3] = RandomSpreadClamped(task->colorStart[3], task->colorSpread[3], 0.0f, 1.0f);
        SubScaleFloat4(p->colorStep, task->colorEnd, p->color, invLife);
        p->size = RandomSpreadClamped(task->size, task->sizeSpread, 0.001f, 10.0f);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = 9.8f * RandomSpreadClamped(task->gravity, task->gravitySpread, -5.0f, 5.0f);
        p->gravityRate = invLife * (9.8f * task->gravityEnd - p->gravityScale);
        p->roll = RandomSpreadClamped(task->roll, task->rollSpread, -PI_F, PI_F);
        p->rollRate = task->rollSpread / 2.0f + task->rollSpread * MTRandomFloat();

        ScaleAddVec(&p->pos, &emitVel, dt * MTRandomFloat(), &task->prevPos);
        p->prevPos = task->pos;

        azimuth = 2.0f * (PI_F * MTRandomFloat());
        elevation = (PI_F * fabsf(task->cone)) / 180.0f;
        if (!(task->header.flags & PARTICLE_TASK_CONE_EDGE)) {
            elevation *= MTRandomFloat();
        }
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        if (task->cone < 0.0f) {
            p->velocity.x = -p->velocity.x;
            p->velocity.y = -p->velocity.y;
            p->velocity.z = -p->velocity.z;
        }

        if (fabsf(task->radius) > 0.0f) {
            if (!(task->header.flags & PARTICLE_TASK_JITTER_ALONG_VELOCITY)) {
                p->pos.x = task->radius * (0.5f - MTRandomFloat()) + p->pos.x;
                p->pos.y = task->radius * (0.5f - MTRandomFloat()) + p->pos.y;
                p->pos.z = task->radius * (0.5f - MTRandomFloat()) + p->pos.z;
            } else {
                ScaleAddVec(&p->pos, &p->velocity, task->radius, &p->pos);
            }
        }
        if (task->header.flags & PARTICLE_TASK_ROTATE_VELOCITY) {
            RotatePoint(&p->velocity, &p->velocity, task->transform);
        }

        ScaleVec(&p->velocity, &p->velocity, RandomSpreadClamped(task->speed, task->speedSpread, 0.0f, 250.0f));
        spawn--;
        task->liveCount++;
    }

    task->prevPos = task->pos;
done:
    return 1;
}

/**
 * @note Address: 0x8013689C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Writes the texture-cache handle of the task manager's texture slot
 * `slot` into `ctx`+4, loading the texture (unbound) first if needed; -1
 * if the manager isn't allocated or the slot is empty. Called by
 * BeginAdditiveParticleDraw and SetParticleQuadBlendState before binding.
 */
void ResolveParticleTaskManagerTexture(void *ctx, s32 slot) {
    ParticleTaskManager *manager = g_particleTaskManager;
    TextureCacheEntry *texture;
    s32 result;

    if (manager != NULL && (texture = manager->textures[slot]) != NULL) {
        if (texture->handle == -1) {
            LoadTextureCacheEntry(texture, 0, 0);
        }
        result = manager->textures[slot]->handle;
    } else {
        result = -1;
    }

    ((ParticleEmitter *) ctx)->header.texture = result;
}

/**
 * @note Address: 0x80136544
 * @note Size: 0x358
 * @note Match: 100%
 *
 * Steps every live particle of `task` (age not negative) by `dt` seconds. A
 * particle that has reached its lifetime is retired (age -1). Otherwise its
 * position moves along its velocity (remembering where it was), gravity
 * pulls the velocity by gravityScale, noise drifts it when the task's
 * PARTICLE_TASK_NOISE_DRIFT flag is set, and PARTICLE_TASK_REPEL_FROM_POS
 * pushes it away from the task position on x and z by how far inside radius it
 * is. The task's own hook may then retire it (by returning 0); a survivor
 * advances its color, size, gravityScale and roll, is counted, and
 * grows the task's bounds by its size on every axis. The bounds are kept
 * in locals across the loop and written back at the end when the task has
 * any (an empty box seeds them otherwise). Returns how many were stepped.
 *
 * The bounds fold is paired-single min/max (ps_sel), as in
 * SkinShapePrimitive.
 *
 * Asm: paired-single instructions have no C form.
 */
s32 StepParticleTask(ParticleEmitter *task, f32 dt) {
    register Actor *bounds;
    f32 zero;
    f32 pull;
    register f32 minXY;
    register f32 minZ;
    register f32 maxXY;
    register f32 maxZ;
    TaskParticle *p;
    s32 i;
    s32 live = 0;
#ifndef __MWERKS__
    Vec boundsMin;
    Vec boundsMax;
#endif

    bounds = task->header.bounds;
    if (bounds != NULL) {
#ifdef __MWERKS__ // clang-format off
        asm {
            psq_l minXY, 0x20(bounds), 0, 0
            psq_l minZ, 0x28(bounds), 1, 0
            psq_l maxXY, 0x2c(bounds), 0, 0
            psq_l maxZ, 0x34(bounds), 1, 0
        }
#else // clang-format on
        boundsMin = bounds->extentMin;
        boundsMax = bounds->extentMax;
#endif
    } else {
        register f32 *seed = g_emptyBoundsSeed;

#ifdef __MWERKS__ // clang-format off
        asm {
            psq_l maxXY, 0(seed), 0, 0
            psq_l minXY, 8(seed), 0, 0
            ps_mr maxZ, maxXY
            ps_mr minZ, minXY
        }
#else // clang-format on
        boundsMax.x = boundsMax.z = seed[0];
        boundsMax.y = seed[1];
        boundsMin.x = boundsMin.z = seed[2];
        boundsMin.y = seed[3];
#endif
    }

    zero = 0.0f;
    p = task->particles;
    for (i = 0; i < task->header.count; i++, p++) {
        f32 age;

        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }

        p->prevPos = p->pos;
        ScaleAddVec(&p->pos, &p->velocity, dt, &p->pos);
        pull = p->gravityScale * dt;
        ScaleAddVec(&p->velocity, &g_particleGravity[0], pull, &p->velocity);

        if (task->header.flags & PARTICLE_TASK_NOISE_DRIFT) {
            Vec drift;

            drift.x = noise1(p->pos.x);
            drift.y = 0.0f;
            drift.z = noise1(p->pos.z);
            if (NormalizeVec3(&drift) > 1e-7f) {
                ScaleAddVec(&p->velocity, &drift, dt, &p->velocity);
            }
        }
        if (task->header.flags & PARTICLE_TASK_REPEL_FROM_POS) {
            Vec away;
            f32 strength;

            SubVecXZ(&away, &p->pos, &task->pos);
            strength = task->radius - NormalizeVec3(&away);
            ScaleAddVec(&p->velocity, &away, strength, &p->velocity);
        }

        if (task->header.hook != NULL && task->header.hook(task, p, dt) == 0) {
            p->age = -1.0f;
            continue;
        }

        AddScaledVec4(p->color, p->colorStep, dt);
        live++;
        p->size = p->sizeRate * dt + p->size;
        p->gravityScale = p->gravityRate * dt + p->gravityScale;
        p->roll = p->rollRate * dt + p->roll;

        {
            register f32 size = p->size;
            register f32 *pos = &p->pos.x;
            register f32 posXY;
            register f32 posZ;
            register f32 loXY;
            register f32 loZ;
            register f32 diffXY;
            register f32 diffZ;

#ifdef __MWERKS__ // clang-format off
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
#else // clang-format on
            {
                /* Grow the bounds to hold the particle's size-wide cube. */
                f32 lo;
                f32 hi;

                lo = pos[0] - size;
                if (boundsMin.x - lo >= 0.0f) boundsMin.x = lo;
                lo = pos[1] - size;
                if (boundsMin.y - lo >= 0.0f) boundsMin.y = lo;
                lo = pos[2] - size;
                if (boundsMin.z - lo >= 0.0f) boundsMin.z = lo;
                hi = pos[0] + size;
                if (!(boundsMax.x - hi >= 0.0f)) boundsMax.x = hi;
                hi = pos[1] + size;
                if (!(boundsMax.y - hi >= 0.0f)) boundsMax.y = hi;
                hi = pos[2] + size;
                if (!(boundsMax.z - hi >= 0.0f)) boundsMax.z = hi;
            }
#endif
        }
    }

    {
        register Actor *out = task->header.bounds;

        if (out != NULL) {
#ifdef __MWERKS__ // clang-format off
            asm {
                psq_st minXY, 0x20(out), 0, 0
                psq_st minZ, 0x28(out), 1, 0
                psq_st maxXY, 0x2c(out), 0, 0
                psq_st maxZ, 0x34(out), 1, 0
            }
#else // clang-format on
            out->extentMin = boundsMin;
            out->extentMax = boundsMax;
#endif
        }
    }
    return live;
}

/**
 * @note Address: 0x801364B8
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Allocates a zeroed task manager with room for `count` tasks, clears its
 * texture slots and installs it as g_particleTaskManager (NULL on allocation
 * failure). Called once from InitScene.
 */
ParticleTaskManager *AllocParticleTaskManager(s32 count) {
    s32 size = count * sizeof(void *) + sizeof(ParticleTaskManager);
    ParticleTaskManager *mgr = Z_Malloc(size);

    if (mgr != NULL) {
        memset(mgr, 0, size);
        mgr->taskCount = count;
        mgr->textures[0] = NULL;
        mgr->textures[1] = NULL;
        mgr->textures[2] = NULL;
        mgr->textures[3] = NULL;
        mgr->textures[4] = NULL;
        mgr->textures[5] = NULL;
        mgr->textures[6] = NULL;
        mgr->textures[7] = NULL;
    }
    g_particleTaskManager = mgr;
    return mgr;
}

/**
 * @note Address: 0x80136408
 * @note Size: 0xB0
 * @note Match: 100%
 *
 * Empties g_particleTaskManager for the next scene: frees every pooled task and
 * unloads and clears every texture slot. Called from ResetScene.
 */
void ResetParticleTaskManager(void) {
    ParticleTaskManager *manager;

    if ((manager = g_particleTaskManager) != NULL) {
        s32 i;

        for (i = 0; i < manager->taskCount; i++) {
            FREE_IF_USED(manager->tasks[i]);
        }

        for (i = 0; i < 8; i++) {
            if (manager->textures[i] != NULL) {
                ResetResourceSlotToUnloaded(manager->textures[i]);
                manager->textures[i] = NULL;
            }
        }
    }
}

/* Marks every particle of a fresh task as unborn. */
static inline void MarkParticlesUnborn(s32 count, ParticleEmitter *task) {
    s32 i;

    for (i = 0; i < count; i++) {
        task->particles[i].age = -1.0f;
    }
}

/* A new task of `count` elements of `stride` bytes after its 0x110-byte header, cleared and set up to
 * run `tick`, or NULL when the heap is full. */
static inline ParticleEmitter *NewParticleTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, u32 stride) {
    ParticleEmitter *task;
    u32 size = count * stride + 0x110;

    task = Z_Malloc(size);

    if (task != NULL) {
        memset(task, 0, size);
        task->header.tick = tick;
        task->header.hook = (void *) userData;
        task->header.texture = -1;

        if (initVec != NULL) {
            task->pos = *(Vec *) initVec;
            task->prevPos = task->pos;
        }

        task->header.count = count;
        task->header.stride = stride;

        if (stride == 0x70) {
            MarkParticlesUnborn(count, task);
        }

        Mtx44Identity(task->transform);
    }
    return task;
}

/**
 * @note Address: 0x80136270
 * @note Size: 0x198
 * @note Match: 100%
 *
 * Allocates a task with room for `count` elements of `stride` bytes after
 * its 0x110-byte header and registers it in the first free entry of
 * g_particleTaskManager's pool. Returns NULL if there is no manager or no free
 * entry (without allocating), or if the allocation fails (leaving the entry
 * free).
 *
 * The zeroed task gets `tick` at +0x10, `userData` at +0x14 and -1 at +0x4;
 * `initVec`, if given, is copied to both +0x88 and +0x7C. `count` and
 * `stride` are stored at +0xE/+0x1A, 0x70-byte elements have their first
 * float set to -1.0f, and +0xA0 is set to the identity matrix.
 */
void *AllocParticleTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, u32 stride) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 maxSlots;
    s32 index;

    if (manager != NULL) {
        maxSlots = manager->taskCount;

        for (index = 0; index < maxSlots; index++) {
            if (manager->tasks[index] == NULL) {
                ParticleEmitter *task = NewParticleTask(count, initVec, tick, userData, stride);

                manager->tasks[index] = task;

                return manager->tasks[index];
            }
        }
    }

    return NULL;
}

/**
 * @note Address: 0x801361E8
 * @note Size: 0x88
 * @note Match: 100%
 *
 * The release counterpart to AllocParticleTask: finds `task` in the task
 * manager's pool, frees it and clears its entry, returning TRUE. Returns
 * FALSE if the manager isn't allocated yet or `task` isn't in the pool.
 */
BOOL FreeTaskFromPool(ParticleEmitter *task) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 count;
    s32 i;

    if (manager != NULL) {
        count = manager->taskCount;
        for (i = 0; i < count; i++) {
            if (task == manager->tasks[i]) {
                Z_Free(task);
                manager->tasks[i] = NULL;
                return TRUE;
            }
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8013617C
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Returns the texture-cache handle of the task manager's texture slot
 * `slot`, loading the texture (unbound) first if needed. Returns -1 if the
 * manager isn't allocated yet or the slot is empty.
 */
s32 GetParticleTaskManagerSlotId(s32 slot) {
    ParticleTaskManager *manager = g_particleTaskManager;
    TextureCacheEntry *texture;
    s32 result;

    if (manager != NULL && (texture = manager->textures[slot]) != NULL) {
        if (texture->handle == -1) {
            LoadTextureCacheEntry(texture, 0, 0);
        }
        result = manager->textures[slot]->handle;
    } else {
        result = -1;
    }
    return result;
}

/**
 * @note Address: 0x80136160
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Stores `texture` in the task manager's texture slot `slot`. A no-op if
 * the manager hasn't been allocated yet. Every game state's init passes
 * slot 0 and resource slot 1.
 */
void SetParticleTaskManagerSlot(s32 slot, TextureCacheEntry *texture) {
    ParticleTaskManager *manager = g_particleTaskManager;

    if (manager != NULL) {
        manager->textures[slot] = texture;
    }
}
