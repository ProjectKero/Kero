#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/ActorCode0FExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/DrawActorCode0FCurveStrip.h"
#include "game/Mtx44Identity.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoints.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/SharedConstants.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/SpawnActorCode0FWithTextures.h"
#include "game/SpawnActorCode0F.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/StepFlickerTexture.h"
#include "game/AttachActorEffect.h"
#include "game/SpawnScaledActorCopy.h"
#include "game/CopyTexBindingCacheEntry.h"
#include "game/ResetActorCounterByte0x1D.h"
#include "game/ActorCode9ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/LevelPlayerProximity.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/StartWalkerLaunch.h"
#include "game/TickActorCode09.h"
#include "game/BindActorEventRecord.h"
#include "game/ActorCode.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendMotionFrame.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/InitActorCode09.h"
#include "game/ActorCounterByte0x1E_1.h"


















/**
 * @note Address: 0x80042B18
 * @note Size: 0x404
 *
 * Draw callback of a code 0xF actor of kind 2 (the one with `curve`): a
 * hanging strip of 17 steps, unlit and drawn without depth writes. Each step
 * is two vertices half a unit either side of `curve[i]`, facing the camera
 * (the channel matrix is the camera's, transposed, placed at the parent
 * node), one `gap / 16` lower than the last and with its texture coordinate
 * running down the strip by `gap / 64`. Its colour is white with the alpha
 * `body->fade` scaled to 0-255. Skipped when the actor's own callback says
 * so; fog is switched off while it draws.
 *
 * NonMatching: the extra data pointer's register and the operand order of the
 * two `gap` multiplies (the pool names also differ until the code 9 unit
 * owns the constants).
 */
void DrawActorCode0FCurveStrip(Actor *node, void *item) {
    Actor *parent = *(Actor **) node;
    ActorCode0FBody *body = &((ActorCode0FExtraData *) node->extraData)->body;
    AlignedMtx44 mtx;
    s32 fog;

    /* Retail calls this actor's hook with the node alone. */
    if (node->callback != NULL && ((BOOL (*)(Actor *)) node->callback)(node) == 0) {
        return;
    }

    Mtx44Identity(mtx.m);
    SetChannelMtx(0, mtx.m);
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
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTextTexture(body->texture[body->pick]);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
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

        stepY = 0.0625f * body->gap;
        y = node->pos.y;
        stepV = 0.015625f * body->gap;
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
            body = (ActorCode0FBody *) ((u8 *) body + 4);
        }
    }
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x80042F1C
 * @note Size: 0xE4
 * @note Match: 100.00% (fuzzy)
 *
 * Makes the actor SpawnActorCode0F(2, ...) builds for `owner` and reads three
 * render-slot handles from `handles` (their shape indices, +0x14) into its
 * extra data as texture ids (+0x30, +0x32, +0x34), plus a random 0 to 2 at
 * +0x38; the actor takes the first handle's shape index as its own +0x14.
 * Plays sound 0x163 at the owner's position and returns the actor. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts.
 */
Actor *SpawnActorCode0FWithTextures(Actor *owner, s32 *handles) {
    Actor **table;
    Actor *actor = SpawnActorCode0F(2, owner, owner, 1.0f);
    ActorCode0FExtraData *extra;

    table = g_actorTable - 1;
    extra = (ActorCode0FExtraData *) actor->extraData;
    extra->body.texture[0] = GetSceneTextureId(table[handles[0]]->param2);
    extra->body.texture[1] = GetSceneTextureId(table[handles[1]]->param2);
    extra->body.texture[2] = GetSceneTextureId(table[handles[2]]->param2);
    extra->body.pick = (u8) (MTRandom() % 3);
    actor->param2 = table[handles[0]]->param2;
    PlaySfxAtPositionB(0x163, &owner->pos, 70.0f);
    return actor;
}

/**
 * @note Address: 0x80043000
 * @note Size: 0x1C0
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor that copies `source`'s vectors, scaled by
 * 1.9499999f, flagged (0x10100000, plus bit 0x08000000 of `b`'s flags) and
 * with `b`'s param2. Gives it an effect (AttachActorEffect with StepFlickerTexture as the
 * callback) and fills that effect's eight texture ids from the render slots
 * `slotIds` lists. Returns the actor.
 */
Actor *SpawnScaledActorCopy(Actor *source, Actor *b, s32 *slotIds) {
    Actor *copy = AllocActor(3, (u32) source, -1);
    Actor *effect;
    s16 *ids;
    s32 i;

    copy->vecA = source->vecA;
    copy->vecB = source->vecB;
    copy->pos = source->pos;
    copy->rot[0] = source->rot[0];
    copy->rot[1] = source->rot[1];
    copy->rot[2] = source->rot[2];
    copy->scale = source->scale;
    ScaleVec(&copy->scale, &copy->scale, 1.9499999f);
    copy->unk1B_lo = 7;
    copy->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    copy->flags |= (b->flags & ACTOR_FLAG_ROTATED) | 0x10100000;
    copy->param2 = b->param2;
    effect = AttachActorEffect(copy, StepFlickerTexture);
    ids = (s16 *) ((u8 *) effect->extraData + 0x3C);
    *(f32 *) ((u8 *) ids + 0x18) = 0.0f;
    for (i = 0; i < 8; i++) {
        ids[i] = GetSceneTextureId((g_actorTable[slotIds[i] - 1])->param2);
    }
    return copy;
}

/**
 * @note Address: 0x800431C0
 * @note Size: 0xF8
 * @note Match: 94.56% (fuzzy)
 *
 * One step of a flickering texture animation on the record `rec`, whose
 * animation state sits at rec+0x2C: a countdown (+0x14) to the next texture
 * frame, taken from rec+0x40 and reduced by `dt`; when it runs out it is
 * restarted at 0.1 less what it overshot, the next of the 8 texture indices
 * (+0x2C, cursor at +0x3C) is copied in and rec+0x28 is set. A brightness
 * (+0x18) drains by 3 per second while above 0 and restarts at 1.0 with a
 * one in 32 chance per step once it is 0; it scaled to 255 becomes the
 * record's alpha (+0x18). `owner` is not read. Real struct names past the
 * offsets used here are unconfirmed - kept as raw offset casts.
 *
 * NonMatching: register numbering only (the zero constant and the brightness
 * swap f1/f2, the cursor temporaries r0/r3).
 */
void StepFlickerTexture(void *owner, u8 *rec, f32 dt) {
    u8 *anim = rec + 0x2C;
    f32 duration = *(f32 *) (rec + 0x40);
    u8 next;
    f32 zero;
    f32 brightness;

    if (duration > dt) {
        *(f32 *) (anim + 0x14) = duration - dt;
    } else {
        *(f32 *) (anim + 0x14) = 0.1f - (dt - duration);
        CopyTexBindingCacheEntry(rec, *(u16 *) (anim + anim[0x10] * 2));
        rec[0x28] = 1;
        next = anim[0x10] + 1;
        anim[0x10] = next;
        if (next >= 8) {
            anim[0x10] = 0;
        }
    }
    zero = 0.0f;
    brightness = *(f32 *) (anim + 0x18);
    if (zero == brightness) {
        if ((MTRandom() & 0x3FFF) < 0x200) {
            *(f32 *) (anim + 0x18) = 1.0f;
        }
    } else {
        *(f32 *) (anim + 0x18) = brightness - 3.0f * dt;
        if (*(f32 *) (anim + 0x18) < zero) {
            *(f32 *) (anim + 0x18) = zero;
        }
    }
    *(s32 *) (rec + 0x18) = (s32) (255.0f * *(f32 *) (anim + 0x18));
}

/**
 * @note Address: 0x800432D0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the actor's own extra-data +0x1D byte counter (same field the
 * game/ActorCounterByte0x1D_N.c cluster decrements/increments) to 1,
 * then returns the new value. No decompiled `bl` caller found yet -
 * real trigger unconfirmed, but the field/shape match is solid.
 */
s32 ResetActorCounterByte0x1DToOne(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *extraData = target->extraData;
    extraData[0x1D] = 1;
    return extraData[0x1D];
}

/**
 * @note Address: 0x800432E4
 * @note Size: 0x5A0
 * @note Match: 92.05% (fuzzy)
 *
 * Tick callback of a code 9 actor, a gadget that takes the level player and
 * sends it along a track. While `busy` is set nothing runs. Phase 0 waits for
 * a standing (pose 6) player within 3.0f on the ground (kinds other
 * than 0) or, failing that, within 0.8f in 3D: either puts the player
 * in pose 7 and holds it; the near grab goes to phase 3 (the special kind 2
 * also switches the player to animation 0x16 and flags it 0x40000000; script
 * event 1), the far one to phase 1 (animation 0x10, a sound by the kind,
 * event 3). Phase 1 launches the player along the track segment its walker
 * is on, at 20.0f times the segment length (StartWalkerLaunch), and
 * lets go of it (phase 2). Phase 2 returns to 0 when no round is ending and
 * the player is gone, or repeats the near grab. 3 runs events 2 and 4 and goes
 * to 4; 4 puts the player back in pose 6 and lets go (phase 5); 5 waits for
 * the player to be gone. While `held` is set the player is kept in pose 7.
 * Returns 0.
 *
 * NonMatching: retail reloads the player's extra data after the proximity test (ours reuses the earlier load) and numbers its saved registers differently.
 */
s32 TickActorCode09(Scene *scene, Actor *actor) {
    ActorCode9ExtraData *extra = actor->extraData;

    if ((s32) extra->busy == 0) {
        switch (extra->phase) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6 && extra->order != 0) {
                    if (IsLevelPlayerFlatNear(actor, 3.0f) && player != NULL) {
                        RenderSlotExtraData *grabbed = player->extraData;

                        grabbed->pose = 7;
                        extra->phase = 3;
                        extra->held = 1;
                        if (extra->order == 2) {
                            SwitchAnimChannel(player, 0x16);
                            grabbed->flags |= 0x40000000;
                        }
                        BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 1);
                    }
                } else if (IsLevelPlayerWithin(actor, 0.8f)) {
                    extra->phase = 1;
                    playerExtra->pose = 7;
                    SwitchAnimChannel(player, 0x10);
                    extra->held = 1;
                    if (extra->order == 2) {
                        PlaySfxAtPositionB(0x162, &actor->pos, 20.0f);
                    } else {
                        PlaySfxAtPositionB(0x161, &actor->pos, 20.0f);
                    }
                    BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 3);
                }
            }
            break;
        }
        case 1: {
            Actor *player = g_levelData->player;
            MotionSweep *walker = ((RenderSlotExtraData *) player->extraData)->sweep;
            Vec *segment = &((Vec *) walker->path->data)[walker->pathCursor];
            Vec dir;
            f32 dy = segment[1].y - segment[0].y;
            f32 dx = segment[1].x - segment[0].x;
            f32 dz = segment[1].z - segment[0].z;
            f32 length;

            dir.x = -player->rot[2].x;
            dir.z = -player->rot[2].z;
            dir.y = 0.0f;
            length = FastSqrt(dz * dz + (dx * dx + dy * dy));
            StartWalkerLaunch(player, &dir, 20.0f * length, -0.1f);
            extra->phase = 2;
            extra->held = 0;
            break;
        }
        case 2: {
            Actor *player = g_levelData->player;

            if (g_levelData->flags & 0x820) {
                extra->phase = 0;
            } else if (player == NULL) {
                extra->phase = 0;
            } else if (((RenderSlotExtraData *) player->extraData)->pose == 6 && extra->order != 0) {
                if (IsLevelPlayerFlatNear(actor, 3.0f) && player != NULL) {
                    RenderSlotExtraData *grabbed = player->extraData;

                    grabbed->pose = 7;
                    extra->phase = 3;
                    extra->held = 1;
                    if (extra->order == 2) {
                        SwitchAnimChannel(player, 0x16);
                        grabbed->flags |= 0x40000000;
                    }
                    BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 1);
                }
            }
            break;
        }
        case 3:
            extra->phase = 4;
            BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 2);
            BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 4);
            break;
        case 4:
            ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 6;
            extra->held = 0;
            extra->phase = 5;
            break;
        case 5:
            if (g_levelData->player == NULL) {
                extra->phase = 0;
            }
            break;
        }
    }
    if (extra->held != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 7;
    }
    return 0;
}

/**
 * @note Address: 0x80043884
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1,
 * at a different actor extra-data byte offset (+0x1E instead of
 * +0x1D): decrements the actor's own extra-data +0x1E byte counter
 * by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002B998.c.
 */
void DecrementActorCounterByte0x1E_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] -= 1;
}

/**
 * @note Address: 0x80043898
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1E_1 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002B998.c.
 */
void IncrementActorCounterByte0x1E_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] += 1;
}

/**
 * @note Address: 0x800438AC
 * @note Size: 0x1C8
 * @note Match: 100% (fuzzy)
 *
 * Sets up `actor` with extra data code 9: flags 0x100000 set and 0x60000044
 * cleared, the low six bits of byte 0x1B cleared, and a child actor (with
 * flag 4 cleared) that plays a short sequence. The child queues the three
 * shape indices `first`, `second`, `third` in the order `order` picks (0:
 * first, second, third; 1: first, third, second; 2: the same order with
 * later times), and gets short field 0x28 set to -1. Returns `actor`.
 */
Actor *InitActorCode09(Actor *actor, s32 b, s32 order, u16 first, u16 second, u16 third) {
    ActorCode9ExtraData *extra;
    Actor *child;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_09);
    actor->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= ACTOR_FLAG_DYNAMIC;
    actor->flags &= ~ACTOR_FLAG_SOLID;
    actor->unk1B_lo = 0;
    child = AllocChildActorWithShapeRecordBuffer(actor);
    child->flags &= ~ACTOR_FLAG_SOLID;
    extra = (ActorCode9ExtraData *) actor->extraData;
    extra->phase = 0;
    extra->actor = actor;
    extra->child = child;
    extra->eventCode = b;
    extra->order = order;
    switch (order) {
    case 0:
        ResetMotionPlayback(child);
        AppendMotionFrame(child, first, 0.5f, 3);
        AppendMotionFrame(child, second, 0.5f, 3);
        AppendMotionFrame(child, third, 0.5f, 3);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    case 1:
        ResetMotionPlayback(child);
        AppendMotionFrame(child, first, 0.5f, 3);
        AppendMotionFrame(child, third, 0.5f, 3);
        AppendMotionFrame(child, second, 0.5f, 3);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    case 2:
        ResetMotionPlayback(child);
        AppendMotionFrame(child, first, 0.5f, 3);
        AppendMotionFrame(child, second, 0.23333333f, 3);
        AppendMotionFrame(child, third, 0.43333334f, 3);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    }
    return actor;
}
