#include "game/Actor.h"
#include <dolphin/types.h>
#include "game/GameState.h"
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/FireActorMovementEvent.h"
#include "game/CalcProjectileRange.h"
#include "game/StartActorEvent.h"
#include "game/MTRandomFloat.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/Vec3NormalizeH.h"
#include "game/Fmodf.h"
#include "game/SetActorModelFlags.h"
#include "game/RandomSign.h"
#include "game/SetTextureKeyframeFlags.h"
#include "game/CopyMtx34ToVecRows.h"
#include "game/BuildBasisFromDirection.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Scene.h"
#include "game/AppendMotionFrame.h"
#include "game/MotionTrailBuffer.h"
#include "game/AimCurveExtraData.h"
#include "game/ResetWalkerForLaunch.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#include "game/SetActorExtraDataShortField0x28.h"
#include "game/TickAimCurve.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/MathConstants.h"
#include <dolphin/gx.h>
#include <string.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/TrailDecalFade.h"
#include "game/TrailDecalPrimitiveHook.h"
#include "game/ActorCode.h"
#include "game/ActorType8ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/AllocActorWithBytes.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendColorKeyframe.h"
#include "game/AppendTextureKeyframe.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Mtx33ToMtx44.h"
#include "game/PsVec.h"
#include "game/ResetActorSubStateAt0x10.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/AddTextureKeyframe.h"
#include "game/InitAimCurve.h"


/* Not yet decompiled (still an auto blob) - real 3-arg call shape
 * (dst, out, src) confirmed at this function's own case-0 call site;
 * a 2nd call site (case 6) only has 2 live registers at the real call -
 * the 3rd argument's register is unconfirmed/possibly dead there,
 * passed as NULL (known non-byte-exact residual). */
/* real 2-arg signature confirmed via ground-truth disasm at this call site (game/FloatSplitUtil.c) - x is MTRandomFloat()'s own return value, passed through implicitly (f1 never reloaded between the two `bl`s) */

extern MotionTrailBuffer g_motionTrailBuffer;




static f32 g_aimCurveTimings[7] = { 0.10000001f, 0.20000002f, 0.3f, 0.6f, 4.0f, 4.066667f, 4.8f };

/* ActorCode03's bobbing frame for each sixteenth of its cycle: up 0-7, back down. */
u8 g_actorCode03FrameCycle[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0 };


extern MotionTrailBuffer g_motionTrailBuffer;







/**
 * @note Address: 0x8004C3F4
 * @note Size: 0x888
 * @note Match: 89.68% (fuzzy)
 *
 * The aiming curve's per-frame update (Champion mode's rainbow spline that
 * ends in a target decal where the frog will land): advances the phase
 * timer and steps the `phase` machine. Phase 0 waits for the level's
 * player and, unless the level or the frog's pose says otherwise, aims the
 * curve from the frog to the landing spot (toLanding, flightTime); the
 * later phases ease the curve's trail along it (frames.hold of the trail
 * carrier's motion state), restart the rainbow and target decals, and
 * turn the frog's launch heading (its MotionSweep anchor) onto the curve.
 * Each phase change runs the curve actor's event script, if it has one,
 * with the phase as the kind.
 *
 * NonMatching: register allocation, and the paired-single subtracts.
 */
void TickAimCurve(Scene *arg0, Actor *arg1) {
    AimCurveExtraData *mark = arg1->extraData;
    u16 phase;

    mark->timer = (f32) (mark->timer + arg0->frameDt);
    phase = mark->phase;

    switch (phase) {
    case 7: {
        if (g_motionTrailBuffer.ptrCount != 0) {
            s32 i;

            ResetMotionPlayback(mark->trailA);
            for (i = 0; i < (s32) g_motionTrailBuffer.ptrCount; i++) {
                Actor *entry = g_motionTrailBuffer.actorEntries[i];
                AppendMotionFrame(mark->trailA, entry->param2, g_motionTrailBuffer.floatEntries[i], 0);
            }
            SetActorExtraDataShortField0x28(mark->trailA, -1);
            mark->phase = 8U;
            arg1->flags |= ACTOR_FLAG_SOLID;
            return;
        }
        mark->phase = 0U;
        return;
    }
    case 8: {
        LevelData *levelData = g_levelData;
        if (levelData->player != NULL) {
            u16 flags;
            ResetMotionPlayback(mark->trailA);
            flags = mark->flags & 0xFE01;
            mark->flags = flags;
            mark->phase = 0U;
            return;
        }
        return;
    }
    default:
        return;
    case 0: {
        LevelData *levelData = g_levelData;
        Actor *actor;
        s32 doTransition;

        mark->timer = (f32) 0.0f;
        actor = levelData->player;
        if (actor == NULL) {
            mark->phase = 7U;
            return;
        }

        if (levelData->flags & 0x820) {
            doTransition = 0;
        } else {
            RenderSlotExtraData *anim = actor->extraData;
            if (anim->flags & 0x80) {
                doTransition = 0;
            } else if (anim->pose == 6) {
                if (anim->unk10 < 0.03f) {
                    doTransition = 0;
                } else {
                    f32 pt[3];
                    Mtx44 mtx;
                    f32 dx, dz;

                    pt[0] = 0.0f;
                    pt[1] = 0.0f;
                    pt[2] = 3.2f;
                    BuildNodeLocalToWorldMtx(mtx, mark->curve);
                    TransformPoint(pt, pt, mtx);
                    dx = pt[0] - actor->pos.x;
                    dz = pt[2] - actor->pos.z;
                    if (((dz * dz) + (dx * dx)) < 2.25f) {
                        mark->target = actor;
                        doTransition = 1;
                    } else {
                        doTransition = 0;
                    }
                }
            } else {
                doTransition = 0;
            }
        }

        if (doTransition) {
            Actor *src2 = mark->landing;
            Vec *dst = &mark->toLanding;
            Mtx44 basis;
            Actor *dst2;
            void *actorLink;
            MotionNodeState *actorLink2;
            Actor *slot44;

            mark->phase = 1U;
            ResetMotionPlayback(mark->trailA);
            ResetMotionPlayback(mark->trailB);
            {
                s32 i;
                for (i = 0; i < (s32) g_motionTrailBuffer.entryCount; i++) {
                    AppendMotionFrame(mark->trailA, g_motionTrailBuffer.entryKinds[i], g_motionTrailBuffer.entryTimes[i], 0);
                }
            }
            AppendMotionFrame(mark->trailB, g_motionTrailBuffer.pairKindA, 0.5f, 0);
            AppendMotionFrame(mark->trailB, g_motionTrailBuffer.pairKindB, 0.5f, 0);
            AppendMotionFrame(mark->trailB, g_motionTrailBuffer.pairKindADup, 0.0f, 0);
            SetActorExtraDataShortField0x28(mark->trailA, 1);
            SetActorExtraDataShortField0x28(mark->trailB, 1);

            /* Real Gekko paired-single delta subtract into `dst` (m2c
             * cannot decode ps_sub) - subtracts the 2 source records'
             * own 0x38/0x3C/0x40/0x44 position fields, hand-transcribed
             * directly from disasm. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) actor + 0x38);
                register f32 *pB = (f32 *) ((u8 *) src2 + 0x38);
                register f32 *pDst = (f32 *) dst;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 0, 0
                    psq_l    ps_b0, 0(pB), 0, 0
                    psq_l    ps_a1, 8(pA), 0, 0
                    psq_l    ps_b1, 8(pB), 0, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 0, 0
                }
#endif // clang-format on
            }

            BuildBasisFromDirection(dst, basis);
            CopyMtx34ToVecRows(src2->rot, basis);
            slot44 = src2;
            slot44->flags |= ACTOR_FLAG_ROTATED;
            mark->flightTime = (f32) (ComputeDistance3D((f32 *) dst) / g_motionTrailBuffer.distanceScale);
            FireActorMovementEvent(actor, 8);
            actorLink = mark->rainbow->extraData;
            M2C_FIELD(actorLink, u16 *, 0x56) = (u16) (M2C_FIELD(actorLink, u16 *, 0x56) & 0xFFFE);
            actorLink2 = mark->targetDecal->extraData;
            actorLink2->u.keys.flags &= ~1;
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 1);
            }
            PlaySfxAtPositionB(0x10B, &arg1->pos, 100.0f);
            return;
        }
        return;
    }
    case 1: {
        MotionNodeState *anim = mark->trailB->extraData;
        anim->u.frames.hold = 1e-05f;
        if (mark->timer > g_aimCurveTimings[1]) {
            mark->phase = 2U;
            return;
        }
        return;
    }
    case 2: {
        f32 t = mark->timer;
        MotionNodeState *anim = mark->trailB->extraData;
        f32 result;
        Actor *dst2;

        if (t > g_aimCurveTimings[2]) {
            mark->flags = (u16) (mark->flags | 1);
            mark->phase = 3U;
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 2);
            }
            return;
        }
        result = EvaluateEasingCurve(1, (t - g_aimCurveTimings[1]) / (g_aimCurveTimings[2] - g_aimCurveTimings[1]), 1.0f);
        anim->u.frames.hold = (result * mark->flightTime);
        return;
    }
    case 3: {
        f32 t = mark->timer;
        MotionNodeState *anim = mark->trailB->extraData;
        Actor *dst2;

        if (t > g_aimCurveTimings[3]) {
            anim->u.frames.hold = 0.0f;
            ResetMotionPlayback(mark->trailB);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 3);
            }
            mark->phase = 4U;
            return;
        }
        {
            f32 ease = EvaluateEasingCurve(1, 1.0f - ((t - g_aimCurveTimings[2]) / (g_aimCurveTimings[3] - g_aimCurveTimings[2])), 1.0f);

            ScaleAddVec(&mark->target->pos, &mark->toLanding, ease,
                        &mark->landing->pos);
            anim->u.frames.hold = (ease * mark->flightTime);
        }
        return;
    }
    case 4: {
        f32 t = mark->timer;
        u16 flags40;
        Actor *dst2;

        if (t > g_aimCurveTimings[4]) {
            Actor *slot1C = mark->target;
            Actor *slot48 = mark->landing;

            slot1C->pos.x = slot48->pos.x;
            slot1C->pos.y = slot48->pos.y;
            slot1C->pos.z = slot48->pos.z;
            mark->phase = 5U;
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 100.0f);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 9);
            }
            return;
        }

        flags40 = mark->flags;
        if (!(flags40 & 0x100) && (t >= 1.0f)) {
            mark->flags = (u16) (flags40 | 0x100);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 6);
            return;
            }
            return;
        }
        if (!(flags40 & 0x80) && (t >= 2.0f)) {
            mark->flags = (u16) (mark->flags | 0x80);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 7);
            return;
            }
            return;
        }
        if (!(flags40 & 0x40) && (t >= 3.0f)) {
            mark->flags = (u16) (mark->flags | 0x40);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 8);
            return;
            }
        }
        return;
    }
    case 5: {
        if (mark->timer > g_aimCurveTimings[5]) {
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 20.0f);
            mark->phase = 6U;
            return;
        }
        return;
    }
    case 6: {
        if ((mark->flags & 1) && (mark->timer > 4.4f)) {
            Actor *slot1C = mark->target;
            RenderSlotExtraData *anim = slot1C->extraData;
            MotionSweep *markerRec = anim->sweep;
            Actor *slot48 = mark->landing;
            Actor *dst2;
            Vec dirBuf;
            Vec xzBuf;
            Mtx44 basis;
            f32 dirNorm;

            arg1->flags &= ~ACTOR_FLAG_SOLID;

            /* Real delta-into-normalize idiom, same class as the case-0
             * block above: subtract 2 records' 0x38/0x3C/0x40/0x44
             * fields into a local buffer, hand-transcribed via
             * paired-single ps_sub (m2c cannot decode it), then
             * normalize the first 3 floats in place via NormalizeVec3. */
            SubVec(&dirBuf, &mark->aimPoint, &slot48->pos);
            NormalizeVec3(&dirBuf);
            dirNorm = dirBuf.x;
            markerRec->anchor.x = dirNorm;
            markerRec->anchor.y = 0.0f;
            markerRec->anchor.z = dirBuf.z;
            BuildBasisFromDirection(&markerRec->anchor, basis);
            CopyMtx34ToVecRows(slot1C->rot, basis);

            /* Same delta pattern feeding ComputeXZDistance instead of
             * NormalizeVec3. */
            SubVecXZ(&xzBuf, &mark->aimPoint, &slot48->pos);
            {
                f32 dist = ComputeXZDistance(&xzBuf.x);
                /* Real disasm only sets f2/f3 for this call (no f1
                 * load) - the confirmed 3-float-arg header (see
                 * game/SetupLevelStateTurn.c) means f1 carries a genuinely
                 * dead/unconfirmed leftover value here; 0.0f is a
                 * placeholder, a known non-byte-exact residual. */
                f32 speed = CalcProjectileSpeed(0.0f, -(PI_F / 4.0f), anim->scale);
                f32 rand = (f32) RandomSign();
                ResetWalkerForLaunch((Actor *) slot1C, 0, (Fmodf(MTRandomFloat(), 0.2f) * rand) + speed, -(PI_F / 4.0f));
            }
            mark->target = NULL;
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 4);
            }
            mark->flags = (u16) (mark->flags & 0xFFFE);
        }

        if (mark->timer > g_aimCurveTimings[6]) {
            Actor *dst2;
            SetActorModelFlags(mark->rainbow, 1);
            SetTextureKeyframeFlags(mark->targetDecal, 1);
            dst2 = mark->curve;
            if (dst2->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, dst2->eventIndex, NULL, 5);
            }
            mark->phase = 7U;
        }
        return;
    }
    }
}

/**
 * @note Address: 0x8004CC7C
 * @note Size: 0x2DC
 * @note Match: 74.33% (fuzzy)
 *
 * A pre-draw hook of a trail decal node's primitives. The decal's fade state
 * is reached through three links of extra data. For the primitive whose
 * texture id is the fade's `kind`, the material color becomes the blend of
 * the two keyframe colors at `keyIndex` and the next, `blend` of the way,
 * and is set as channel 0's. A primitive whose texture id is one of the
 * tracked kinds gets the texture of the fade's target bound to slot 0.
 * Counts the draw and always returns TRUE.
 *
 * NonMatching: retail computes the four channels of the list color after
 * the four of the material color, keeping the integer conversions and
 * recomputing the products; its frame is 0x10 larger and one more saved
 * register is used.
 */
BOOL TrailDecalPrimitiveHook(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    TrailDecalFade *fade = &((TrailDecalExtraData *) ((TrailDecalOwnerExtraData *) ((TrailDecalHolderExtraData *) node->extraData)->holder->extraData)->decal->extraData)->fade;
    s32 i;

    if (prim->textureId == fade->kind) {
        DrawItemList list;
        PackedColor mixed;
        GXColor to;
        GXColor from;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, fade->kind);

        memcpy(&list, slot, DRAW_ITEM_LIST_HEADER_SIZE);
        list.items = slot->items;
        from = fade->keys[fade->keyIndex];
        to = fade->keys[fade->keyIndex + 1];
        mixed.rgba.a = from.a + (u8) (s32) (fade->blend * (f32) (to.a - from.a));
        mixed.rgba.r = from.r + (u8) (s32) (fade->blend * (f32) (to.r - from.r));
        mixed.rgba.g = from.g + (u8) (s32) (fade->blend * (f32) (to.g - from.g));
        mixed.rgba.b = from.b + (u8) (s32) (fade->blend * (f32) (to.b - from.b));
        list.defaultChanColor.rgba.a = from.a + (u8) (s32) (fade->blend * (f32) (to.a - from.a));
        list.defaultChanColor.rgba.r = from.r + (u8) (s32) (fade->blend * (f32) (to.r - from.r));
        list.defaultChanColor.rgba.g = from.g + (u8) (s32) (fade->blend * (f32) (to.g - from.g));
        list.defaultChanColor.rgba.b = from.b + (u8) (s32) (fade->blend * (f32) (to.b - from.b));
        GXSetChanMatColor(GX_COLOR0, mixed.rgba);
        SetChannelParams(0, 0x18, 0, mixed.packed);
    }
    for (i = 0; i < 5; i++) {
        if (prim->textureId == g_motionTrailBuffer.trackedKinds[i]) {
            SetTexObjByIndex(0, ((TrailDecalTargetExtraData *) fade->target->extraData)->texture);
            break;
        }
    }
    fade->frames++;
    return TRUE;
}

/**
 * @note Address: 0x8004CF58
 * @note Size: 0x2FC
 * @note Match: 97.41% (fuzzy)
 *
 * Sets up the aiming curve on `curve`: makes it an ACTOR_CODE_AIM_CURVE
 * actor, gives it and `landing` their history carriers, puts `landing` a
 * fixed offset (rotated by the curve's basis) from the curve, then builds its
 * two decals: the rainbow one plays the color track queued in
 * g_motionTrailBuffer's ring, the target one the texture track queued in its
 * second list (the texture ids it will bind are noted in trackedKinds). Both
 * decals are started and the curve is returned.
 */
Actor *InitAimCurve(Actor *curve, Actor *landing) {
    AimCurveExtraData *aim;
    Actor *carrierA;
    Actor *carrierB;
    Actor *rainbow;
    Actor *targetDecal;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    ActorType8Kind12Data *trailExtra;
    Vec offset;
    AlignedMtx44 basis;
    s32 i;
    u16 texture;

    InitCtxSubtypeAndAllocExtraData(curve, ACTOR_CODE_AIM_CURVE);
    aim = curve->extraData;
    carrierA = AllocChildActorWithShapeRecordBuffer(curve);
    carrierB = AllocChildActorWithShapeRecordBuffer(landing);
    aim->trailA = carrierA;
    aim->trailB = carrierB;
    aim->curve = curve;
    aim->landing = landing;
    aim->flags = 0;
    aim->phase = 7;
    aim->timer = 0.0f;
    curve->callback = TrailDecalPrimitiveHook;
    landing->pos.x = curve->pos.x;
    landing->pos.y = curve->pos.y;
    landing->pos.z = curve->pos.z;
    offset.x = 0.0f;
    offset.y = 0.4575f;
    offset.z = 0.47f;
    Mtx33ToMtx44(basis.m, curve->rot);
    RotatePoint(&offset, &offset, basis.m);
    AddVec(&landing->pos, &landing->pos, &offset);
    landing->rot[0] = curve->rot[0];
    landing->rot[1] = curve->rot[1];
    landing->rot[2] = curve->rot[2];

    trailExtra = aim->trail->extraData;
    rainbow = AllocActorWithBytes(curve, 0x10, 0);
    trailExtra->decal = rainbow;
    aim->rainbow = rainbow;
    ResetActorSubStateAt0x10(rainbow);
    for (i = 0; i < g_motionTrailBuffer.ringCounter; i++) {
        AppendColorKeyframe(rainbow, g_motionTrailBuffer.ring[i].color, g_motionTrailBuffer.ring[i].time);
    }
    shape = g_scene->shapeTable->entries[curve->param2].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 1) {
            ((ActorType8DecalData *) rainbow->extraData)->textureId = prim->textureId;
            break;
        }
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }

    targetDecal = AllocActorWithBytes(curve, 0x11, 0);
    ((ActorType8DecalData *) rainbow->extraData)->next = targetDecal;
    aim->targetDecal = targetDecal;
    AddTextureKeyframe(targetDecal);
    for (i = 0; i < g_motionTrailBuffer.entryCount2; i++) {
        g_motionTrailBuffer.trackedKinds[i] = AppendTextureKeyframe(targetDecal, g_motionTrailBuffer.entryKinds2[i], g_motionTrailBuffer.entryTimes2[i], 4);
    }
    shape = g_scene->shapeTable->entries[curve->param2].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 4) {
            texture = prim->textureId;
            break;
        }
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }
    g_motionTrailBuffer.trackedKinds[g_motionTrailBuffer.entryCount2 - 1] = texture;
    SetActorModelFlags(aim->rainbow, 1);
    SetTextureKeyframeFlags(aim->targetDecal, 1);
    return curve;
}
