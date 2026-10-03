#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/AddScaledVec4.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleQuads.h"
#include "game/Message.h"
#include "game/QuadParticleTask.h"
#include "game/ParticleTask.h"
#include "game/DrawParticleTaskQuads.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/CosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/Vec3NormalizeH.h"
#include "game/GetInverseViewRotation.h"
#include "game/UpdateQuadParticleEmitter.h"
#include "game/EmptyBoundsSeed.h"
#include "game/MathConstants.h"
#include "perlin/noise.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/StepParticleTask.h"
#include "game/UpdateParticleBoxEmitter.h"
#include "game/fabsf.h"
#include "game/ParticleTexCoords.h"
#include "game/SetMessageBlendState.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/ParticleEmitter.h"
#include "game/UpdateDelayedEmitter.h"



/* Gravity on the particles. */
Vec g_quadParticleGravity = { 0.0f, -9.8f, 0.0f };



/* Texture coordinates (u, v) of the whole texture and of its 4x2 grid of cells. */
s16 g_quadParticleFullUvs[4][2] = {
    { 0x0000, 0x0000 }, { 0x0000, 0x4000 }, { 0x4000, 0x0000 }, { 0x4000, 0x4000 },
};



s16 g_quadParticleCellUvs[32][2] = {
    { 0x0000, 0x0000 }, { 0x0000, 0x2000 }, { 0x1000, 0x0000 }, { 0x1000, 0x2000 },
    { 0x1000, 0x0000 }, { 0x1000, 0x2000 }, { 0x2000, 0x0000 }, { 0x2000, 0x2000 },
    { 0x2000, 0x0000 }, { 0x2000, 0x2000 }, { 0x3000, 0x0000 }, { 0x3000, 0x2000 },
    { 0x3000, 0x0000 }, { 0x3000, 0x2000 }, { 0x4000, 0x0000 }, { 0x4000, 0x2000 },
    { 0x0000, 0x2000 }, { 0x0000, 0x4000 }, { 0x1000, 0x2000 }, { 0x1000, 0x4000 },
    { 0x1000, 0x2000 }, { 0x1000, 0x4000 }, { 0x2000, 0x2000 }, { 0x2000, 0x4000 },
    { 0x2000, 0x2000 }, { 0x2000, 0x4000 }, { 0x3000, 0x2000 }, { 0x3000, 0x4000 },
    { 0x3000, 0x2000 }, { 0x3000, 0x4000 }, { 0x4000, 0x2000 }, { 0x4000, 0x4000 },
};

/**
 * @note Address: 0x80038044
 * @note Size: 0x4D8
 * @note Match: 96.72% (fuzzy)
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

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = IntegrateClampedValue(task->life, task->lifeSpread, 0.01f, 10.0f);
        invLife = 1.0f / p->lifetime;
        p->color[0] = IntegrateClampedValue(task->colorStart[0], task->colorSpread[0], 0.0f, 1.0f);
        p->color[1] = IntegrateClampedValue(task->colorStart[1], task->colorSpread[1], 0.0f, 1.0f);
        p->color[2] = IntegrateClampedValue(task->colorStart[2], task->colorSpread[2], 0.0f, 1.0f);
        p->color[3] = IntegrateClampedValue(task->colorStart[3], task->colorSpread[3], 0.0f, 1.0f);
        SubScaleFloat4(p->colorStep, task->colorEnd, p->color, invLife);
        p->size = IntegrateClampedValue(task->size, task->sizeSpread, 0.001f, 10.0f);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = 9.8f * IntegrateClampedValue(task->gravity, task->gravitySpread, -5.0f, 5.0f);
        p->gravityRate = invLife * (9.8f * task->gravityEnd - p->gravityScale);
        p->spare = IntegrateClampedValue(task->spare, task->spareSpread, -3.1415927f, 3.1415927f);
        p->spareRate = task->spareSpread * 0.5f + task->spareSpread * MTRandomFloat();

        p->pos.x = task->prevPos.x * (MTRandomFloat() - 0.5f);
        p->pos.y = 0.0f;
        p->pos.z = task->prevPos.z * (MTRandomFloat() - 0.5f);
        p->prevPos = task->pos;

        azimuth = 2.0f * (3.1415927f * MTRandomFloat());
        elevation = (3.1415927f * fabsf(task->cone)) / 180.0f;
        if (!(task->flags & PARTICLE_TASK_CONE_EDGE)) {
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
            if (!(task->flags & PARTICLE_TASK_JITTER_ALONG_VELOCITY)) {
                p->pos.x = task->radius * (0.5f - MTRandomFloat()) + p->pos.x;
                p->pos.y = task->radius * (0.5f - MTRandomFloat()) + p->pos.y;
                p->pos.z = task->radius * (0.5f - MTRandomFloat()) + p->pos.z;
            } else {
                ScaleAddVec(&p->pos, &p->velocity, task->radius, &p->pos);
            }
        }
        if (task->flags & PARTICLE_TASK_ROTATE_VELOCITY) {
            RotatePoint(&p->velocity, &p->velocity, task->transform);
        }

        ScaleVec(&p->velocity, &p->velocity, IntegrateClampedValue(task->speed, task->speedSpread, 0.0f, 250.0f));
        spawn--;
        task->liveCount++;
    }
    return 0;
}

/**
 * @note Address: 0x8003851C
 * @note Size: 0x3F4
 * @note Match: 97.16% (fuzzy)
 *
 * Draw callback of a QuadParticleTask: every live particle is a quad facing
 * the camera, `size` either side of its position (turned by `angle` when that
 * is not 0), white with the particle's alpha, whose texture coordinates are
 * four entries of the table `frame` selects. The camera matrix is moved to
 * each particle (to the task's own position when `drawFlags` has bit 2), in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards
 * if SetMessageBlendState had switched it off.
 *
 * NonMatching: register numbering, and where the zero constant is loaded.
 */
void DrawParticleQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    s32 fogWasOn;
    s32 i;
    QuadParticle *p;

    if (((QuadParticleTask *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = SetMessageBlendState(item);
        if (((QuadParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        if (((QuadParticleTask *) item)->table != 3) {
            GXSetArray(GX_VA_TEX0, g_quadParticleFullUvs, 4);
        } else {
            GXSetArray(GX_VA_TEX0, g_quadParticleCellUvs, 4);
        }
        p = ((QuadParticleTask *) item)->particles;
        for (i = 0; i < ((QuadParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                u8 *c = (u8 *) &packed;

                packed = (u8) (u32) (255.0f * p->alpha) | 0xFFFFFF00;
                if (p->angle != 0.0f) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->angle);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = 0.0f;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = 0.0f;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = 0.0f;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = 0.0f;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = 0.0f;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = 0.0f;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = 0.0f;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = 0.0f;
                }
                if (((QuadParticleTask *) item)->flags & 0x20) {
                    if (((QuadParticleTask *) item)->drawFlags & 2) {
                        TransformPoint(&cameraMtx.m[3][0], &((QuadParticleTask *) item)->pos, worldMtx.m);
                    } else {
                        TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                    }
                } else if (((QuadParticleTask *) item)->drawFlags & 2) {
                    cameraMtx.m[3][0] = ((QuadParticleTask *) item)->pos.x;
                    cameraMtx.m[3][1] = ((QuadParticleTask *) item)->pos.y;
                    cameraMtx.m[3][2] = ((QuadParticleTask *) item)->pos.z;
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = (p->frame * 4) & 0xFC;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 2;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 3;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = p->frame * 4 + 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x80038910
 * @note Size: 0x4E8
 * @note Match: 99.97% (fuzzy)
 *
 * The emitter tick of a QuadParticleTask: steps the particles
 * (StepQuadParticles), then starts the ones owed this frame (emitRate and the
 * unspent fraction in emitAccum, none while paused) in free slots, each with
 * lifetime, alpha, size, gravity pull and turn drawn from the task's ranges,
 * the rates that carry them to their end values over the lifetime, a position
 * at a random point of the way the emitter moved since last time (jittered by
 * `radius`) and a direction picked inside the spawn cone. Always returns 0.
 */
s32 UpdateQuadParticleEmitter(void *arg0, f32 dt) {
    QuadParticleTask *task = (QuadParticleTask *) arg0;
    s32 spawn;
    s32 i;
    f32 owed;
    QuadParticle *p;
    Vec emitVel;

    task->liveCount = StepQuadParticles(task, dt);
    owed = (f32) task->emitRate * dt + task->emitAccum;
    spawn = (s32) owed;
    if (task->bounds != NULL && !(task->flags & PARTICLE_TASK_FIXED_POS)) {
        task->pos = task->bounds->pos;
    }
    if (!(task->flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - (f32) spawn;
        SubVec(&emitVel, &task->pos, &task->prevPos);
        ScaleVec(&emitVel, &emitVel, 1.0f / dt);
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

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = IntegrateClampedValue(task->life, task->lifeSpread, 0.01f, 10.0f);
        invLife = 1.0f / p->lifetime;
        p->alpha = IntegrateClampedValue(task->alpha, task->alphaSpread, 0.0f, 1.0f);
        p->alphaRate = invLife * (task->alphaEnd - p->alpha);
        p->size = IntegrateClampedValue(task->size, task->sizeSpread, 0.001f, 10.0f);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = 9.8f * IntegrateClampedValue(task->gravity, task->gravitySpread, -5.0f, 5.0f);
        p->gravityRate = invLife * (9.8f * task->gravityEnd - p->gravityScale);
        p->angle = IntegrateClampedValue(task->spare, task->spareSpread, -3.1415927f, 3.1415927f);
        p->angleRate = task->spareSpread * 0.5f + task->spareSpread * MTRandomFloat();

        ScaleAddVec(&p->pos, &emitVel, dt * MTRandomFloat(), &task->prevPos);
        p->prevPos = task->pos;

        azimuth = 2.0f * (3.1415927f * MTRandomFloat());
        elevation = (3.1415927f * fabsf(task->cone)) / 180.0f;
        if (!(task->flags & PARTICLE_TASK_CONE_EDGE)) {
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
            if (!(task->flags & PARTICLE_TASK_JITTER_ALONG_VELOCITY)) {
                p->pos.x = task->radius * (0.5f - MTRandomFloat()) + p->pos.x;
                p->pos.y = task->radius * (0.5f - MTRandomFloat()) + p->pos.y;
                p->pos.z = task->radius * (0.5f - MTRandomFloat()) + p->pos.z;
            } else {
                ScaleAddVec(&p->pos, &p->velocity, task->radius, &p->pos);
            }
        }
        if (task->flags & PARTICLE_TASK_ROTATE_VELOCITY) {
            RotatePoint(&p->velocity, &p->velocity, task->transform);
        }

        p->speed = IntegrateClampedValue(task->speed, task->speedSpread, 0.0f, 250.0f);
        spawn--;
        p->speedRate = invLife * (task->speedEnd - p->speed);
        p->tick = 0;
        p->frame = 0;
        p->unk48 = 0;
        task->liveCount++;
    }

    task->prevPos = task->pos;
    return 0;
}

/**
 * @note Address: 0x80038DF8
 * @note Size: 0x3E4
 * @note Match: 98.86% (fuzzy)
 *
 * Steps every live particle of a QuadParticleTask by `dt` seconds (AllocTask
 * is given it as userData, and the emitter calls it first). A particle ages
 * and, past its lifetime, is freed; otherwise it moves `speed` along its
 * direction, gravity pulls the direction, speed follows a cosine between the
 * task's speed and its end speed, noise and the repel from the emitter
 * (PARTICLE_TASK_NOISE_DRIFT, PARTICLE_TASK_REPEL_FROM_POS) bend the
 * direction, alpha, size, gravity pull and angle advance by their rates and,
 * for table 3, the animation frame moves on. The task's bounds are grown to
 * hold each particle. Returns how many were stepped.
 */
s32 StepQuadParticles(void *arg0, f32 dt) {
    QuadParticleTask *task = (QuadParticleTask *) arg0;
    register Actor *bounds;
    register f32 minXY;
    register f32 minZ;
    register f32 maxXY;
    register f32 maxZ;
    QuadParticle *p;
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
        register f32 *seed = g_emptyBoundsSeed;

        asm {
            psq_l maxXY, 0(seed), 0, 0
            psq_l minXY, 8(seed), 0, 0
            ps_mr maxZ, maxXY
            ps_mr minZ, minXY
        }
    }

    p = task->particles;
    for (i = 0; i < task->count; i++, p++) {
        f32 age;
        f32 pull;
        f32 gravityPull;
        f32 base;

        if (p->age < 0.0f) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }

        p->prevPos = p->pos;
        pull = p->speed * dt;
        ScaleAddVec(&p->pos, &p->velocity, pull, &p->pos);
        gravityPull = p->gravityScale * dt;
        ScaleAddVec(&p->velocity, &g_quadParticleGravity, gravityPull, &p->velocity);
        NormalizeVec3(&p->velocity);
        base = task->speed;
        p->speed = (task->speedEnd - (base + p->speedRate)) * CosPoly(1.5707964f * (1.0f - p->age / p->lifetime)) + base;

        if (task->flags & PARTICLE_TASK_NOISE_DRIFT) {
            Vec drift;

            drift.x = noise1(p->pos.x);
            drift.y = 0.0f;
            drift.z = noise1(p->pos.z);
            if (NormalizeVec3(&drift) > 1e-07f) {
                ScaleAddVec(&p->velocity, &drift, dt, &p->velocity);
            }
        }
        if (task->flags & PARTICLE_TASK_REPEL_FROM_POS) {
            Vec away;
            f32 strength;

            SubVecXZ(&away, &p->pos, &task->pos);
            strength = task->radius - NormalizeVec3(&away);
            ScaleAddVec(&p->velocity, &away, strength, &p->velocity);
        }

        p->alpha = p->alphaRate * dt + p->alpha;
        p->size = p->sizeRate * dt + p->size;
        p->gravityScale = p->gravityRate * dt + p->gravityScale;
        p->angle = p->angleRate * dt + p->angle;
        if (task->table == 3) {
            p->tick++;
            if (p->tick >= task->frameDelay) {
                p->tick = 0;
                p->frame++;
                if (p->frame >= task->frameRows) {
                    p->frame = 0;
                }
            }
        }

        {
            register f32 size = p->size;
            register f32 *pos = &p->pos.x;
            register f32 posXY;
            register f32 posZ;
            register f32 loXY;
            register f32 loZ;
            register f32 diffXY;
            register f32 diffZ;

            live++;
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
        register Actor *out = task->bounds;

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

/**
 * @note Address: 0x800391DC
 * @note Size: 0x39C
 * @note Match: 99.52% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are camera-facing quads in
 * their own color, `size` either side of the particle's position (turned by
 * its `spare` angle when that is not 0), with texture coordinates from the
 * table the task's `vertexArray` row picks (the first table when it is 0).
 * The camera matrix is moved to each particle, in the node's space when
 * `flags` has bit 0x20. Fog is put back afterwards if SetMessageBlendState
 * had switched it off.
 */
void DrawParticleTaskQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    f32 sinA;
    f32 cosA;
    u8 color[4];
    u8 *c;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = SetMessageBlendState(item);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        if (((ParticleTask *) item)->vertexArray == 0) {
            GXSetArray(GX_VA_TEX0, g_quadParticleFullUvs, 4);
        } else {
            GXSetArray(GX_VA_TEX0, g_ringUvRows + ((ParticleTask *) item)->vertexArray * 8, 4);
        }
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                if (p->spare != 0.0f) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = 0.0f;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = 0.0f;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = 0.0f;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = 0.0f;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = 0.0f;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = 0.0f;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = 0.0f;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = 0.0f;
                }
                if (((ParticleTask *) item)->flags & 0x20) {
                    TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 0;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 2;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 3;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x80039578
 * @note Size: 0x20C
 * @note Match: 100.00% (fuzzy)
 *
 * This function shares SetActorTexturedBlendState's
 * (game/SetActorTexturedBlendState.c) exact opening
 * (GetRenderOption/SetRenderOption(0x89,0)) and closing (SetRenderOption
 * 0x1B/0x13/0x14/0xE/0xF/0x19/0x18) shape - using the same real
 * SetChannelParams/SetSlotOption/SetRenderOption signatures - but
 * branches on ctx+0xA between 2 bodies instead of always taking the
 * "textured" one: if ctx+0xA is 0, binds the real text texture id at ctx+8
 * and installs a single channel-param call; otherwise unbinds
 * (BindTextTexture(-1)), does the same texture-id fixup +
 * TEV/texcoordgen/8-slot-option setup as the actor version but with 2
 * channel-param calls (channels 0 and 2) instead of 1.
 */
s32 SetMessageBlendState(void *ctx) {
    s32 tmp;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &tmp);
    if (tmp != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);

    if (*(u16 *) ((u8 *) ctx + 0xA) == 0) {
        BindTextTexture(*(u16 *) ((u8 *) ctx + 8));
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
    } else {
        BindTextTexture(-1);

        if ((u32) (*(s32 *) ((u8 *) ctx + 4) + 0x10000) == 0xFFFF) {
            ResolveTaskManagerTexture(ctx, *(u16 *) ((u8 *) ctx + 8));
        }

        SetTexObjByIndex(0, *(s32 *) ((u8 *) ctx + 4));
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 7);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 5);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
        SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    }

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (*(u16 *) ((u8 *) ctx + 0x18) >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return tmp;
}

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
    if (remaining > 0.0f) {
        return 0;
    }
    spawn = 0;
    p = emitter->particles;
    for (i = spawn; i < emitter->count; i++, p++) {
        if (p->age < 0.0f) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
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
        ScaleVec(&emitVel, &emitVel, 1.0f / dt);
    } else {
        emitter->emitAccum = owed;
        spawn = 0;
    }

    p = emitter->particles;
    for (i = 0; spawn > 0 && i < emitter->count; i++, p++) {
        f32 invLife;

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = IntegrateClampedValue(emitter->life, emitter->lifeSpread, 0.01f, 10.0f);
        invLife = 1.0f / p->lifetime;
        p->channel[1].value = IntegrateClampedValue(0.0f, emitter->channel1Spread, 0.0f, 50.0f);
        p->channel[1].rate = emitter->channel1Rate * invLife;
        p->channel[0].value = IntegrateClampedValue(emitter->channel0Start, emitter->channel0Spread, 0.0f, 50.0f);
        p->channel[0].rate = emitter->channel0Start * invLife;
        p->colorA[0] = IntegrateClampedValue(emitter->colorAStart[0], emitter->colorASpread[0], 0.0f, 1.0f);
        p->colorA[1] = IntegrateClampedValue(emitter->colorAStart[1], emitter->colorASpread[1], 0.0f, 1.0f);
        p->colorA[2] = IntegrateClampedValue(emitter->colorAStart[2], emitter->colorASpread[2], 0.0f, 1.0f);
        p->colorA[3] = IntegrateClampedValue(emitter->colorAStart[3], emitter->colorASpread[3], 0.0f, 1.0f);
        p->colorB[0] = IntegrateClampedValue(emitter->colorBStart[0], emitter->colorBSpread[0], 0.0f, 1.0f);
        p->colorB[1] = IntegrateClampedValue(emitter->colorBStart[1], emitter->colorBSpread[1], 0.0f, 1.0f);
        p->colorB[2] = IntegrateClampedValue(emitter->colorBStart[2], emitter->colorBSpread[2], 0.0f, 1.0f);
        p->colorB[3] = IntegrateClampedValue(emitter->colorBStart[3], emitter->colorBSpread[3], 0.0f, 1.0f);
        SubScaleFloat4(p->colorAStep, emitter->colorAEnd, p->colorA, invLife);
        SubScaleFloat4(p->colorBStep, emitter->colorBEnd, p->colorB, invLife);
        p->channel[3].value = IntegrateClampedValue(emitter->channel3Start, emitter->channel3Spread, 0.0f, 1.5707964f);
        spawn--;
        p->channel[3].rate = invLife * (emitter->channel3End - emitter->channel3Start);
        p->channel[2].value = emitter->channel2Start;
        p->channel[2].rate = invLife * (emitter->channel2End - emitter->channel2Start);
        emitter->liveCount++;
    }
    emitter->prevPos = emitter->pos;
    return 0;
}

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
    f32 zero = 0.0f;
    s32 i;
    s32 live = 0;
    EmitterParticle *particle = emitter->particles;

    for (i = 0; i < emitter->count; i++, particle++) {
        if (!(particle->age < zero)) {
            f32 age = particle->age + dt;

            particle->age = age;
            if (age >= particle->lifetime) {
                particle->age = -1.0f;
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
