#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleColorQuads.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/GetInverseViewRotation.h"
#include "game/AddPerpendicularXZ.h"
#include "game/MTRandomFloat.h"
#include "game/ChainedField.h"
#include "game/FindChildActorByType.h"

#include "game/GetSceneTextureId.h"
#include "game/DolphinRuntimeState.h"
#include "game/SetFrogTeleporterLaunch.h"
#include "game/GameState.h"
#include "game/FrogTeleporterState.h"
#include "game/MotionNodeState.h"
#include "game/RenderSlotExtraData.h"
#include "game/HitFrogTeleporter.h"
#include "game/ActorCode.h"
#include "game/ActorStateContext.h"
#include "game/AllocActor.h"
#include "game/AllocParticleTask.h"
#include "game/FastSqrt.h"
#include "game/InitActorSubStateType3.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LaunchFromFrogTeleporter.h"
#include "game/MTRandom.h"
#include "game/RenderSlotAnim.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/StartKeroEvent.h"
#include "game/TickFrogTeleporter.h"
#include "game/TickFrogTeleporterSpiral.h"
#include "game/StartKeroFiberAt.h"
#include "game/FlagParentGroup.h"
#include "game/LevelTransitionParams.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/FlagAncestorGroups.h"
#include "game/InitFrogTeleporter.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/SetFrogTeleporterOrbitRadius.h"
#include "game/SetFrogTeleporterLaunchSpread.h"
#include "game/SetFrogTeleporterTextures.h"
#include "game/SetSplashParticleFade.h"


























/**
 * @note Address: 0x80050B00
 * @note Size: 0x45C
 * @note Match: 98.33% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are plain camera-facing quads
 * in their own color and no texture: `size` either side of the particle's
 * position, turned by its `roll` angle when that is not 0. Fog and lighting
 * are off and the blend is the usual source alpha one while it draws; Z is
 * written when the task's flag 0x2000 is set; the alpha test keeps what is not
 * fully clear. The camera matrix is moved to each particle, in the node's
 * space when `flags` has bit 0x20.
 */
void DrawParticleColorQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    f32 sinA;
    f32 cosA;
    s32 fogWasOn;
    u8 color[4];
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(-1);
        SetTexObjByIndex(0, -1);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(0);
        SetSlotOption(0, 1, 3);
        SetSlotOption(0, 4, 3);
        SetSlotOption(1, 1, 1);
        SetSlotOption(1, 4, 1);
        SetSlotOption(0, 3, 0);
        SetSlotOption(0, 6, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                if (p->roll != 0.0f) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->roll);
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
                    in[1][1] = s;
                    in[1][0] = s;
                    in[1][2] = 0.0f;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = 0.0f;
                    in[3][1] = -s;
                    in[3][0] = -s;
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
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXWGFifo.u32 = packed;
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
 * @note Address: 0x80050F5C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Accumulates a 2D delta from `a`'s own +0x38/+0x40 (an x/z-style
 * position pair) against `b`'s own +0x0/+0x8 fields into `out`'s own
 * +0x0/+0x8 fields: `out->0 += b->8 - a->0x40`, `out->8 -= b->0 -
 * a->0x38`. Was previously unclaimed; 6 real call sites confirmed
 * (0x80089300 and 5 siblings), all themselves still fully unclaimed.
 */
void AddPerpendicularXZ(void *a, void *b, void *out) {
    Actor *aB = a;
    Vec *bB = b;
    Vec *outB = out;
    f32 dz = bB->x - aB->pos.x;

    outB->x += bB->z - aB->pos.z;
    outB->z -= dz;
}

/**
 * @note Address: 0x80050F90
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Fills `arg1`'s own 8 f32 fields (+0x40/+0x44/+0x48/+0x4C = 3 fade
 * thresholds + a fixed "hold" level, +0x50/+0x54/+0x58/+0x5C = 3 zeros +
 * a rate scaled by `farg0`) from 2 fixed presets, selected by whether
 * `arg0`'s own +0x74 substruct's +0x1F byte equals 1. Both presets
 * subtract a shared `0.2f * MTRandomFloat()` jitter term from the first 3
 * thresholds. Real struct/field names and function name unconfirmed; no
 * caller found yet.
 */
void SetSplashParticleFade(void *arg0, void *arg1, f32 farg0) {
    FrogTeleporterExtraData *sub = ((Actor *) arg0)->extraData;
    f32 jitter = 0.2f * MTRandomFloat();

    if (sub->state.courseGroup == 1) {
        ((TaskParticle *) arg1)->color[0] = 1.0f - jitter;
        ((TaskParticle *) arg1)->colorStep[0] = 0.0f;
        ((TaskParticle *) arg1)->color[1] = 0.95f - jitter;
        ((TaskParticle *) arg1)->colorStep[1] = 0.0f;
        ((TaskParticle *) arg1)->color[2] = 0.85f - jitter;
        ((TaskParticle *) arg1)->colorStep[2] = 0.0f;
        ((TaskParticle *) arg1)->color[3] = 0.8f;
        ((TaskParticle *) arg1)->colorStep[3] = -0.19999999f * farg0;
        return;
    }

    ((TaskParticle *) arg1)->color[0] = 0.7f - jitter;
    ((TaskParticle *) arg1)->colorStep[0] = 0.0f;
    ((TaskParticle *) arg1)->color[1] = 0.9f - jitter;
    ((TaskParticle *) arg1)->colorStep[1] = 0.0f;
    ((TaskParticle *) arg1)->color[2] = 1.0f - jitter;
    ((TaskParticle *) arg1)->colorStep[2] = 0.0f;
    ((TaskParticle *) arg1)->color[3] = 0.6f;
    ((TaskParticle *) arg1)->colorStep[3] = -0.20000002f * farg0;
}

/**
 * @note Address: 0x80051084
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Implements `return field(ctx->8->0x68, +0x38) == 0;` (compiled via a
 * cntlzw/srwi bool-from-zero idiom). Part of a small contiguous getter/setter
 * cluster (see game/IsChainedFieldClear.c's siblings 2/3 and the paired
 * SetChainedFieldFlag/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object, returning TRUE (and TRUE if either pointer is NULL) when its
 * +0x38 flag word is all-clear.
 */
s32 IsChainedFieldClear(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return TRUE;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub == NULL) {
        return TRUE;
    }
    return ((ParticleTask *) sub)->liveCount == 0;
}

/**
 * @note Address: 0x800510BC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of a small contiguous getter/setter cluster (see
 * game/SetChainedFieldFlag.c's siblings 2/3 and the paired
 * IsChainedFieldClear/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object and, if found, ORs bit 0x4 into its +0x18 u16 flags field.
 * Always returns 0. No direct bl callers found - likely
 * function-pointer-table referenced.
 */
s32 SetChainedFieldFlag(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return 0;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub != NULL) {
        ((ParticleTask *) sub)->flags |= 4;
    }
    return 0;
}

/**
 * @note Address: 0x800510F0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Implements `return field(ctx->8->0x68, +0x38) == 0;` (compiled via a
 * cntlzw/srwi bool-from-zero idiom). Part of a small contiguous getter/setter
 * cluster (see game/IsChainedFieldClear.c's siblings 2/3 and the paired
 * SetChainedFieldFlag/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object, returning TRUE (and TRUE if either pointer is NULL) when its
 * +0x38 flag word is all-clear.
 */
s32 IsChainedFieldClear2(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return TRUE;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub == NULL) {
        return TRUE;
    }
    return ((ParticleTask *) sub)->liveCount == 0;
}

/**
 * @note Address: 0x80051128
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of a small contiguous getter/setter cluster (see
 * game/SetChainedFieldFlag.c's siblings 2/3 and the paired
 * IsChainedFieldClear/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object and, if found, ORs bit 0x4 into its +0x18 u16 flags field.
 * Always returns 0. No direct bl callers found - likely
 * function-pointer-table referenced.
 */
s32 SetChainedFieldFlag2(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return 0;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub != NULL) {
        ((ParticleTask *) sub)->flags |= 4;
    }
    return 0;
}

/**
 * @note Address: 0x8005115C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Implements `return field(ctx->8->0x68, +0x38) == 0;` (compiled via a
 * cntlzw/srwi bool-from-zero idiom). Part of a small contiguous getter/setter
 * cluster (see game/IsChainedFieldClear.c's siblings 2/3 and the paired
 * SetChainedFieldFlag/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object, returning TRUE (and TRUE if either pointer is NULL) when its
 * +0x38 flag word is all-clear.
 */
s32 IsChainedFieldClear3(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return TRUE;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub == NULL) {
        return TRUE;
    }
    return ((ParticleTask *) sub)->liveCount == 0;
}

/**
 * @note Address: 0x80051194
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of a small contiguous getter/setter cluster (see
 * game/SetChainedFieldFlag.c's siblings 2/3 and the paired
 * IsChainedFieldClear/2/3); walks ctx+8 then that+0x68 to reach a
 * sub-object and, if found, ORs bit 0x4 into its +0x18 u16 flags field.
 * Always returns 0. No direct bl callers found - likely
 * function-pointer-table referenced.
 */
s32 SetChainedFieldFlag3(void *ctx) {
    void *owner;
    void *sub;

    owner = ((Actor *) ctx)->child;
    if (owner == NULL) {
        return 0;
    }
    sub = ((Actor *) owner)->particleTasks[0];
    if (sub != NULL) {
        ((ParticleTask *) sub)->flags |= 4;
    }
    return 0;
}

/**
 * @note Address: 0x800511C8
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Gives the Frog Teleporter `actor` four scene textures, from the g_actorTable
 * entries (1-based) in `textureSlots`, and records `owner`. If `owner` has
 * a kind 0x15 child (FindChildActorByType), points that child's extra data
 * +0x10 at the texture ids.
 */
void SetFrogTeleporterTextures(Actor *actor, Actor *owner, s32 *textureSlots) {
    FrogTeleporterState *state = &((FrogTeleporterExtraData *) actor->extraData)->state;
    s32 i = 0;
    s32 *slot = textureSlots;
    Actor *found;

    for (; i < 4; i++, slot++) {
        Actor *target = g_actorTable[*slot - 1];
        state->textures[i] = GetSceneTextureId(target->param2);
    }

    state->owner = owner;
    found = FindChildActorByType(owner, 0x15);
    if (found != NULL) {
        ((MotionNodeState *) found->extraData)->u.spinner.frames = state->textures;
    }
}

/**
 * @note Address: 0x80051260
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a f32 into the actor's own extra-data buffer at +0x68. Same
 * single-field-setter shape as the many confirmed
 * game/SetActorExtraData*Field*.c siblings.
 */
void SetFrogTeleporterOrbitRadius(Actor *actor, f32 value) {
    FrogTeleporterExtraData *extraData = actor->extraData;
    extraData->state.orbitRadius = value;
}

/**
 * @note Address: 0x8005126C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Named the pooled float constant (0.017453292f, pi/180) instead
 * of a bare 0.017453292f literal, closing the old anonymous-vs-named
 * relocation gap. Writes ctx's own extra-data buffer at +0x6C/+0x70/+0x74:
 * pitch (degrees->radians), a value stored verbatim, and yaw
 * (degrees->radians). Called from
 * game/ForwardIntThreeFloats1.c's OpSetFrogTeleporterLaunchSpread, one of 4
 * byte-identical-shape target functions (see game/SetTinyTeeLaunchSpread.c,
 * game/SetActorSubStateAnglesAt0x44.c, game/SetActorSubStateAnglesAt0x80.c
 * for the others). Real struct/field names unconfirmed.
 */
void SetFrogTeleporterLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    FrogTeleporterExtraData *sub = ctx->extraData;

    sub->state.aimSpread = 0.017453292f * pitchDeg;
    sub->state.speedSpread = value;
    sub->state.angleSpread = 0.017453292f * yawDeg;
}

/**
 * @note Address: 0x8005128C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets the Frog Teleporter's launch speed and launch angle; the angle is given in
 * degrees and stored negated, in radians.
 */
void SetFrogTeleporterLaunch(Actor *actor, f32 speed, f32 angle) {
    f32 radians = 0.017453292f * -angle;
    FrogTeleporterState *state = &((FrogTeleporterExtraData *) actor->extraData)->state;

    state->launchSpeed = speed;
    state->launchAngle = radians;
}

/**
 * @note Address: 0x800512A8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * The Frog Teleporter's hit handler (DispatchActorHit; it reads only the target, so
 * OpHitFrogTeleporter calls it with no mover): arms the teleporter (TickFrogTeleporter takes the
 * frog once the frog is in pose 7) and puts the level's player into pose 7,
 * the frog landing on it. Returns the teleporter's armed flag, 1.
 */
s32 HitFrogTeleporter(Actor *target, Actor *mover, Vec *moverPos) {
    RenderSlotExtraData *playerExtra = g_levelData->player->extraData;
    FrogTeleporterState *state = &((FrogTeleporterExtraData *) target->extraData)->state;

    state->armed = 1;
    playerExtra->pose = 7;
    return state->armed;
}

/**
 * @note Address: 0x800512D0
 * @note Size: 0x554
 * @note Match: 94.21% (fuzzy)
 *
 * Per-frame update of a Frog Teleporter (ACTOR_CODE_FROG_TELEPORTER). Its
 * state (FrogTeleporterState.mode) runs: wait for the frog to land on it
 * while armed (the frog's pose 7), start an effect emitter and take hold of
 * the frog (pose 8); settle the frog onto it and turn it tangent to its orbit;
 * tilt forward with the frog on it until the frog is at its height; spiral
 * the frog in (TickFrogTeleporterSpiral); launch it
 * (LaunchFromFrogTeleporter); and a short cooldown that ends with its last
 * event. The arming flag is cleared every frame, and the frog is kept held
 * while the teleporter has it. Returns 0.
 */
s32 TickFrogTeleporter(Scene *scene, Actor *actor) {
    FrogTeleporterExtraData *extra = actor->extraData;
    FrogTeleporterState *state = &extra->state;
    Actor *player;
    Actor *marker;
    Actor *carrier;
    RenderSlotExtraData *playerExtra;
    f32 limit;
    f32 turn;
    f32 sine;
    f32 cosine;

    if (state->paused == 0) {
        switch (state->mode) {
        case FROG_TELEPORTER_WAIT:
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & 0x820) && state->armed != 0) {
                playerExtra = player->extraData;
                if (playerExtra->pose == 7) {
                    marker = SpawnPositionedEmitter(actor, player->pos.x - actor->pos.x, 5.0f, player->pos.z - actor->pos.z);
                    marker->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    marker->flags |= ACTOR_FLAG_DYNAMIC;
                    carrier = AllocActor(5, (u32) marker, -1);
                    carrier->particleTasks[0] = AllocParticleTask(carrier, 2, 0x200, &marker->pos, marker);
                    carrier->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    carrier->flags |= ACTOR_FLAG_DYNAMIC;
                    InitActorSubStateType3(marker, 1.0f, SetChainedFieldFlag3, IsChainedFieldClear3);
                    if (state->courseGroup == 1) {
                        PlaySfxAtPositionB(0x14E, &actor->pos, 20.0f);
                    }
                    playerExtra->pose = 8;
                    state->mode = FROG_TELEPORTER_SETTLE;
                    state->launched = 1;
                }
            }
            break;
        case FROG_TELEPORTER_SETTLE:
            player = g_levelData->player;
            limit = actor->pos.y - 0.5f;
            if (player->pos.y <= limit) {
                f32 dx = actor->pos.x - player->pos.x;
                f32 dz = actor->pos.z - player->pos.z;
                f32 inv;

                player->pos.y = limit;
                inv = FastInvSqrt(dx * dx + dz * dz);
                dx = dx * inv;
                dz = dz * inv;
                state->dirX = dx;
                state->dirZ = dz;
                state->radius = state->orbitRadius;
                state->progress = 0.0f;
                state->spinAngle = 0.0f;
                player->pos.x = dx * state->orbitRadius + actor->pos.x;
                player->pos.z = dz * state->orbitRadius + actor->pos.z;
                /* The frog is turned a quarter turn from the direction to the teleporter: its
                 * first basis row becomes the tangent of the orbit. */
                player->rot[0].x = dz;
                player->rot[0].y = 0.0f;
                player->rot[0].z = -dx;
                player->rot[1].x = -dx;
                player->rot[1].y = 0.0f;
                player->rot[1].z = -dz;
                player->rot[2].x = 0.0f;
                player->rot[2].y = 1.0f;
                player->rot[2].z = 0.0f;
                state->mode = FROG_TELEPORTER_TILT;
            } else {
                player->pos.y = player->pos.y - scene->frameDt;
            }
            break;
        case FROG_TELEPORTER_TILT:
            player = g_levelData->player;
            turn = 1.5f * scene->frameDt;
            if (player->pos.y >= actor->pos.y - 0.05f) {
                player->pos.y = actor->pos.y;
                state->startY = player->pos.y;
                marker = SpawnPositionedEmitter(actor, player->pos.x - actor->pos.x, 5.0f, player->pos.z - actor->pos.z);
                marker->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                marker->flags |= ACTOR_FLAG_DYNAMIC;
                carrier = AllocActor(5, (u32) marker, -1);
                carrier->particleTasks[0] = AllocParticleTask(carrier, 4, 0x200, &marker->pos, marker);
                carrier->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                carrier->flags |= ACTOR_FLAG_DYNAMIC;
                state->follower = marker;
                state->mode = FROG_TELEPORTER_SPIRAL;
                SwitchAnimChannel(player, 0x10);
                switch ((s32) state->courseGroup) {
                case 1:
                    PlaySfxAtPositionB(0xFA, &actor->pos, 20.0f);
                    break;
                case 2:
                    PlaySfxAtPositionB(0xE8, &actor->pos, 20.0f);
                    break;
                case 3:
                    PlaySfxAtPositionB(0xDC, &actor->pos, 20.0f);
                    break;
                default:
                    PlaySfxAtPositionB(0x11A, &actor->pos, 20.0f);
                    break;
                }
                StartKeroFiberAt(g_scene->vm, state->eventIndex, actor, (void *) 1);
            } else {
                f32 z = state->dirZ;
                f32 x = state->dirX;

                SinCosPoly(&sine, &cosine, turn);
                state->dirX = x * cosine + z * sine;
                state->dirZ = z * cosine - x * sine;
                player->pos.x = state->dirX * state->orbitRadius + actor->pos.x;
                player->pos.z = state->dirZ * state->orbitRadius + actor->pos.z;
                player->pos.y = 0.2f * (actor->pos.y - player->pos.y) + player->pos.y;
            }
            break;
        case FROG_TELEPORTER_SPIRAL:
            TickFrogTeleporterSpiral(scene, actor, state);
            break;
        case FROG_TELEPORTER_LAUNCH:
            LaunchFromFrogTeleporter(scene, actor, state);
            break;
        case FROG_TELEPORTER_COOLDOWN:
            state->timer = state->timer - scene->frameDt;
            if (g_levelData->player == NULL || state->timer < 0.0f) {
                state->mode = FROG_TELEPORTER_WAIT;
                StartKeroFiberAt(g_scene->vm, state->eventIndex, actor, (void *) 3);
            }
            break;
        }
    }
    state->armed = 0;
    if (state->launched != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x80051824
 * @note Size: 0x368
 * @note Match: 98.86% (fuzzy)
 *
 * The launch step of the teleporter: puts the frog on the teleporter (a little above it) and
 * flings it toward the target. The throw direction is the flat direction to
 * the target turned by a random share of aimSpread, its speed and angle the
 * teleporter's own plus random shares of speedSpread and angleSpread. Then it plays
 * the course group's sound, starts a launch emitter at the teleporter, hands the
 * orbit emitter (if any) its clearing hooks and sets the cooldown going.
 */
void LaunchFromFrogTeleporter(Scene *scene, Actor *actor, FrogTeleporterState *state) {
    Actor *player = g_levelData->player;
    Actor *self = state->self;
    MotionSweep *part = ((RenderSlotExtraData *) player->extraData)->sweep;
    Actor *marker;
    Actor *carrier;
    f32 dx;
    f32 dz;
    f32 inv;
    f32 cosine;
    f32 sine;
    f32 speedExtra;
    f32 angleRandom;

    player->pos = self->pos;
    player->pos.y = player->pos.y + 0.5f;
    dz = state->targetZ - player->pos.z;
    dx = state->targetX - player->pos.x;
    inv = FastInvSqrt(dz * dz + dx * dx);
    dx = dx * inv;
    dz = dz * inv;
    SinCosPoly(&sine, &cosine, RANDOM_SPREAD(state->aimSpread));
    part->anchor.x = dx * cosine - dz * sine;
    part->anchor.y = 0.0f;
    part->anchor.z = dz * cosine + dx * sine;
    speedExtra = RANDOM_SPREAD(state->speedSpread);
    angleRandom = (f32) ((s32) (MTRandom() & 0x7FFF) - 0x4000);
    ResetWalkerForLaunch(player, 0, state->launchSpeed + speedExtra, state->launchAngle + state->angleSpread / 16384.0f * angleRandom);
    state->launched = 0;
    switch ((s32) state->courseGroup) {
    case 1:
        PlaySfxAtPositionB(0xFB, &self->pos, 20.0f);
        break;
    case 2:
        PlaySfxAtPositionB(0xE9, &self->pos, 20.0f);
        break;
    case 3:
        PlaySfxAtPositionB(0xDD, &self->pos, 20.0f);
        break;
    default:
        PlaySfxAtPositionB(0x11B, &self->pos, 20.0f);
        break;
    }
    marker = SpawnPositionedEmitter(self, player->pos.x - self->pos.x, 5.0f, player->pos.z - self->pos.z);
    marker->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    marker->flags |= ACTOR_FLAG_DYNAMIC;
    carrier = AllocActor(5, (u32) marker, -1);
    carrier->particleTasks[0] = AllocParticleTask(carrier, 3, 0x200, &marker->pos, marker);
    carrier->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    carrier->flags |= ACTOR_FLAG_DYNAMIC;
    InitActorSubStateType3(marker, 1.0f, SetChainedFieldFlag2, IsChainedFieldClear2);
    if (state->follower != NULL) {
        InitActorSubStateType3(state->follower, 1.0f, SetChainedFieldFlag, IsChainedFieldClear);
        state->follower = NULL;
    }
    state->timer = 2.0f;
    state->mode = FROG_TELEPORTER_COOLDOWN;
}

/**
 * @note Address: 0x80051B8C
 * @note Size: 0x240
 * @note Match: 99.76% (fuzzy)
 *
 * One tick of the Frog Teleporter's inward spiral around `anchor`. Advances the
 * spiral's progress (+0x38) by an eased step; when it reaches its limit the
 * teleporter switches to the launch mode (4) and starts its event. Otherwise the offset direction
 * (+0x28, +0x2C) turns by that step and places the level's player (level
 * data +0x294) at `anchor` plus the direction scaled by the remaining
 * distance, lowers the player and turns its three basis rows by a second
 * angle that accumulates in +0x48, then hands the follower actor, if any,
 * the player's offset from `anchor`.
 *
 * NonMatching: register numbering only (the early loads and the eased step
 * use f2-f4 in a different order).
 */
void TickFrogTeleporterSpiral(Scene *scene, Actor *anchor, FrogTeleporterState *state) {
    Actor *player = g_levelData->player;
    f32 cosine;
    f32 sine;
    f32 step;
    f32 dirX;
    f32 dirZ;
    f32 remaining;
    f32 x;
    f32 z;
    s32 i;

    step = 1.5f * (scene->frameDt * (0.5f * state->progress + 1.0f));
    state->progress = state->progress + step;
    if (state->progress >= 12.56637f) {
        state->mode = 4;
        StartKeroFiberAt(g_scene->vm, state->eventIndex, anchor, (void *) 2);
        return;
    }

    dirX = state->dirX;
    dirZ = state->dirZ;
    SinCosPoly(&sine, &cosine, step);
    remaining = state->radius - state->radius * (state->progress / 12.56637f);
    state->dirX = dirX * cosine + dirZ * sine;
    state->dirZ = dirZ * cosine - dirX * sine;
    player->pos.x = state->dirX * remaining + anchor->pos.x;
    player->pos.z = state->dirZ * remaining + anchor->pos.z;
    player->pos.y = player->pos.y - 0.07f * (1.5f * scene->frameDt);
    state->spinAngle = 0.2f * scene->frameDt + state->spinAngle;
    SinCosPoly(&sine, &cosine, state->spinAngle);
    for (i = 0; i < 3; i++) {
        x = player->rot[i].x;
        z = player->rot[i].z;
        player->rot[i].x = x * cosine - z * sine;
        player->rot[i].z = z * cosine + x * sine;
    }
    if (state->follower != NULL) {
        MotionNodeState *followerData = state->follower->extraData;

        followerData->u.follow.offset.x = player->pos.x - anchor->pos.x;
        followerData->u.follow.offset.z = player->pos.z - anchor->pos.z;
    }
}

/**
 * @note Address: 0x80051DCC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1E_1.c's DecrementActorCounterByte0x1E_1,
 * at a different address: decrements the actor's own extra-data +0x1E
 * byte counter by 1. Reached only through g_keroNatives via
 * game/KeroNatives_8002B608.c.
 */
void DecrementActorCounterByte0x1E_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] -= 1;
}

/**
 * @note Address: 0x80051DE0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1E_2 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_keroNatives
 * via game/KeroNatives_8002B608.c.
 */
void IncrementActorCounterByte0x1E_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] += 1;
}

/**
 * @note Address: 0x80051DF4
 * @note Size: 0x148
 * @note Match: 93.50% (fuzzy)
 *
 * Sets up a type 0x12 actor: allocates its extra data, clears its counters,
 * stores the two ints and two floats it is given and starts its fade
 * values. Its group (extraData+0x1F) follows the current course: 1 for
 * courses 12-15, 2 for 20-23, 3 for 24-27 and 0 otherwise. Returns the actor.
 *
 * NonMatching: only the branch layout of the course test differs (retail puts
 * the group 1-3 stores before the shared 0 store).
 */
Actor *InitFrogTeleporter(Actor *actor, Actor *a, s32 b, f32 c, f32 d) {
    FrogTeleporterExtraData *extra;
    s32 course;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_FROG_TELEPORTER);
    extra = actor->extraData;
    extra->state.mode = 0;
    FlagAncestorGroups(actor, 4);
    FlagParentGroup(actor);
    extra->state.owner = NULL;
    extra->state.follower = NULL;
    extra->state.self = a;
    extra->state.eventIndex = b;
    extra->state.targetX = c;
    extra->state.targetZ = d;
    extra->state.launchSpeed = 2.5f;
    extra->state.launchAngle = -1.2f;
    extra->state.orbitRadius = 0.5f;
    extra->state.aimSpread = 0.0f;
    extra->state.speedSpread = 0.0f;
    extra->state.angleSpread = 0.0f;
    course = g_levelTransitionParams.courseIndex;
    if (course >= 12 && course < 16) {
        extra->state.courseGroup = 1;
    } else if (course >= 20 && course < 24) {
        extra->state.courseGroup = 2;
    } else if (course >= 24 && course < 28) {
        extra->state.courseGroup = 3;
    } else {
        extra->state.courseGroup = 0;
    }
    return actor;
}
