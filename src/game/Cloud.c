#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/ShapeEffectExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/Cloud.h"
#include "game/Mtx44.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/SoundPlayback.h"
#include "game/ShapeEffect.h"
#include "game/ActorTreeOps.h"
#include "game/PsVec.h"
#include "game/FlickerTextureAnimation.h"
#include "game/AnimationNodeState.h"
#include "game/Chomp.h"
#include "game/CopyTexBindingCacheEntry.h"
#include "game/CloudExtraData.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/LevelPlayerProximity.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/Scene.h"
#include "game/ActorMovement.h"
#include "game/KeroVM.h"
#include "game/ActorCode.h"
#include "game/ActorAlloc.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/gx/GXVert.h"
#include "game/MotionSweep.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x800438AC
 * @note Size: 0x1C8
 * @note Match: 100%
 *
 * Sets up `actor` with extra data code 9: flags 0x100000 set and 0x60000044
 * cleared, the low six bits of byte 0x1B cleared, and a child actor (with
 * flag 4 cleared) that plays a short sequence. The child queues the three
 * shape indices `first`, `second`, `third` in the order `order` picks (0:
 * first, second, third; 1: first, third, second; 2: the same order with
 * later times), and gets short field 0x28 set to -1. Returns `actor`.
 */
Actor *InitCloud(Actor *actor, s32 eventCode, s32 order, u16 first, u16 second, u16 third) {
    CloudExtraData *extra;
    Actor *child;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_CLOUD);
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= ACTOR_FLAG_DYNAMIC;
    actor->flags &= ~ACTOR_FLAG_SOLID;
    actor->drawKindByte = 0;
    child = AllocShapeFramesAnimation(actor);
    child->flags &= ~ACTOR_FLAG_SOLID;
    extra = actor->extraData;
    extra->phase = CLOUD_PHASE_WAITING;
    extra->actor = actor;
    extra->child = child;
    extra->eventCode = eventCode;
    extra->order = order;
    switch (order) {
    case 0:
        ResetAnimationPlayback(child);
        AppendAnimationFrame(child, first, 0.5f, 3);
        AppendAnimationFrame(child, second, 0.5f, 3);
        AppendAnimationFrame(child, third, 0.5f, 3);
        SetAnimationFramesRepeats(child, -1);
        break;
    case 1:
        ResetAnimationPlayback(child);
        AppendAnimationFrame(child, first, 0.5f, 3);
        AppendAnimationFrame(child, third, 0.5f, 3);
        AppendAnimationFrame(child, second, 0.5f, 3);
        SetAnimationFramesRepeats(child, -1);
        break;
    case 2:
        ResetAnimationPlayback(child);
        AppendAnimationFrame(child, first, 0.5f, 3);
        AppendAnimationFrame(child, second, 0.23333333f, 3);
        AppendAnimationFrame(child, third, 0.43333334f, 3);
        SetAnimationFramesRepeats(child, -1);
        break;
    }
    return actor;
}

/**
 * @note Address: 0x80043898
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Increments the actor's extra-data +0x1E pause counter. Pairs with ResumeCloud;
 * reached through g_keroNatives.
 */
void PauseCloud(Actor *actor) {
    CloudExtraData *extraData = actor->extraData;
    extraData->busy += 1;
}

/**
 * @note Address: 0x80043884
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the actor's extra-data +0x1E pause counter. Pairs with PauseCloud;
 * reached through g_keroNatives.
 */
void ResumeCloud(Actor *actor) {
    CloudExtraData *extraData = actor->extraData;
    extraData->busy -= 1;
}

/* a*a + (b*b + c*c), in that order. */
static inline f32 SumOfSquares(f32 a, f32 b, f32 c) {
    return a * a + (b * b + c * c);
}

/* The squared length of the walker path segment starting at `segment`. */
static inline f32 SegmentLengthSq(Vec *segment) {
    f32 dy = segment[1].y - segment[0].y;
    f32 dx = segment[1].x - segment[0].x;
    f32 dz = segment[1].z - segment[0].z;

    return SumOfSquares(dz, dx, dy);
}

/**
 * @note Address: 0x800432E4
 * @note Size: 0x5A0
 * @note Match: 100%
 *
 * Tick callback of a Cloud (actor code 9, Bottle Cap #36), which takes the level player and
 * sends it along a track. While `busy` is set nothing runs. By CloudPhase:
 * WAITING waits for a standing (pose 6) player within 3.0f on the ground
 * (kinds other than 0) or, failing that, within 0.8f in 3D: either puts the
 * player in pose 7 and holds it; the near grab goes to GRAB_EVENTS (the
 * special kind 2 also switches the player to animation 0x16 and flags it
 * 0x40000000; script event 1), the far one to LAUNCH (animation 0x10, a
 * sound by the kind, event 3). LAUNCH launches the player along the track
 * segment its walker is on, at 20.0f times the segment length
 * (StartWalkerLaunch), and lets go of it (LAUNCHED). LAUNCHED returns to
 * WAITING when no round is ending and the player is gone, or repeats the
 * near grab. GRAB_EVENTS runs events 2 and 4 and goes to RELEASE; RELEASE
 * puts the player back in pose 6 and lets go (WAIT_PLAYER_GONE), which waits
 * for the player to be gone. While `held` is set the player is kept in
 * pose 7. Returns 0.
 */
s32 TickCloud(Scene *scene, Actor *actor) {
    CloudExtraData *extra = actor->extraData;

    if (extra->busy == 0) {
        switch (extra->phase) {
        case CLOUD_PHASE_WAITING: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
                ModelExtraData *anim = player->extraData;

                if (anim->pose == MOVEMENT_POSE_RESTING && extra->order != 0) {
                    if (IsLevelPlayerFlatNear(actor, 3.0f) && player != NULL) {
                        ModelExtraData *grabbed = g_levelData->player->extraData;

                        grabbed->pose = MOVEMENT_POSE_GRABBED;
                        extra->phase = CLOUD_PHASE_GRAB_EVENTS;
                        extra->held = 1;
                        if (extra->order == 2) {
                            SwitchAnimChannel(player, 0x16);
                            grabbed->flags |= MODEL_ANIM_HOLD;
                        }
                        StartKeroFiberAt(g_scene->vm, extra->eventCode, (s32) actor, CLOUD_EVENT_GRAB);
                    }
                } else if (IsLevelPlayerWithin(actor, 0.8f)) {
                    extra->phase = CLOUD_PHASE_LAUNCH;
                    anim->pose = MOVEMENT_POSE_GRABBED;
                    SwitchAnimChannel(player, 0x10);
                    extra->held = 1;
                    if (extra->order == 2) {
                        PlaySfxAtPositionB(SFX_CLOUD_CATCH_2, &actor->pos, 20.0f);
                    } else {
                        PlaySfxAtPositionB(SFX_CLOUD_CATCH, &actor->pos, 20.0f);
                    }
                    StartKeroFiberAt(g_scene->vm, extra->eventCode, (s32) actor, CLOUD_EVENT_TOUCH);
                }
            }
            break;
        }
        case CLOUD_PHASE_LAUNCH: {
            Actor *player = g_levelData->player;
            MotionSweep *walker = ((ModelExtraData *) player->extraData)->sweep;
            Vec *segment;
            Vec dir;
            f32 length;

            dir.x = -player->rot[2].x;
            dir.y = 0.0f;
            dir.z = -player->rot[2].z;
            segment = &((Vec *) walker->path->data)[walker->pathCursor];
            length = FastSqrt(SegmentLengthSq(segment));
            StartWalkerLaunch(player, &dir, 20.0f * length, -0.1f);
            extra->phase = CLOUD_PHASE_LAUNCHED;
            extra->held = 0;
            break;
        }
        case CLOUD_PHASE_LAUNCHED: {
            Actor *player = g_levelData->player;

            if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
                extra->phase = CLOUD_PHASE_WAITING;
            } else if (player == NULL) {
                extra->phase = CLOUD_PHASE_WAITING;
            } else if (((ModelExtraData *) player->extraData)->pose == MOVEMENT_POSE_RESTING && extra->order != 0) {
                if (IsLevelPlayerFlatNear(actor, 3.0f) && player != NULL) {
                    ModelExtraData *grabbed = g_levelData->player->extraData;

                    grabbed->pose = MOVEMENT_POSE_GRABBED;
                    extra->phase = CLOUD_PHASE_GRAB_EVENTS;
                    extra->held = 1;
                    if (extra->order == 2) {
                        SwitchAnimChannel(player, 0x16);
                        grabbed->flags |= MODEL_ANIM_HOLD;
                    }
                    StartKeroFiberAt(g_scene->vm, extra->eventCode, (s32) actor, CLOUD_EVENT_GRAB);
                }
            }
            break;
        }
        case CLOUD_PHASE_GRAB_EVENTS:
            extra->phase = CLOUD_PHASE_RELEASE;
            StartKeroFiberAt(g_scene->vm, extra->eventCode, (s32) actor, CLOUD_EVENT_RELEASE);
            StartKeroFiberAt(g_scene->vm, extra->eventCode, (s32) actor, CLOUD_EVENT_RELEASE_UNUSED);
            break;
        case CLOUD_PHASE_RELEASE:
            ((ModelExtraData *) g_levelData->player->extraData)->pose = MOVEMENT_POSE_RESTING;
            extra->held = 0;
            extra->phase = CLOUD_PHASE_WAIT_PLAYER_GONE;
            break;
        case CLOUD_PHASE_WAIT_PLAYER_GONE:
            if (g_levelData->player == NULL) {
                extra->phase = CLOUD_PHASE_WAITING;
            }
            break;
        }
    }
    if (extra->held != 0) {
        ((ModelExtraData *) g_levelData->player->extraData)->pose = MOVEMENT_POSE_GRABBED;
    }
    return 0;
}

/**
 * @note Address: 0x800432D0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Touch handler of a Cloud (DispatchActorHit, code 9): marks it touched
 * (extra data +0x1D = 1) and returns 1.
 */
s32 HitCloud(Actor *target, Actor *mover, Vec *moverPos) {
    CloudExtraData *extraData = target->extraData;
    extraData->touched = 1;
    return extraData->touched;
}

/**
 * @note Address: 0x800431C0
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * One step of a flickering texture animation on the record `rec`, whose
 * animation state sits at rec+0x2C: a countdown (+0x14) to the next texture
 * frame, taken from rec+0x40 and reduced by `dt`; when it runs out it is
 * restarted at 0.1 less what it overshot, the next of the 8 texture indices
 * (+0x2C, cursor at +0x3C) is copied in and rec+0x28 is set. A brightness
 * (+0x18) drains by 3 per second while above 0 and restarts at 1.0 with a
 * one in 32 chance per step once it is 0; it scaled to 255 becomes the
 * record's alpha (+0x18). `owner` is not read.
 */
void StepFlickerTexture(void *owner, FlickerTextureAnimation *rec, f32 dt) {
    FlickerAnim *anim = &rec->anim;
    f32 duration = anim->countdown;
    u8 next;

    if (duration > dt) {
        anim->countdown = duration - dt;
    } else {
        anim->countdown = 0.1f - (dt - duration);
        CopyTexBindingCacheEntry(rec, anim->textureIds[anim->cursor]);
        rec->changed = 1;
        next = (anim->cursor = anim->cursor + 1);
        if (next >= 8) {
            anim->cursor = 0;
        }
    }
    if (anim->brightness == 0.0f) {
        if ((MTRandom() & 0x3FFF) < 0x200) {
            anim->brightness = 1.0f;
        }
    } else {
        anim->brightness -= 3.0f * dt;
        if (anim->brightness < 0.0f) {
            anim->brightness = 0.0f;
        }
    }
    rec->texture.tevColor0.packed = (s32) (255.0f * anim->brightness);
}

/**
 * @note Address: 0x80043000
 * @note Size: 0x1C0
 * @note Match: 100%
 *
 * Makes a coded actor that copies `source`'s vectors, scaled by
 * 1.9499999f, flagged (0x10100000, plus bit 0x08000000 of `model`'s flags) and
 * with `model`'s shapeIndex. Gives it an effect (AttachCallbackAnimation with StepFlickerTexture as the
 * callback) and fills that effect's eight texture ids from the render slots
 * `slotIds` lists. Returns the actor.
 */
Actor *SpawnScaledActorCopy(Actor *source, Actor *model, s32 *slotIds) {
    Actor *copy = AllocActor(ACTOR_TYPE_SHAPE, source, -1);
    Actor *effect;
    s16 *ids;
    s32 i;

    copy->extentMin = source->extentMin;
    copy->extentMax = source->extentMax;
    copy->pos = source->pos;
    copy->rot[0] = source->rot[0];
    copy->rot[1] = source->rot[1];
    copy->rot[2] = source->rot[2];
    copy->scale = source->scale;
    ScaleVec(&copy->scale, &copy->scale, 1.9499999f);
    copy->drawKindByte = 7;
    copy->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    copy->flags |= (model->flags & ACTOR_FLAG_ROTATED) | ACTOR_FLAG_SCALED | ACTOR_FLAG_DYNAMIC;
    copy->shapeIndex = model->shapeIndex;
    effect = AttachCallbackAnimation(copy, StepFlickerTexture);
    ids = (s16 *) ((FlickerTextureAnimation *) &((AnimationNodeState *) effect->extraData)->u)->anim.textureIds;
    ((FlickerAnim *) ids)->brightness = 0.0f;
    for (i = 0; i < 8; i++) {
        ids[i] = GetSceneTextureId((g_actorTable[slotIds[i] - 1])->shapeIndex);
    }
    return copy;
}

/**
 * @note Address: 0x80042F1C
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Makes the actor SpawnShapeEffect(2, ...) builds for `owner` and reads three
 * render-slot handles from `handles` (their shape indices, +0x14) into its
 * extra data as texture ids (+0x30, +0x32, +0x34), plus a random 0 to 2 at
 * +0x38; the actor takes the first handle's shape index as its own +0x14.
 * Plays SFX_CLOUD_LIGHTNING at the owner's position and returns the actor.
 */
Actor *SpawnCloudLightning(Actor *owner, s32 *handles) {
    Actor **table;
    Actor *actor = SpawnShapeEffect(2, owner, owner, 1.0f);
    ShapeEffectExtraData *extra;

    table = g_actorTable - 1;
    extra = actor->extraData;
    extra->body.texture[0] = GetSceneTextureId(table[handles[0]]->shapeIndex);
    extra->body.texture[1] = GetSceneTextureId(table[handles[1]]->shapeIndex);
    extra->body.texture[2] = GetSceneTextureId(table[handles[2]]->shapeIndex);
    extra->body.pick = (MTRandom() % 3);
    actor->shapeIndex = table[handles[0]]->shapeIndex;
    PlaySfxAtPositionB(SFX_CLOUD_LIGHTNING, &owner->pos, 70.0f);
    return actor;
}

/**
 * @note Address: 0x80042B18
 * @note Size: 0x404
 * @note Match: 100%
 *
 * Draw callback of the lightning bolt (a shape effect of kind 2): a
 * hanging strip of 17 steps, unlit and drawn without depth writes. Each step
 * is two vertices half a unit either side of `curve[i]`, facing the camera
 * (the channel matrix is the camera's, transposed, placed at the parent
 * node), one `gap / 16` lower than the last and with its texture coordinate
 * running down the strip by `gap / 64`. Its colour is white with the alpha
 * `body->fade` scaled to 0-255. Skipped when the actor's callback, given
 * `item`, returns FALSE; fog is switched off while it draws.
 */
void DrawLightningBolt(Actor *node, void *item) {
    Actor *parent = *(Actor **) node;
    ShapeEffectBody *body = &((ShapeEffectExtraData *) node->extraData)->body;
    AlignedMtx44 mtx;
    s32 fog;

    if (node->callback != NULL && node->callback(node, item) == 0) {
        return;
    }

    Mtx44Identity(mtx.m);
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    GetChannelMtx(1, mtx.m);
    mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    if (parent != NULL) {
        mtx.m[3][0] = parent->pos.x;
        mtx.m[3][1] = parent->pos.y;
        mtx.m[3][2] = parent->pos.z;
    }
    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fog);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    BindTexture(body->texture[body->pick]);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    {
        GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
        f32 v;
        f32 y;
        f32 stepV;
        f32 stepY;
        s32 i;
        f32 in[6];
        f32 out[6];

        stepY = body->gap / 16.0f;
        y = node->pos.y;
        stepV = body->gap / 64.0f;
        v = 0.0f;
        color.a = (u8) (s32) (255.0f * body->fade);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();

        in[0] = -0.5f;
        in[1] = 0.0f;
        in[2] = 0.0f;
        in[3] = 0.5f;
        in[4] = 0.0f;
        in[5] = 0.0f;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 34);
        /* Steps over the body four bytes at a time, reading `curve` (+0x20)
         * and `curveRate` (+0x60) from it: they are one run of 32 floats, so
         * the last step reads curve[16], the first `curveRate`. */
        for (i = 0; i < 17; i++) {
            mtx.m[3][1] = y;
            TransformPoints(mtx.m, out, in, 2);
            y -= stepY;
            GXPosition3f32(out[0], out[1], out[2]);
            GXColor4u8(color.r, color.g, color.b, color.a);
            GXTexCoord2f32(0.0f, v);
            GXPosition3f32(out[3], out[4], out[5]);
            GXColor4u8(color.r, color.g, color.b, color.a);
            GXTexCoord2f32(1.0f, v);
            v += stepV;
            in[0] = body->curve[0] - 0.5f;
            in[1] = 0.0f;
            in[2] = body->curveRate[0];
            in[3] = 0.5f + body->curve[0];
            in[4] = 0.0f;
            in[5] = body->curveRate[0];
            body = (ShapeEffectBody *) ((u8 *) body + 4);
        }
        GXEnd();
    }
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
}
