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
#include "game/fn_800ABD74.h"
#include "game/UpdateQuadParticleEmitter.h"
#include "game/SkinBoundsSeed.h"
#include "game/MathConstants.h"
#include "perlin/noise.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/CosPoly.h"
#include "game/StepParticleTask.h"
#include "game/UpdateParticleBoxEmitter.h"
#include "game/fabsf.h"
#include "game/ParticleTexCoords.h"
#include "game/SetMessageBlendState.h"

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
 * @note Match: 96.46% (fuzzy)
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



/**
 * @note Address: 0x8003851C
 * @note Size: 0x3F4
 * @note Match: 96.84% (fuzzy)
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
        fn_800ABD74(item, node, cameraMtx.m);
        fogWasOn = SetMessageBlendState(item);
        if (((QuadParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        if (((QuadParticleTask *) item)->table != 3) {
            GXSetArray(GX_VA_TEX0, g_quadParticleFullUvs, 4);
        } else {
            GXSetArray(GX_VA_TEX0, g_quadParticleCellUvs, 4);
        }
        p = ((QuadParticleTask *) item)->particles;
        for (i = 0; i < ((QuadParticleTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029D1A0) {
                u8 *c = (u8 *) &packed;

                packed = (u8) (u32) (lbl_8029D1E0 * p->alpha) | 0xFFFFFF00;
                if (p->angle != lbl_8029D1A0) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->angle);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = lbl_8029D1A0;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = lbl_8029D1A0;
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
 * @note Match: 100.00% (fuzzy)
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
        ScaleVec(&emitVel, &emitVel, lbl_8029D1AC / dt);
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
        p->alpha = IntegrateClampedValue(task->alpha, task->alphaSpread, lbl_8029D1A0, lbl_8029D1AC);
        p->alphaRate = invLife * (task->alphaEnd - p->alpha);
        p->size = IntegrateClampedValue(task->size, task->sizeSpread, lbl_8029D1B0, lbl_8029D1A8);
        p->sizeRate = invLife * (task->sizeEnd - p->size);
        p->gravityScale = lbl_8029D1B4 * IntegrateClampedValue(task->gravity, task->gravitySpread, lbl_8029D1B8, lbl_8029D1BC);
        p->gravityRate = invLife * (lbl_8029D1B4 * task->gravityEnd - p->gravityScale);
        p->angle = IntegrateClampedValue(task->spare, task->spareSpread, lbl_8029D1C0, lbl_8029D1C4);
        p->angleRate = task->spareSpread * lbl_8029D1C8 + task->spareSpread * MTRandomFloat();

        ScaleAddVec(&p->pos, &emitVel, dt * MTRandomFloat(), &task->prevPos);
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

        p->speed = IntegrateClampedValue(task->speed, task->speedSpread, lbl_8029D1A0, lbl_8029D1D4);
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
        register f32 *seed = lbl_8029C004;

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

        if (p->age < lbl_8029D1A0) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = lbl_8029D1E4;
            continue;
        }

        p->prevPos = p->pos;
        pull = p->speed * dt;
        ScaleAddVec(&p->pos, &p->velocity, pull, &p->pos);
        gravityPull = p->gravityScale * dt;
        ScaleAddVec(&p->velocity, &g_quadParticleGravity, gravityPull, &p->velocity);
        NormalizeVec3(&p->velocity);
        base = task->speed;
        p->speed = (task->speedEnd - (base + p->speedRate)) * CosPoly(lbl_8029D1E8 * (lbl_8029D1AC - p->age / p->lifetime)) + base;

        if (task->flags & PARTICLE_TASK_NOISE_DRIFT) {
            Vec drift;

            drift.x = noise1(p->pos.x);
            drift.y = lbl_8029D1A0;
            drift.z = noise1(p->pos.z);
            if (NormalizeVec3(&drift) > lbl_8029D1EC) {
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
 * @note Match: 99.57% (fuzzy)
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
        fn_800ABD74(item, node, cameraMtx.m);
        fogWasOn = SetMessageBlendState(item);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        if (((ParticleTask *) item)->vertexArray == 0) {
            GXSetArray(GX_VA_TEX0, g_quadParticleFullUvs, 4);
        } else {
            GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((ParticleTask *) item)->vertexArray * 8, 4);
        }
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029D1A0) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                if (p->spare != lbl_8029D1A0) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = lbl_8029D1A0;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = lbl_8029D1A0;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = lbl_8029D1A0;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = lbl_8029D1A0;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = lbl_8029D1A0;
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
