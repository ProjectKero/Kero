#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>

#include "game/Actor.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/ModelNodeDraw.h"
#include "game/TransformPoints.h"
#include "game/ActorMovement.h"
#include "game/ProjectileSweep.h"
#include "game/KeroVM.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/Vec3Math.h"
#include "game/AnimationNodeOps.h"
#include "game/AllocAnimationNode.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/Scene.h"
#include "game/ActorAlloc.h"
#include "game/MotionTrailBuffer.h"
#include "game/FrogLauncherExtraData.h"
#include "game/FrogLauncher.h"
#include "game/MathConstants.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemList.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/TrailDecalFade.h"
#include "game/ActorCode.h"
#include "game/AnimationNodeState.h"
#include "game/AlignedMtx44.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXLighting.h"
#include "dolphin/gx/GXStruct.h"
#include "game/MotionSweep.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorEvent.h"

MotionTrailBuffer g_motionTrailBuffer;

static f32 g_aimCurveTimings[7] = { 0.10000001f, 0.20000002f, 0.3f, 0.6f, 4.0f, 4.066667f, 4.8f };


/* The launcher's carrier actors and its motion decal. */
static inline Actor *AllocCarrier(Actor *parent) {
    return AllocChildActorWithShapeRecordBuffer(parent);
}

static inline Actor *AllocTextureAnimation(Actor *parent) {
    return AllocAnimationNode(parent, ANIMATION_KIND_TEXTURE_KEYFRAMES, ANIMATION_EASING_LINEAR);
}

/* Binds the textures of `shape`'s primitives in turn, up to the fifth, and
 * returns the fifth one's texture id. A shape with fewer primitives leaves
 * `texture` unset, as retail does. */
static inline u16 BindShapeTexturesUpTo(ShapeRecord *shape) {
    u16 texture;
    s32 j;
    ShapePrimitive *prim = &shape->firstPrimitive;

    for (j = 0; j < shape->primitiveCount; j++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (j == 4) {
            texture = prim->textureId;
            break;
        }
        prim = NextShapePrimitive(prim);
    }
    return texture;
}

/* Puts the landing marker 0.47 ahead of the curve's start, in its pose, and returns the trail
 * node's extra data. */
static inline AnimationNodeState *PlaceLandingAtCurve(Vec *offset, AlignedMtx44 *basis, Actor *curve, Actor *landing, FrogLauncherExtraData *aim) {
    AnimationNodeState *trailExtra;

    offset->z = 0.47f;
    Mtx33ToMtx44(basis->m, curve->rot);
    RotatePoint(offset, offset, basis->m);
    AddVec(&landing->pos, &landing->pos, offset);
    landing->rot[0] = curve->rot[0];
    landing->rot[1] = curve->rot[1];
    landing->rot[2] = curve->rot[2];

    trailExtra = aim->anim.shapeChild->extraData;
    return trailExtra;
}

/**
 * @note Address: 0x8004CF58
 * @note Size: 0x2FC
 * @note Match: 99.55% (fuzzy) 14 (objcmp) 14 (rawdiff) equivalent
 *
 * Sets up the aiming curve on `curve`: makes it an ACTOR_CODE_FROG_LAUNCHER
 * actor, gives it and `landing` their history carriers, puts `landing` a
 * fixed offset (rotated by the curve's basis) from the curve, then builds its
 * two decals: the rainbow one plays the color track queued in
 * g_motionTrailBuffer's ring, the target one the texture track queued in its
 * second list (the texture ids it will bind are noted in trackedKinds). Both
 * decals are started and the curve is returned.
 *
 * The fifth primitive's texture comes from the BindShapeTexturesUpTo
 * helper. Its `texture` is read unset when the shape has fewer than five
 * primitives; as the helper's local it is numbered after the compiler's
 * temporaries, which puts that read in retail's register (a
 * function-scope `texture` cannot get there).
 *
 * NonMatching: saved-register numbering only: `i`, trailExtra and the
 * first loop's cursor and counter sit in other registers than retail's
 * (an inline getter for trailExtra and `i` declared before `j` fix two of
 * them and move others).
 */
Actor *InitFrogLauncher(Actor *curve, Actor *landing) {
    Actor *carrierA;
    Actor *carrierB;
    FrogLauncherExtraData *aim;
    Actor *targetDecal;
    ShapeRecord *shape;
    s32 j;
    ShapePrimitive *prim;
    AnimationNodeState *trailExtra;
    Vec offset;
    AlignedMtx44 basis;
    s32 i;
    Actor *rainbow;

    InitCtxSubtypeAndAllocExtraData(curve, ACTOR_CODE_FROG_LAUNCHER);
    aim = curve->extraData;
    carrierA = AllocCarrier(curve);
    carrierB = AllocCarrier(landing);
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
    trailExtra = PlaceLandingAtCurve(&offset, &basis, curve, landing, aim);
    rainbow = AllocAnimationNode(curve, ANIMATION_KIND_KEYFRAME_TIMER, ANIMATION_EASING_LINEAR);
    trailExtra->u.frames.decal = rainbow;
    aim->rainbow = rainbow;
    ResetColorKeyframes(rainbow);
    for (i = 0; i < g_motionTrailBuffer.ringCounter; i++) {
        j = g_motionTrailBuffer.ring[i].color;
        AppendColorKeyframe(rainbow, j, g_motionTrailBuffer.ring[i].time);
    }
    /* Inline copy of GetActorShape: calling it changes this function's code. */
    shape = g_scene->shapeTable->entries[curve->shapeIndex].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 1) {
            ((AnimationDecalData *) rainbow->extraData)->textureId = prim->textureId;
            break;
        }
        prim = NextShapePrimitive(prim);
    }

    targetDecal = AllocTextureAnimation(curve);
    ((AnimationDecalData *) rainbow->extraData)->next = targetDecal;
    aim->targetDecal = targetDecal;
    AddTextureKeyframe(targetDecal);
    for (j = 0; j < g_motionTrailBuffer.entryCount2; j++) {
        g_motionTrailBuffer.trackedKinds[j] = AppendTextureKeyframe(targetDecal, g_motionTrailBuffer.entryKinds2[j], g_motionTrailBuffer.entryTimes2[j], 4);
    }
    /* Inline copy of GetActorShape: calling it changes this function's code. */
    shape = g_scene->shapeTable->entries[curve->shapeIndex].shape;
    g_motionTrailBuffer.trackedKinds[g_motionTrailBuffer.entryCount2 - 1] = BindShapeTexturesUpTo(shape);
    SetActorModelFlags(aim->rainbow, 1);
    SetTextureKeyframeFlags(aim->targetDecal, 1);
    return curve;
}

/**
 * @note Address: 0x8004CC7C
 * @note Size: 0x2DC
 * @note Match: 100%
 *
 * A pre-draw hook of a trail decal node's primitives. The decal's fade state
 * is reached through three links of extra data. For the primitive whose
 * texture id is the fade's `kind`, the material color becomes the blend of
 * the two keyframe colors at `keyIndex` and the next, `blend` of the way,
 * and is set as channel 0's. A primitive whose texture id is one of the
 * tracked kinds gets the texture of the fade's target bound to slot 0.
 * Counts the draw and always returns TRUE.
 *
 * The packed color is read through its address, which keeps the draw list's
 * copy of the blend from reusing the first one's conversions, as in retail.
 */
BOOL TrailDecalPrimitiveHook(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    TrailDecalFade *fade = &((TrailDecalExtraData *) ((TrailDecalOwnerExtraData *) ((TrailDecalHolderExtraData *) node->extraData)->holder->extraData)->decal->extraData)->fade;
    u8 *toG;
    s32 i;

    if (prim->textureId == fade->kind) {
        DrawItemList list;
        PackedColor mixed;
        GXColor to;
        GXColor from;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, fade->kind);

        memcpy(&list, slot, DRAW_ITEM_LIST_HEADER_SIZE);
        list.items = slot->items;
        i = fade->keyIndex;
        from = fade->keys[i];
        to = fade->keys[i + 1];
        mixed.rgba.a = from.a + (u8) (s32) (fade->blend * (to.a - from.a));
        mixed.rgba.r = from.r + (u8) (s32) (fade->blend * (to.r - from.r));
        /* Reading the end key's green channel through a pointer gives the
         * conversion order that matches retail; no confirmed retail-source basis. */
        toG = &to.g;
        mixed.rgba.g = from.g + (u8) (s32) (fade->blend * (*toG - from.g));
        mixed.rgba.b = from.b + (u8) (s32) (fade->blend * (to.b - from.b));
        list.defaultChanColor.rgba.a = from.a + (u8) (s32) (fade->blend * (to.a - from.a));
        list.defaultChanColor.rgba.r = from.r + (u8) (s32) (fade->blend * (to.r - from.r));
        i = *toG;
        list.defaultChanColor.rgba.g = from.g + (u8) (s32) (fade->blend * (i - from.g));
        list.defaultChanColor.rgba.b = from.b + (u8) (s32) (fade->blend * (to.b - from.b));
        GXSetChanMatColor(GX_COLOR0, mixed.rgba);
        SetChannelParams(0, 0x18, 0, *(u32 *) &mixed);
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

/* Whether the frog is standing on the launcher's pad, ready to be thrown:
 * still, and within reach of the point 3.2 units along its curve. */
static inline s32 TryLauncherGrab(Actor *launcher, Actor *frog) {
    FrogLauncherExtraData *mark = launcher->extraData;
    RenderSlotExtraData *anim;

    if (frog != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        anim = frog->extraData;
        if (anim->flags & 0x80) {
            return 0;
        }
        if (anim->pose == 6) {
            Vec pt;
            Mtx44 mtx;
            f32 dx, dz;

            if (anim->unk10 < 0.03f) {
                return 0;
            }
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 3.2f;
            BuildNodeLocalToWorldMtx(mtx, mark->curve);
            TransformPoint(&pt, &pt, mtx);
            dx = pt.x;
            dx -= frog->pos.x;
            dz = pt.z;
            dz -= frog->pos.z;
            dx *= dx;
            dx += dz * dz;
            if (dx < 2.25f) {
                mark->target = frog;
                return 1;
            }
        }
    }
    return 0;
}

/* Points the landing actor along `toLanding` (from the landing spot to the
 * frog) and sets the flight time from its length. */
static inline void AimLandingAtFrog(FrogLauncherExtraData *mark, Actor *frog) {
    Mtx44 basis;

    SubVec(&mark->toLanding, &frog->pos, &mark->landing->pos);
    BuildBasisFromDirection(&mark->toLanding, basis);
    CopyMtx34ToVecRows(mark->landing->rot, basis);
    mark->landing->flags |= ACTOR_FLAG_ROTATED;
    mark->flightTime = ComputeDistance3D(&mark->toLanding.x) / g_motionTrailBuffer.distanceScale;
}

/* Throws `frog` toward the aim point at 45 degrees with the speed that
 * covers the horizontal distance, plus up to 0.2 either way. */
static inline void LaunchFrogAtAim(Actor *frog, RenderSlotExtraData *anim, FrogLauncherExtraData *mark) {
    Vec xz;
    f32 speed;

    SubVecXZ(&xz, &mark->aimPoint, &mark->landing->pos);
    speed = CalcProjectileSpeed(ComputeXZDistance(&xz.x), -(PI_F / 4.0f), anim->scale);
    ResetWalkerForLaunch(frog, 0, Fmodf(MTRandomFloat(), 0.2f) * RandomSign() + speed, -(PI_F / 4.0f));
}

static void BuildAimTrails(FrogLauncherExtraData *mark);

/* Appends the buffered shapes, each with its time, to the launcher's trail. */
static inline void AppendLaunchTrailFrames(FrogLauncherExtraData *mark) {
    s32 i;

    for (i = 0; i < g_motionTrailBuffer.ptrCount; i++) {
        Actor *entry = g_motionTrailBuffer.actorEntries[i];
        AppendAnimationFrame(mark->trailA, entry->shapeIndex, g_motionTrailBuffer.floatEntries[i], 0);
    }
}

/* The frog's render slot state and its motion sweep. Getters rather than
 * field reads in TickFrogLauncher: the launch sequence's `sweep` takes
 * retail's register only as a getter's local. */
static inline RenderSlotExtraData *FrogState(Actor *frog) {
    RenderSlotExtraData *anim = frog->extraData;

    return anim;
}

static inline MotionSweep *FrogSweep(RenderSlotExtraData *anim) {
    MotionSweep *sweep = anim->sweep;

    return sweep;
}

/**
 * @note Address: 0x8004C3F4
 * @note Size: 0x888
 * @note Match: 99.93% (fuzzy) 8 (objcmp) 8 (rawdiff) equivalent
 *
 * Tick of a Frog Launcher (actor code 5, Bottle Cap #23; city3 places 9): its
 * aiming curve (a rainbow spline that ends in a target decal where the frog
 * will land): advances the phase timer and steps the `phase` machine.
 * Phase 0 waits for the level's player and, once TryLauncherGrab says the
 * frog is on the pad, aims the curve between the landing spot and the frog
 * (toLanding, flightTime); phases 1-3 ease the curve's trail and the frog
 * along it (frames.hold of the trail carrier's motion state), phase 4
 * fires timed events, and phase 6 turns the frog toward the aim point and
 * throws it (LaunchFrogAtAim). Phases 7 and 8 rebuild the idle trail from
 * the motion trail buffer and wait for the player to leave. Phase changes
 * run the curve actor's event script, if it has one (RunCurveEvent).
 *
 * NonMatching: saved-register numbering only: the trail carrier's motion
 * state in phases 2 and 3 (r25 for retail's r29) and the frog's render slot
 * state in phase 6 (r27 for r31). The allocator's replay wants those
 * pointers numbered above BuildAimTrails' loop temporaries, which no named
 * local, helper local or parameter gets. The distance test spells `dz` like `dx`
 * and squares `dx` in place, which gives those three instructions retail's
 * registers; `ease` in phase 3 is assigned in two steps for the same reason.
 */
void TickFrogLauncher(Scene *scene, Actor *actor) {
    Actor *player;
    FrogLauncherExtraData *mark;

    mark = actor->extraData;
    mark->timer += scene->frameDt;
    switch (mark->phase) {
    case 7: {
        if (g_motionTrailBuffer.ptrCount != 0) {
            ResetAnimationPlayback(mark->trailA);
            AppendLaunchTrailFrames(mark);
            SetAnimationFramesRepeats(mark->trailA, -1);
            mark->phase = 8U;
            actor->flags |= ACTOR_FLAG_SOLID;
        } else {
            mark->phase = 0U;
        }
        break;
    }
    case 8:
        if (g_levelData->player != NULL) {
            ResetAnimationPlayback(mark->trailA);
            mark->flags &= ~0x1FE;
            mark->phase = 0U;
        }
        break;
    default:
        break;
    case 0: {

        mark->timer = 0.0f;
        player = g_levelData->player;
        if (player == NULL) {
            mark->phase = 7U;
            break;
        }

        if (TryLauncherGrab(actor, player)) {
            AnimationDecalData *actorLink;
            AnimationNodeState *actorLink2;

            mark->phase = 1U;
            BuildAimTrails(mark);

            AimLandingAtFrog(mark, player);
            SetMovementPose(player, 8);
            actorLink = mark->rainbow->extraData;
            actorLink->flags &= ~1;
            actorLink2 = mark->targetDecal->extraData;
            actorLink2->u.keys.flags &= ~1;
            StartActorEvent(mark->curve, 1);
            PlaySfxAtPositionB(0x10B, &actor->pos, 100.0f);
        }
        break;
    }
    case 1: {
        AnimationNodeState *anim = mark->trailB->extraData;

        anim->u.frames.hold = 1e-05f;
        if (mark->timer > g_aimCurveTimings[1]) {
            mark->phase = 2U;
        }
        break;
    }
    case 2: {
        f32 t = mark->timer;
        AnimationNodeState *anim = mark->trailB->extraData;
        f32 result;

        if (t > g_aimCurveTimings[2]) {
            mark->flags = (mark->flags | 1);
            mark->phase = 3U;
            StartActorEvent(mark->curve, 2);
        } else {
            result = EvaluateEasingCurve(1, (t - g_aimCurveTimings[1]) / (g_aimCurveTimings[2] - g_aimCurveTimings[1]), 1.0f);
            anim->u.frames.hold = result * mark->flightTime;
        }
        break;
    }
    case 3: {
        f32 t = mark->timer;
        AnimationNodeState *anim = mark->trailB->extraData;

        if (t > g_aimCurveTimings[3]) {
            anim->u.frames.hold = 0.0f;
            ResetAnimationPlayback(mark->trailB);
            StartActorEvent(mark->curve, 3);
            mark->phase = 4U;
        } else {
            f32 ease;

            ease = (t - g_aimCurveTimings[2]) / (g_aimCurveTimings[3] - g_aimCurveTimings[2]);
            ease = 1.0f - ease;

            ease = EvaluateEasingCurve(1, ease, 1.0f);
            ScaleAddVec(&mark->target->pos, &mark->toLanding, ease, &mark->landing->pos);
            anim->u.frames.hold = ease * mark->flightTime;
        }
        break;
    }
    case 4: {
        f32 t = mark->timer;

        if (t > g_aimCurveTimings[4]) {
            mark->target->pos.x = mark->landing->pos.x;
            mark->target->pos.y = mark->landing->pos.y;
            mark->target->pos.z = mark->landing->pos.z;
            mark->phase = 5U;
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 100.0f);
            StartActorEvent(mark->curve, 9);
        } else if (!(mark->flags & 0x100) && t >= 1.0f) {
            mark->flags |= 0x100;
            StartActorEvent(mark->curve, 6);
        } else if (!(mark->flags & 0x80) && t >= 2.0f) {
            mark->flags |= 0x80;
            StartActorEvent(mark->curve, 7);
        } else if (!(mark->flags & 0x40) && t >= 3.0f) {
            mark->flags |= 0x40;
            StartActorEvent(mark->curve, 8);
        }
        break;
    }
    case 5: {
        if (mark->timer > g_aimCurveTimings[5]) {
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 20.0f);
            mark->phase = 6U;
        }
        break;
    }
    case 6: {
        if ((mark->flags & 1) && (mark->timer > 4.4f)) {
            Actor *frog = mark->target;
            RenderSlotExtraData *anim = FrogState(frog);
            MotionSweep *sweep = FrogSweep(anim);
            Vec dir;
            Mtx44 basis;

            actor->flags &= ~ACTOR_FLAG_SOLID;
            SubVec(&dir, &mark->aimPoint, &mark->landing->pos);
            NormalizeVec3(&dir);
            sweep->anchor.x = dir.x;
            sweep->anchor.y = 0.0f;
            sweep->anchor.z = dir.z;
            BuildBasisFromDirection(&sweep->anchor, basis);
            CopyMtx34ToVecRows(frog->rot, basis);
            LaunchFrogAtAim(frog, anim, mark);
            mark->target = NULL;
            StartActorEvent(mark->curve, 4);
            mark->flags = (mark->flags & 0xFFFE);
        }

        if (mark->timer > g_aimCurveTimings[6]) {
            SetActorModelFlags(mark->rainbow, 1);
            SetTextureKeyframeFlags(mark->targetDecal, 1);
            StartActorEvent(mark->curve, 5);
            mark->phase = 7U;
        }
        break;
    }
    }
}


/* Refills both trail carriers from the motion trail buffer for one pass:
 * trailA with the buffer's entries, trailB with the half-second pair the
 * curve eases along. A plain static after TickFrogLauncher, as retail's
 * pool shows: compiled first (deferred functions go in reverse), then
 * inlined; the linker strips the unused copy. */
static void BuildAimTrails(FrogLauncherExtraData *mark) {
    s32 i;

    ResetAnimationPlayback(mark->trailA);
    ResetAnimationPlayback(mark->trailB);
    for (i = 0; i < g_motionTrailBuffer.entryCount; i++) {
        AppendAnimationFrame(mark->trailA, g_motionTrailBuffer.entryKinds[i], g_motionTrailBuffer.entryTimes[i], 0);
    }
    AppendAnimationFrame(mark->trailB, g_motionTrailBuffer.pairKindA, 0.5f, 0);
    AppendAnimationFrame(mark->trailB, g_motionTrailBuffer.pairKindB, 0.5f, 0);
    AppendAnimationFrame(mark->trailB, g_motionTrailBuffer.pairKindADup, 0.0f, 0);
    SetAnimationFramesRepeats(mark->trailA, 1);
    SetAnimationFramesRepeats(mark->trailB, 1);
}
