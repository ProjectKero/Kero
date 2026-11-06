#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FrogLauncherExtraData.h"
#include "game/FrogLauncher.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/ModelNodeDraw.h"
#include "game/Mtx44.h"
#include "game/ActorMovement.h"
#include "game/ProjectileSweep.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/Vec3Math.h"
#include "game/AnimationNodeOps.h"
#include "game/AllocAnimationNode.h"
#include "game/EasingAndBasis.h"
#include "game/Scene.h"
#include "game/ActorAlloc.h"
#include "game/AimArcBuffer.h"
#include "game/MathConstants.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/ActorCode.h"
#include "game/AnimationNodeState.h"
#include "game/AlignedMtx44.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/PsVec.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXLighting.h"
#include "dolphin/gx/GXStruct.h"
#include "game/MotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/DistSqXZ.h"

/**
 * @note Address: 0x8004D280
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Copies the 3 floats at `vec` into the frog launcher's aim point
 * (extra data +0x54). Called by OpInitFrogLauncher.
 */
void SetFrogLauncherAimPoint(Actor *actor, f32 *vec) {
    FrogLauncherExtraData *extraData = actor->extraData;
    extraData->aimPoint.x = vec[0];
    extraData->aimPoint.y = vec[1];
    extraData->aimPoint.z = vec[2];
}

/**
 * @note Address: 0x8004D254
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Appends to g_aimArcBuffer (see include/game/AimArcBuffer.h):
 * writes `actor` into `actorEntries` and `time` into the parallel
 * `floatEntries`, both indexed by the `ptrCount` counter, then
 * increments that counter.
 */
void AppendAimArcActor(Actor *actor, f32 time) {
    s32 count = g_aimArcBuffer.ptrCount;

    g_aimArcBuffer.actorEntries[count] = actor;
    g_aimArcBuffer.floatEntries[count] = time;

    count = g_aimArcBuffer.ptrCount;
    g_aimArcBuffer.ptrCount = count + 1;
}

AimArcBuffer g_aimArcBuffer;

static f32 g_aimCurveTimings[7] = { 0.10000001f, 0.20000002f, 0.3f, 0.6f, 4.0f, 4.066667f, 4.8f };

/* The launcher's carrier actors. */
static inline Actor *AllocCarrier(Actor *parent) {
    return AllocShapeFramesAnimation(parent);
}

/* Binds the textures of `actor`'s shape primitives in turn, up to the fifth,
 * and returns the fifth one's texture id. A shape with fewer primitives
 * leaves `texture` unset. */
static inline u16 BindShapeTexturesUpTo(Actor *actor) {
    u16 texture;
    s32 j;
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->shapeIndex].shape;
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
 * @note Match: 100%
 *
 * Sets up the aiming curve on `curve`: makes it an ACTOR_CODE_FROG_LAUNCHER
 * actor, gives it and `landing` their history carriers, puts `landing` a
 * fixed offset (rotated by the curve's basis) from the curve, then builds its
 * two decals: the rainbow one plays the color track queued in
 * g_aimArcBuffer's ring, the target one the texture track queued in its
 * second list (the texture ids it will bind are noted in trackedKinds). Both
 * decals are started and the curve is returned.
 *
 * The fifth primitive's texture comes from BindShapeTexturesUpTo; it is
 * read unset when the shape has fewer than five primitives.
 */
Actor *InitFrogLauncher(Actor *curve, Actor *landing) {
    s32 i;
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
    aim->phase = AIM_CURVE_PHASE_REBUILD_TRAIL;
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
    for (i = 0; i < g_aimArcBuffer.ringCounter; i++) {
        j = g_aimArcBuffer.ring[i].color;
        AppendColorKeyframe(rainbow, j, g_aimArcBuffer.ring[i].time);
    }
    shape = g_scene->shapeTable->entries[curve->shapeIndex].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 1) {
            ((AnimationNodeState *) rainbow->extraData)->u.colorKeys.textureId = prim->textureId;
            break;
        }
        prim = NextShapePrimitive(prim);
    }

    targetDecal = AllocAnimationNode(curve, ANIMATION_KIND_TEXTURE_KEYFRAMES, ANIMATION_EASING_LINEAR);
    ((AnimationNodeState *) rainbow->extraData)->u.colorKeys.target = targetDecal;
    aim->targetDecal = targetDecal;
    ResetTextureKeyframes(targetDecal);
    for (j = 0; j < g_aimArcBuffer.entryCount2; j++) {
        g_aimArcBuffer.trackedKinds[j] = AppendTextureKeyframe(targetDecal, g_aimArcBuffer.entryKinds2[j], g_aimArcBuffer.entryTimes2[j], 4);
    }
    g_aimArcBuffer.trackedKinds[g_aimArcBuffer.entryCount2 - 1] = BindShapeTexturesUpTo(curve);
    SetColorKeyframeFlags(aim->rainbow, 1);
    SetTextureKeyframeFlags(aim->targetDecal, 1);
    return curve;
}

/**
 * @note Address: 0x8004CC7C
 * @note Size: 0x2DC
 * @note Match: 100%
 *
 * A pre-draw hook of the launcher curve's primitives. The rainbow's color
 * keyframes are reached through the curve's shape child's frame sequence
 * (`decal`). For the primitive whose texture id is the keyframes'
 * `textureId`, the material color becomes the blend of the colors at
 * `index` and the next, `blend` of the way, and is set as channel 0's. A
 * primitive whose texture id is one of the tracked kinds gets the current
 * texture of the keyframes' target (the target decal) bound to slot 0.
 * Counts the draw and always returns TRUE.
 */
BOOL TrailDecalPrimitiveHook(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    AnimationColorKeys *fade = &((AnimationNodeState *) ((AnimationNodeState *) ((FrogLauncherExtraData *) node->extraData)->anim.shapeChild->extraData)->u.frames.decal->extraData)->u.colorKeys;
    u8 *toG;
    s32 i;

    if (prim->textureId == fade->textureId) {
        DrawItemList list;
        PackedColor mixed;
        GXColor to;
        GXColor from;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, fade->textureId);

        memcpy(&list, slot, DRAW_ITEM_LIST_HEADER_SIZE);
        list.items = slot->items;
        i = fade->index;
        from = fade->colors[i].rgba;
        to = fade->colors[i + 1].rgba;
        mixed.rgba.a = from.a + (u8) (s32) (fade->blend * (to.a - from.a));
        mixed.rgba.r = from.r + (u8) (s32) (fade->blend * (to.r - from.r));
        /* Artificial: read through a pointer, kept for instruction order. */
        toG = &to.g;
        mixed.rgba.g = from.g + (u8) (s32) (fade->blend * (*toG - from.g));
        mixed.rgba.b = from.b + (u8) (s32) (fade->blend * (to.b - from.b));
        list.defaultChanColor.rgba.a = from.a + (u8) (s32) (fade->blend * (to.a - from.a));
        list.defaultChanColor.rgba.r = from.r + (u8) (s32) (fade->blend * (to.r - from.r));
        i = *toG;
        list.defaultChanColor.rgba.g = from.g + (u8) (s32) (fade->blend * (i - from.g));
        list.defaultChanColor.rgba.b = from.b + (u8) (s32) (fade->blend * (to.b - from.b));
        GXSetChanMatColor(GX_COLOR0, mixed.rgba);
        SetChannelParams(0, CHANNEL_FIELD_MAT_SRC | CHANNEL_FIELD_MAT_COLOR, 0, *(u32 *) &mixed);
    }
    for (i = 0; i < 5; i++) {
        if (prim->textureId == g_aimArcBuffer.trackedKinds[i]) {
            SetTexObjByIndex(0, ((AnimationNodeState *) fade->target->extraData)->u.keys.out0);
            break;
        }
    }
    fade->drawCount++;
    return TRUE;
}

/* Whether the frog is standing on the launcher's pad, ready to be thrown:
 * still, and within reach of the point 3.2 units along its curve. */
static inline s32 TryLauncherGrab(Actor *launcher, Actor *frog) {
    FrogLauncherExtraData *mark = launcher->extraData;
    ModelExtraData *anim;

    if (frog != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        anim = frog->extraData;
        if (anim->flags & MODEL_REWOUND) {
            return 0;
        }
        if (anim->pose == MOVEMENT_POSE_RESTING) {
            Vec pt;
            Mtx44 mtx;

            if (anim->poseParam < 0.03f) {
                return 0;
            }
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 3.2f;
            BuildNodeLocalToWorldMtx(mtx, mark->curve);
            TransformPoint(&pt, &pt, mtx);
            if (DistSqXZ(&pt, &frog->pos) < 2.25f) {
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
    mark->flightTime = ComputeDistance3D(&mark->toLanding.x) / g_aimArcBuffer.distanceScale;
}

/* Throws `frog` toward the aim point at 45 degrees with the speed that
 * covers the horizontal distance, plus up to 0.2 either way. */
static inline void LaunchFrogAtAim(Actor *frog, ModelExtraData *anim, FrogLauncherExtraData *mark) {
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

    for (i = 0; i < g_aimArcBuffer.ptrCount; i++) {
        Actor *entry = g_aimArcBuffer.actorEntries[i];
        AppendAnimationFrame(mark->trailA, entry->shapeIndex, g_aimArcBuffer.floatEntries[i], 0);
    }
}

/* trailB morphs between two shapes; this value, when not 0, pins how far
 * along that morph it is instead of letting the animation advance it (0 lets
 * it play). SHOW pins it at the start, DRAW_TRAIL eases it up to draw the
 * trail out, PULL_FROG eases it back down as the frog is pulled along the
 * curve, then sets it to 0. */
static inline f32 *TrailHold(FrogLauncherExtraData *mark) {
    AnimationNodeState *anim = mark->trailB->extraData;

    return &anim->u.frames.hold;
}

/* The WAIT phase's grab: shows the aim curve toward the frog on the pad and
 * carries the frog along it. */
static inline void StartAim(Actor *actor, FrogLauncherExtraData *mark, Actor *player) {
    AnimationNodeState *actorLink;
    AnimationNodeState *actorLink2;

    mark->phase = AIM_CURVE_PHASE_SHOW;
    BuildAimTrails(mark);

    AimLandingAtFrog(mark, player);
    SetMovementPose(player, MOVEMENT_POSE_CARRIED);
    actorLink = mark->rainbow->extraData;
    actorLink->u.colorKeys.flags &= ~1;
    actorLink2 = mark->targetDecal->extraData;
    actorLink2->u.keys.flags &= ~ANIM_KEYS_FLAG_PAUSED;
    StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_AIM_SHOWN);
    PlaySfxAtPositionB(SFX_FROG_LAUNCHER_AIM_SHOWN, &actor->pos, 100.0f);
}

/* The LAUNCH phase's throw: makes the launcher passable, turns `frog` toward the aim
 * point and throws it. `dir` and `basis` are the caller's work space for the
 * aim direction and the frog's new orientation. */
static inline void ThrowFrog(Actor *actor, Actor *frog, FrogLauncherExtraData *mark, Vec *dir, Mtx44 basis) {
    ModelExtraData *anim = frog->extraData;
    MotionSweep *sweep = anim->sweep;

    actor->flags &= ~ACTOR_FLAG_SOLID;
    SubVec(dir, &mark->aimPoint, &mark->landing->pos);
    NormalizeVec3(dir);
    sweep->anchor.x = dir->x;
    sweep->anchor.y = 0.0f;
    sweep->anchor.z = dir->z;
    BuildBasisFromDirection(&sweep->anchor, basis);
    CopyMtx34ToVecRows(frog->rot, basis);
    LaunchFrogAtAim(frog, anim, mark);
}

/**
 * @note Address: 0x8004C3F4
 * @note Size: 0x888
 * @note Match: 100%
 *
 * Tick of a Frog Launcher (actor code 5, Bottle Cap #23; city3 places 9): its
 * aiming curve (a rainbow spline that ends in a target decal where the frog
 * will land): advances the phase timer and steps the `phase` machine.
 * WAIT waits for the level's player and, once TryLauncherGrab says the
 * frog is on the pad, aims the curve between the landing spot and the frog
 * (toLanding, flightTime); SHOW, DRAW_TRAIL and PULL_FROG ease the curve's
 * trail and the frog along it (through TrailHold), HOVER fires timed events,
 * PAUSE waits, and LAUNCH turns the frog toward the aim point and throws it
 * (ThrowFrog). REBUILD_TRAIL and IDLE_TRAIL rebuild the idle trail from the
 * aim arc buffer and wait for the player to leave. Phase changes
 * start one of the curve actor's events (StartActorEvent).
 */
void TickFrogLauncher(Scene *scene, Actor *actor) {
    Actor *player;
    FrogLauncherExtraData *mark;

    mark = actor->extraData;
    mark->timer += scene->frameDt;
    switch (mark->phase) {
    case AIM_CURVE_PHASE_REBUILD_TRAIL: {
        if (g_aimArcBuffer.ptrCount != 0) {
            ResetAnimationPlayback(mark->trailA);
            AppendLaunchTrailFrames(mark);
            SetAnimationFramesRepeats(mark->trailA, -1);
            mark->phase = AIM_CURVE_PHASE_IDLE_TRAIL;
            actor->flags |= ACTOR_FLAG_SOLID;
        } else {
            mark->phase = AIM_CURVE_PHASE_WAIT;
        }
        break;
    }
    case AIM_CURVE_PHASE_IDLE_TRAIL:
        if (g_levelData->player != NULL) {
            ResetAnimationPlayback(mark->trailA);
            mark->flags &= ~FROG_LAUNCHER_FLAGS_EVENTS;
            mark->phase = AIM_CURVE_PHASE_WAIT;
        }
        break;
    default:
        break;
    case AIM_CURVE_PHASE_WAIT: {

        mark->timer = 0.0f;
        player = g_levelData->player;
        if (player == NULL) {
            mark->phase = AIM_CURVE_PHASE_REBUILD_TRAIL;
            break;
        }

        if (TryLauncherGrab(actor, player)) {
            StartAim(actor, mark, player);
        }
        break;
    }
    case AIM_CURVE_PHASE_SHOW: {
        f32 *hold = TrailHold(mark);

        *hold = 1e-05f;
        if (mark->timer > g_aimCurveTimings[1]) {
            mark->phase = AIM_CURVE_PHASE_DRAW_TRAIL;
        }
        break;
    }
    case AIM_CURVE_PHASE_DRAW_TRAIL: {
        f32 t = mark->timer;
        f32 result;
        f32 *hold = TrailHold(mark);

        if (t > g_aimCurveTimings[2]) {
            mark->flags = (mark->flags | FROG_LAUNCHER_FLAG_RELEASED);
            mark->phase = AIM_CURVE_PHASE_PULL_FROG;
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_PULL_FROG);
        } else {
            result = EvaluateEasingCurve(1, (t - g_aimCurveTimings[1]) / (g_aimCurveTimings[2] - g_aimCurveTimings[1]), 1.0f);
            *hold = result * mark->flightTime;
        }
        break;
    }
    case AIM_CURVE_PHASE_PULL_FROG: {
        f32 t = mark->timer;
        f32 *hold = TrailHold(mark);

        if (t > g_aimCurveTimings[3]) {
            *hold = 0.0f;
            ResetAnimationPlayback(mark->trailB);
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_HOVER);
            mark->phase = AIM_CURVE_PHASE_HOVER;
        } else {
            f32 ease;

            ease = (t - g_aimCurveTimings[2]) / (g_aimCurveTimings[3] - g_aimCurveTimings[2]);
            ease = 1.0f - ease;

            ease = EvaluateEasingCurve(1, ease, 1.0f);
            ScaleAddVec(&mark->target->pos, &mark->toLanding, ease, &mark->landing->pos);
            *hold = ease * mark->flightTime;
        }
        break;
    }
    case AIM_CURVE_PHASE_HOVER: {
        f32 t = mark->timer;

        if (t > g_aimCurveTimings[4]) {
            mark->target->pos.x = mark->landing->pos.x;
            mark->target->pos.y = mark->landing->pos.y;
            mark->target->pos.z = mark->landing->pos.z;
            mark->phase = AIM_CURVE_PHASE_PAUSE;
            PlaySfxAtPositionB(SFX_FROG_LAUNCHER_AIM_STEP, &mark->curve->pos, 100.0f);
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_HOVER_END);
        } else if (!(mark->flags & FROG_LAUNCHER_FLAG_EVENT_6_RAN) && t >= 1.0f) {
            mark->flags |= FROG_LAUNCHER_FLAG_EVENT_6_RAN;
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_HOVER_1S);
        } else if (!(mark->flags & FROG_LAUNCHER_FLAG_EVENT_7_RAN) && t >= 2.0f) {
            mark->flags |= FROG_LAUNCHER_FLAG_EVENT_7_RAN;
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_HOVER_2S);
        } else if (!(mark->flags & FROG_LAUNCHER_FLAG_EVENT_8_RAN) && t >= 3.0f) {
            mark->flags |= FROG_LAUNCHER_FLAG_EVENT_8_RAN;
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_HOVER_3S);
        }
        break;
    }
    case AIM_CURVE_PHASE_PAUSE: {
        if (mark->timer > g_aimCurveTimings[5]) {
            PlaySfxAtPositionB(SFX_FROG_LAUNCHER_AIM_STEP, &mark->curve->pos, 20.0f);
            mark->phase = AIM_CURVE_PHASE_LAUNCH;
        }
        break;
    }
    case AIM_CURVE_PHASE_LAUNCH: {
        if ((mark->flags & FROG_LAUNCHER_FLAG_RELEASED) && (mark->timer > 4.4f)) {
            Actor *frog = mark->target;
            Vec dir;
            Mtx44 basis;

            ThrowFrog(actor, frog, mark, &dir, basis);
            mark->target = NULL;
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_THROWN);
            mark->flags = (mark->flags & ~FROG_LAUNCHER_FLAG_RELEASED);
        }

        if (mark->timer > g_aimCurveTimings[6]) {
            SetColorKeyframeFlags(mark->rainbow, 1);
            SetTextureKeyframeFlags(mark->targetDecal, 1);
            StartActorEvent(mark->curve, FROG_LAUNCHER_EVENT_DONE);
            mark->phase = AIM_CURVE_PHASE_REBUILD_TRAIL;
        }
        break;
    }
    }
}

/* Refills both trail carriers from the aim arc buffer for one pass:
 * trailA with the buffer's entries, trailB with the half-second pair the
 * curve eases along. */
static void BuildAimTrails(FrogLauncherExtraData *mark) {
    s32 i;

    ResetAnimationPlayback(mark->trailA);
    ResetAnimationPlayback(mark->trailB);
    for (i = 0; i < g_aimArcBuffer.entryCount; i++) {
        AppendAnimationFrame(mark->trailA, g_aimArcBuffer.entryKinds[i], g_aimArcBuffer.entryTimes[i], 0);
    }
    AppendAnimationFrame(mark->trailB, g_aimArcBuffer.pairKindA, 0.5f, 0);
    AppendAnimationFrame(mark->trailB, g_aimArcBuffer.pairKindB, 0.5f, 0);
    AppendAnimationFrame(mark->trailB, g_aimArcBuffer.pairKindADup, 0.0f, 0);
    SetAnimationFramesRepeats(mark->trailA, 1);
    SetAnimationFramesRepeats(mark->trailB, 1);
}
