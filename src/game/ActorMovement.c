#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Planet.h"
#include "game/SnapToAttachPoints.h"
#include "game/ActorCode.h"
#include "game/ActorMovement.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/GameState.h"
#include "game/ChampionLevel.h"
#include "game/ActorSnapshot.h"
#include "game/IndexedElementArray.h"
#include "game/Actor.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/SweepCollision.h"
#include "game/GroundHeightProbes.h"
#include "game/fabsf.h"
#include "game/MovementKindParams.h"
#include "game/PsVec.h"
#include "game/ModelExtraData.h"
#include "game/ClassifyAabbCorners.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/EnsureProbeOffset.h"
#include "game/SweepQuery.h"
#include "game/Mtx44.h"
#include "game/SoundPlayback.h"
#include "game/SparkParticles.h"
#include "game/UnitAxes.h"
#include "game/AdvanceTrackCursor.h"
#include "game/LocalizedText.h"
#include "game/ShapeSkinning.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/KeroVM.h"
#include "game/ProjectileSweep.h"
#include "game/ActorPool.h"
#include "game/ResolvedCourseHandle.h"
#include "game/TouchMammothEventChild.h"
#include "game/DispatchActorHit.h"
#include "game/TryCollectMotionSweep.h"
#include "game/SceneViewCameras.h"
#include "game/GetActorWorldBounds.h"
#include "game/GroundPlane.h"
#include "game/LaunchLedgeMarker.h"
#include "game/Animation.h"
#include "game/MotionSweep.h"
#include "game/AlignToTrackSegment.h"
#include "game/ActorGroundFrame.h"
#include "game/SceneCamera.h"
#include "game/PadRumble.h"
#include "game/GroundHeightAbove.h"
#include "game/FloorBoundAt.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/KeroNatives.h"
#include "game/Fly.h"
#include "game/SaveSlotState.h"
#include "game/TrigPoly.h"
#include "game/FastSqrt.h"
#include "game/DrawItemList.h"
#include "game/MathConstants.h"
#include "game/AnimationNodeState.h"
#include "game/OctreeNode.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/PlaneOutcode.h"
#include "game/ShapeRecord.h"
#include "game/ShotMeter.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/ItemId.h"

/* Aims moveDir along the actor's flat motion since the last frame, reversed
 * when it moves against its facing while sinking. */
static inline void AimAlongMotion(Actor *actor, ModelExtraData *obj) {
    Vec dir;

    SubVecXZ(&dir, &actor->pos, &obj->prevPos);
    if (NormalizeVec3(&dir) > 1e-07f) {
        if (DotVec(&dir, &actor->rot[2]) < 0.0f && obj->rootDelta.y < 0.0f) {
            obj->moveDir.x = -dir.x;
            obj->moveDir.y = -dir.y;
            obj->moveDir.z = -dir.z;
        } else {
            obj->moveDir = dir;
        }
    }
}

Plane *g_groundHitPlane;

f32 g_groundMoveDamping = 0.975f;
u16 g_trackSegmentPoints[2] = {3, 4};

static void StartHoleCompletionCamera(Actor *actor, ModelExtraData *obj);
static void TiltTowardUpright(Actor *actor);
static void StandUpright(Actor *actor);

/* Moves the path cursor forward while the next node is closer to `pos`. */
static inline void SeekNearestPathNode(MotionSweep *track, Vec *pos) {
    u16 cursor = track->pathCursor;
    u16 count = track->pathCount;
    u8 *cand = track->path->data;
    s32 idx;
    f32 best = FLT_MAX;

    for (idx = cursor; idx < count; idx++) {
        f32 distSq = SquareDistVec((Vec *) cand, pos);

        if (distSq >= best) {
            break;
        }
        best = distSq;
    }

    if (--idx > track->pathCursor) {
        track->pathCursor = idx;
    }
}

/* Looks `reach` ahead of `actor` along its aim for a conveyor belt and, if
 * the ground there is one, puts in `velocity` how fast it carries that
 * point, in the world. */
static inline BOOL SampleConveyorBelt(Actor *actor, ModelExtraData *obj, f32 reach, Vec *velocity, Vec *pos) {
    Actor *hit;
    Actor *holder;
    AnimationNodeState *link;
    GroundProbe probe;
    AlignedMtx44 mtx;
    Vec local;

    ScaleAddVec(pos, &obj->moveDir, reach, &actor->pos);
    if (FindGroundHeightForActor(actor, obj, pos, &hit) == 1 && (holder = hit->extraData) != NULL && holder->type == ACTOR_TYPE_ANIMATION
        && (link = holder->extraData)->kind == ANIMATION_KIND_CONVEYOR_BELT) {
        probe.node = hit;
        probe.pos = *pos;
        if (ProbeNodeGroundHeight(&probe) != 0 && GetConveyorBeltVelocity(hit, link, &probe.local, probe.faceIndex, &local) != 0) {
            BuildNodeLocalToWorldMtx(mtx.m, hit);
            RotatePoint(velocity, &local, mtx.m);
            return TRUE;
        }
    }
    return FALSE;
}
/* Looks along the next `span` points of the actor's sweep path for a solid
 * node among those the sweep touched that the probe point (path point plus
 * probe offset) lies inside. Returns the first one found, or NULL. */
static inline Actor *FindSolidNodeAlongPathAhead(Actor *actor, ModelExtraData *obj, s32 span) {
    MotionSweep *track = obj->sweep;
    Actor *node;
    s32 i = track->pathCursor;
    s32 last = track->pathCursor + span;

    if (last >= track->pathCount) {
        last = track->pathCount - 1;
    }

    for (; i <= last; i++) {
        Vec *candidate = GetIndexedElement(track->path, i);
        Vec probePoint;

        EnsureProbeOffset(actor, obj);
        AddVec(&probePoint, &obj->probeOffset, candidate);

        for (node = track->touchedNodes; node != NULL; node = node->listNext) {
            if ((node->flags & ACTOR_FLAG_SOLID) &&
                TestPointVsActor(actor, node, &probePoint, obj->collisionRadius) != 0) {
                return node;
            }
        }
    }
    return NULL;
}
/* Points the movement texture's cache entry at the frame the record's
 * current texture offset (obj->0xE0) puts the owner's base frame on. */
static inline void ApplyMovementTextureFrame(ModelExtraData *obj, PlayerKindPreset *owner) {
    DrawItemList *tex = GetTextureCacheSlot(g_renderState.texBindingCache, obj->link->recordTable[2]->firstPrimitive.textureId);

    if (tex != NULL && tex->itemCount != 0) {
        tex->items->texIndex = (owner->energy + obj->firstTexIndex);
    }
}

/* Whether the course launches swings at the steeper angle. */
static inline BOOL IsSteepSwingCourse(void) {
    u8 courseIndex = g_levelData->courseIndex;
    BOOL steep = courseIndex >= COURSE_HYPNOTRON_1;

    if (!steep) {
        steep = courseIndex == COURSE_TECHTRON_3;
    }
    return steep;
}

/* Turns the actor's heading (obj->moveDir) about the vertical axis by a random
 * angle within +-range/2; a zero range leaves it alone. */
static inline void JitterHeading(ModelExtraData *obj, f32 range) {
    if (fabsf(range) > 1e-07f) {
        Mtx44 mtx;

        RotYToMtx44(mtx, range * (MTRandomFloat() - 0.5f));
        RotatePoint(&obj->moveDir, &obj->moveDir, mtx);
    }
}

/* Launches the actor off the ground on a short hop along its heading at
 * -60 degrees, faster the faster it was sliding, and takes pose 0xA.
 * Returns whether the hop finds a landing. */
static inline BOOL HopOffGround(Actor *actor, ModelExtraData *obj) {
    f32 speed = ComputeDistance3D(&obj->moveVelocity.x) / 6.0f;

    if (speed > 1.0f) {
        speed = 1.0f;
    }
    JitterHeading(obj, 0.0f);
    return LaunchLedgeMarker(actor, obj, -1.0471976f, 2.0f * speed, 1.0f);
}

/* Sweeps the probe box from the previous position to `pos` and lets the node
 * it hits react to the actor (DispatchActorHit, or TouchMammothEventChild for
 * a type 4 node). Returns the node, or NULL when nothing was hit or a type 12
 * node of subtype 2 or 0x13 answered 2. */
static inline Actor *SweepProbeAt(Actor *actor, ModelExtraData *obj, Vec *pos) {
    Actor *hit;
    Vec end;
    Vec start;

    EnsureProbeOffset(actor, obj);
    AddVec(&end, &obj->probeOffset, pos);
    AddVec(&start, &obj->prevPos, &obj->probeOffset);
    if (FindNodeHitBySweep(actor, &hit, &start, &end, obj->collisionRadius) != 0) {
        switch (hit->type) {
        case 12: {
            s32 r = DispatchActorHit(hit, actor, pos);

            if ((hit->subtype == ACTOR_CODE_TRAMPOLINE || hit->subtype == ACTOR_CODE_TARGET_WEB) && r == 2) {
                return NULL;
            }
            break;
        }
        case 4:
            TouchMammothEventChild(hit, actor, pos);
            break;
        }
        return hit;
    }
    return NULL;
}

/* Whether the actor is in pose 7 or 8, the poses after which a movement state
 * stops once its probe sweep hit something. */
static inline BOOL IsStoppedPose(ModelExtraData *obj) {
    u8 pose = obj->pose;
    BOOL stopped = FALSE;

    if (pose == MOVEMENT_POSE_CARRIED || pose == MOVEMENT_POSE_GRABBED) {
        stopped = TRUE;
    }
    return stopped;
}

/* Makes the wall node `wall` the support node, pushes the actor back out of
 * it and takes pose 0x17. */
static inline void StopAgainstWall(Actor *actor, ModelExtraData *obj, Actor *wall) {
    Vec start;
    Vec end;

    obj->supportNode = wall;
    EnsureProbeOffset(actor, obj);
    AddVec(&end, &obj->probeOffset, &actor->pos);
    AddVec(&start, &obj->prevPos, &obj->probeOffset);
    if (PushSweepEndOutOfNode(wall, actor, &start, &end, obj->collisionRadius) != 0) {
        SubVec(&actor->pos, &end, &obj->probeOffset);
    }
    SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
}

/* The shared end of the trajectory movement states: sweeps the probe box to
 * the actor's position, and when it hits a wall node (and the hit did not
 * put the actor in pose 7 or 8) makes that node the support node, pushes the
 * actor back out of it and takes pose 0x17. */
static inline void ProbeForWall(Actor *actor, ModelExtraData *obj) {
    Actor *hitNode = SweepProbeAt(actor, obj, &actor->pos);

    if (hitNode != NULL && !IsStoppedPose(obj) && ACTOR_IS_WALL(hitNode->flags)) {
        Vec end;
        Vec start;

        obj->supportNode = hitNode;
        EnsureProbeOffset(actor, obj);
        AddVec(&end, &obj->probeOffset, &actor->pos);
        AddVec(&start, &obj->prevPos, &obj->probeOffset);
        if (PushSweepEndOutOfNode(hitNode, actor, &start, &end, obj->collisionRadius) != 0) {
            SubVec(&actor->pos, &end, &obj->probeOffset);
        }
        SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
    }
}

/* The frog-in sound and score: the course event and the player's
 * counter 2 (unless level flags 0x820 hold them back), then the planet's
 * hole-completion marker sound at the actor. */
static inline void AnnounceFrogIn(Actor *actor) {
    s32 markerIdx;

    if (!(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        StartCourseEvent(2, 0);
        AddPlayerSlotCounterDelta(2, 1);
    }

    markerIdx = g_frogInSfxIds[GetCoursePlanetIndex()];
    if (markerIdx >= 0) {
        PlaySfxAtPositionB(markerIdx, &actor->pos, 100.0f);
    }
}

/* Rumbles the active player's pad for a frog-in and stops the sparkle trail. */
static inline void RumbleFrogIn(void) {
    s32 idx = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;

    if (idx >= 0) {
        InitRumbleChannelPattern(g_padRumbleChannels, idx, 7650.0f, 517.0f, 255.0f, 0.0f);
    }
    g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
    StopSmokePuffs();
}

/* Aims the sweep along `dir` from the actor's position, untilted and with
 * no sideways acceleration. */
static inline void AimSweepFromActor(MotionSweep *sweep, Vec *dir, Actor *actor) {
    sweep->angle = 0.0f;
    sweep->sideAccel = 0.0f;
    NormalizeVec3Into(&sweep->anchor, dir);
    sweep->origin = actor->pos;
}

/* Restarts the sweep from the actor's position, heading along `dir` at unit
 * speed, and simulates its landing. Returns whether it lands. */
static inline BOOL LaunchSweepFromActor(Actor *actor, ModelExtraData *obj, Vec *dir) {
    MotionSweep *sweep = obj->sweep;

    AimSweepFromActor(sweep, dir, actor);
    sweep->speed = 1.0f;
    obj->moveDir = sweep->anchor;
    obj->prevPos = actor->pos;

    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
        sweep->pathCursor = 0;
        return TRUE;
    }
    return FALSE;
}

/* Re-seats the actor's basis on the cached ground record, or else on the
 * nearest ground node under it. Returns 2 for the cached record, 1 for a
 * ground node and 0 when there is no ground. */
static inline s32 SeatOnGround(Actor *actor, ModelExtraData *obj) {
    Actor *hit = obj->contact;

    if (hit == NULL) {
        Plane *fresh = FindNearestNodeAndCacheResult(g_scene->octree, &actor->pos);

        if (fresh != NULL) {
            SeatActorOnGroundNode(actor, &fresh->normal);
            return 1;
        }
    } else {
        SeatActorOnCachedGround(actor, hit);
        return 2;
    }
    return 0;
}

/* Snaps the actor onto the ground under it (RefineActorGroundY), records the
 * ground's marker sound, and either hands off to the swing hit reaction or
 * seats the actor on the cached or nearest ground node. */
static inline void SettleOnGround(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 r = RefineActorGroundY(actor, obj, &actor->pos, obj->rootPos.z);

    if (r == REFINE_GROUND_NODE_FOUND) {
        obj->surface = g_scene->octree->cachedKind;
    } else {
        obj->surface = 0;
    }
    if (r & 4) {
        CommitSwingHitReaction(actor, obj, dt);
    } else {
        SeatOnGround(actor, obj);
    }
}

/* Moves the track cursor, four path points at a time from where it is, to
 * the first point at or above the actor's height. When the path ends first
 * the cursor goes to the highest point found below the actor instead. */
static inline void SeekTrackCursorToActorHeight(Actor *actor, ModelExtraData *obj) {
    MotionSweep *track = obj->sweep;
    IndexedElementArray *trackDesc = track->path;
    s32 idx = track->pathCursor;
    Vec *node = (Vec *) trackDesc->data + idx;
    f32 y = actor->pos.y;
    s32 bestIdx = -1;
    f32 bestDist = -FLT_MAX;
    f32 bound;

    while ((bound = node->y - y) < 0.0f) {
        if (bound >= bestDist) {
            bestIdx = idx;
            bestDist = bound;
        }
        idx += 4;
        node += 4;
        if (idx >= track->pathCount) {
            if (bestIdx < 0) {
                return;
            }
            idx = bestIdx;
            break;
        }
    }
    track->pathCursor = idx;
}

/**
 * @note Address: 0x800224DC
 * @note Size: 0x23C
 * @note Match: 100%
 *
 * The movement-state cluster's shared "fire event `pose` on `actor`"
 * dispatcher - reached from 70+ call sites project-wide. Shifts
 * `actor->extraData`'s own +0x7A "current event" byte into +0x7B
 * ("previous event"), stores `pose` into +0x7A, resets +0xC4 to
 * `1.0f`, then recomputes +0x0's own 32-bit flags word
 * (masking off bits 0x60002007 and setting bit 0x10000000) before the
 * `switch`. Each case ORs in its own additional flag bits and/or picks
 * a `newPhase` value (default -1, "leave `SwitchAnimChannel`
 * unchanged"); at the end, +0x0 is always rewritten with the
 * accumulated flags word (| 0x800), and if any case set `newPhase`,
 * calls `SwitchAnimChannel(actor, newPhase)` and zeroes
 * +0xA0/+0xA4/+0xA8.
 *
 * Two cases forward to sibling helpers: case 8/30 re-reads
 * `extraData->0x4` (a secondary node pointer) and forwards it to
 * `ReleaseFly` when it's a live "kind 0xC, sub 3" node; cases 9/10
 * call `PlaySfxAtPositionB(SFX_LANDING_BOUNCE, &actor->pos, 100.0f)`.
 */
void SetMovementPose(Actor *actor, s32 pose) {
    ModelExtraData *sub = actor->extraData;
    u32 flags;
    s32 newPhase = -1;

    sub->prevPose = sub->pose;
    sub->pose = pose;
    sub->animSpeed = 1.0f;
    flags = sub->flags & ~(MODEL_ANIM_HOLD | MODEL_PIN_ROOT_HEIGHT | MODEL_PROBE_OFFSET | MODEL_RISING | MODEL_LANDED | MODEL_FALLING);
    flags |= MODEL_PIN_ROOT;

    switch (pose) {
    case MOVEMENT_POSE_RESTING:
    case MOVEMENT_POSE_LAVA_SINK:
        sub->poseParam = 0.0f;
        /* fallthrough */
    case MOVEMENT_POSE_IDLE:
    case MOVEMENT_POSE_RESTED:
    case MOVEMENT_POSE_CONVEYOR:
    case MOVEMENT_POSE_JUMP_TO_FLY:
        newPhase = 0;
        break;
    case MOVEMENT_POSE_LAUNCH_LOCKED:
        PlaySfxAtPositionB(SFX_LANDING_BOUNCE, &actor->pos, 100.0f);
        newPhase = 4;
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        break;
    case MOVEMENT_POSE_FLY_RISING:
        flags |= 4;
        break;
    case MOVEMENT_POSE_FLY_FALLING:
        flags |= 1;
        break;
    case MOVEMENT_POSE_CARRIED:
    case 0x1E: {
        Actor *node = sub->supportNode;
        if (node != NULL && node->type == ACTOR_TYPE_ANIM_BLEND &&
            node->subtype == ACTOR_CODE_FLY) {
            ReleaseFly(node);
        }
        break;
    }
    case MOVEMENT_POSE_LAND_PATH_END:
        SeekAnimChannel(actor, 4, 0x443);
        flags |= MODEL_ANIM_HOLD | MODEL_LANDED;
        break;
    case MOVEMENT_POSE_LAND_PROBED:
        SeekAnimChannel(actor, 4, 0x400);
        flags |= MODEL_ANIM_HOLD | MODEL_LANDED;
        break;
    case MOVEMENT_POSE_BOUNCE:
        flags |= MODEL_RISING;
        if (sub->animIndex != 0x14) {
            newPhase = 0x14;
        }
        break;
    case MOVEMENT_POSE_LAUNCH:
        SeekAnimChannel(actor, 4, 0x50C);
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        PlaySfxAtPositionB(SFX_LANDING_BOUNCE, &actor->pos, 100.0f);
        break;
    case MOVEMENT_POSE_SKID:
        sub->stateTime = 0.0f;
        /* fallthrough */
    case MOVEMENT_POSE_SLIDE_GROUND_300:
    case MOVEMENT_POSE_SLIDE_SLOPE:
    case MOVEMENT_POSE_SLIDE_GROUND_400:
    case MOVEMENT_POSE_SLIDE_GROUND_700:
        newPhase = 0xC;
        break;
    case MOVEMENT_POSE_DESCEND_PROBING:
        flags |= MODEL_ANIM_HOLD | MODEL_FALLING;
        break;
    case MOVEMENT_POSE_DESCEND_BLEND:
        flags |= MODEL_ANIM_HOLD;
        newPhase = 0xD;
        sub->stateTime = 0.0f;
        break;
    case MOVEMENT_POSE_DESCEND_WINDOW:
        flags |= 1;
        break;
    case MOVEMENT_POSE_SWING_ROTATE:
        flags |= MODEL_ANIM_HOLD;
        newPhase = 0xE;
        break;
    case MOVEMENT_POSE_SWING_HOP:
        newPhase = 0xF;
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        break;
    case MOVEMENT_POSE_SWING_HOP_RISE:
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        SeekAnimChannel(actor, 0xF, 0x1F4);
        break;
    case MOVEMENT_POSE_LANDING_SEARCH:
        flags |= MODEL_ANIM_HOLD;
        break;
    case MOVEMENT_POSE_WALL_SPLAT:
        flags |= MODEL_ANIM_HOLD;
        newPhase = 9;
        break;
    case MOVEMENT_POSE_CATAPULT_WHIFF:
        flags |= MODEL_CATAPULT_HIT;
        newPhase = 6;
        break;
    case MOVEMENT_POSE_CATAPULT_STRIKE:
        flags |= MODEL_CATAPULT_HIT;
        /* fallthrough */
    case MOVEMENT_POSE_CATAPULT_READY:
        flags |= MODEL_ANIM_HOLD;
        newPhase = 3;
        break;
    case MOVEMENT_POSE_ACTION_ANIM:
        flags |= MODEL_ANIM_HOLD;
        newPhase = 0x18;
        break;
    }

    sub->flags = flags | MODEL_POSE_SET;

    if (newPhase != -1) {
        f32 zero;
        SwitchAnimChannel(actor, newPhase);
        zero = 0.0f;
        sub->rootDelta.x = zero;
        sub->rootDelta.y = zero;
        sub->rootDelta.z = zero;
    }
}
/**
 * @note Address: 0x80022460
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Puts the frog in the grabbed pose (7) at normal anim speed. Clears flags
 * 0x60002227 (among them airborne, landed, hold, height pin and probe
 * offset), pins the root and marks the pose changed; the animation holds at
 * its end unless `loop` is nonzero. Unless
 * `animChannel` is -1 it also switches to that channel and zeroes the root
 * delta.
 */
void GrabFrog(Actor *actor, s32 animChannel, s32 loop) {
    ModelExtraData *obj = actor->extraData;
    u32 flags;

    obj->pose = MOVEMENT_POSE_GRABBED;
    obj->animSpeed = 1.0f;

    flags = obj->flags & 0x9FFFDDD8;
    flags |= MODEL_PIN_ROOT;
    if (loop == 0) {
        flags |= MODEL_ANIM_HOLD;
    }
    flags |= MODEL_POSE_SET;
    obj->flags = flags;

    if (animChannel != -1) {
        f32 v;

        SwitchAnimChannel(actor, animChannel);
        v = 0.0f;
        obj->rootDelta.x = v;
        obj->rootDelta.y = v;
        obj->rootDelta.z = v;
    }
}
/* Flies the sweep into its path (created on first use), collects what it
 * hits and rewinds the path cursor. */
static inline void SimulateSweepPath(MotionSweep *sweep, s32 useExtraAccel) {
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, useExtraAccel) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->pathCursor = 0;
}

/**
 * @note Address: 0x80022368
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * StartWalkerSweep without the final speed scaling, and with +0x45 set to the
 * preset's bounces plus a random bit.
 */
void StartWalkerSweepUnscaled(Actor *actor, MotionSweep *sweep, ShotMeter *meter) {
    ModelExtraData *extra = actor->extraData;

    extra->bounceCount = 0;
    extra->bounceLimit = extra->preset->bounces + (MTRandomSmall() & 1);
    extra->sweep = sweep;
    extra->prevPos = actor->pos;
    extra->moveDir = sweep->anchor;
    sweep->speed = sweep->speed * meter->power;
    SimulateSweepPath(sweep, 1);
}
/**
 * @note Address: 0x8002226C
 * @note Size: 0xFC
 * @note Match: 100%
 *
 * Starts a sweep for `actor` with the record `sweep` (kept at
 * extraData+0x110): clears extraData+0x44, sets +0x45 to a random bit, keeps
 * the actor's position at +0xEC and the sweep's direction (`anchor`) at
 * +0xF8, scales the sweep's speed by the float at +8 of `power`, creates the
 * path array on first use, has SimulateProjectileLanding and CollectSweepHits
 * collect the contacts, clears +0x7E, and finally scales the speed by 0.1.
 */
void StartWalkerSweep(Actor *actor, MotionSweep *sweep, ShotMeter *meter) {
    ModelExtraData *extra = actor->extraData;

    extra->bounceCount = 0;
    extra->bounceLimit = MTRandomSmall() & 1;
    extra->sweep = sweep;
    extra->prevPos = actor->pos;
    extra->moveDir = sweep->anchor;
    sweep->speed = sweep->speed * meter->power;
    SimulateSweepPath(sweep, 1);
    sweep->speed *= 0.1f;
}
/**
 * @note Address: 0x80022108
 * @note Size: 0x164
 * @note Match: 100%
 *
 * Resets the walker state at `actor->extraData` for a new launch: clears
 * +0x44, sets +0x45 to the preset's bounces plus a
 * random bit, keeps the actor's position at +0xEC and the sub-record's
 * position (+0x24) at +0xF8, then puts the actor's position in the sub-record
 * at +0x110 (+0x18), stores `speed`/`angle` in its +0x0/+0xC, clears +0x8C,
 * creates its element array (+0x78) on first use, has it reset by
 * SimulateProjectileLanding (and CollectSweepHits when that succeeds), clears
 * +0x7E, fires event 10 (9 when `flag` is set) on the actor, cancels pending
 * level event 9 and clears bit 0 of g_levelData's flags word (+0x4). Every
 * caller passes 0 for `flag`.
 */
void ResetWalkerForLaunch(Actor *actor, s32 flag, f32 speed, f32 angle) {
    ModelExtraData *extra = actor->extraData;
    MotionSweep *sweep = extra->sweep;

    extra->bounceCount = 0;
    extra->bounceLimit = extra->preset->bounces + (MTRandomSmall() & 1);
    extra->prevPos = actor->pos;
    extra->moveDir = sweep->anchor;
    sweep->origin = actor->pos;
    sweep->speed = speed;
    sweep->angle = angle;
    sweep->sideAccel = 0.0f;
    SimulateSweepPath(sweep, 0);
    SetMovementPose(actor, flag != 0 ? 9 : 10);
    CancelActiveItem(ITEM_SUPER_SPRING);
    g_levelData->flags &= ~LEVEL_FLAG_WHIFF;
}
/**
 * @note Address: 0x80021FE8
 * @note Size: 0x120
 * @note Match: 100%
 *
 * Starts a random lob for `actor`: `sweep` becomes the record at
 * extraData+0x110, extraData+0x44/+0x45 are cleared and the actor's position
 * is kept at +0xEC. The sweep's direction (`anchor`) is turned about the Y
 * axis by up to 22.5 degrees either way into extraData+0xF8, its angle is set
 * to a random one between 70 and 80 degrees down and its speed follows from a
 * random range of 1.5 to 2.5 through CalcProjectileSpeed (divisor
 * extraData+0x18). Then, as in ResetWalkerForLaunch, the path array is
 * created on first use, SimulateProjectileLanding and CollectSweepHits
 * collect the contacts and +0x7E is cleared.
 */
void StartRandomLob(Actor *actor, MotionSweep *sweep) {
    ModelExtraData *extra = actor->extraData;
    AlignedMtx44 rot;

    extra->bounceCount = 0;
    extra->bounceLimit = 0;
    extra->sweep = sweep;
    extra->prevPos = actor->pos;
    RotYToMtx44(rot.m, 3.1415927f * (45.0f * (MTRandomFloat() - 0.5f)) / 180.0f);
    RotatePoint(&extra->moveDir, &sweep->anchor, rot.m);
    sweep->angle = -(0.17453294f * MTRandomFloat() + 1.2217306f);
    sweep->speed = CalcProjectileSpeed(1.5f + MTRandomFloat(), sweep->angle, extra->scale);
    SimulateSweepPath(sweep, 0);
}
/* Builds in `frame` the actor's basis re-seated on the ground under it: the
 * cached ground record's normal, or else the nearest ground node's. Returns
 * 2 for the cached record, 1 for a ground node and 0 when there is no
 * ground (`frame` is then partly unset). */
static inline s32 GroundFrameUnder(Actor *actor, ModelExtraData *extra, Vec *frame) {
    if (extra->contact == NULL) {
        Plane *node = FindNearestNodeAndCacheResult(g_scene->octree, &actor->pos);

        if (node != NULL) {
            CrossVec(&node->normal, &actor->rot[2], &frame[0]);
            if (NormalizeVec3(&frame[0]) < 1e-07f) {
                CrossVec(&node->normal, &actor->rot[1], &frame[0]);
                NormalizeVec3(&frame[0]);
            }
            CrossVec(&frame[0], &node->normal, &frame[2]);
            NormalizeVec3(&frame[2]);
            frame[1] = node->normal;
            return 1;
        }
    } else {
        frame[1] = extra->contact->rot[1];
        CrossVec(&frame[1], &actor->rot[2], &frame[0]);
        if (NormalizeVec3(&frame[0]) < 1e-07f) {
            CrossVec(&frame[1], &actor->rot[1], &frame[0]);
            NormalizeVec3(&frame[0]);
        }
        CrossVec(&frame[0], &frame[1], &frame[2]);
        NormalizeVec3(&frame[2]);
        return 2;
    }
    return 0;
}

/**
 * @note Address: 0x80021B30
 * @note Size: 0x4B8
 * @note Match: 100%
 *
 * Starts an actor on a jump toward `target`. The actor's basis is re-seated
 * on the ground it stands on (the cached ground record, or the nearest node
 * when there is none) and written back only if there is ground at all. The
 * launch angle and speed then follow from the rise over the flat distance,
 * the way a ballistic arc reaches that point: when the flat distance is
 * negligible the angle is the straight-up constant, and a speed below the
 * floor is raised to it. Event 0x1F is fired last.
 */
void StartJumpToFly(Actor *actor, Actor *target) {
    ModelExtraData *extra = actor->extraData;
    MotionSweep *part;
    Vec diff;
    Vec frame[3];

    extra->supportNode = target;
    part = extra->sweep;
    SubVecXZ(&diff, &target->pos, &actor->pos);
    part->origin = actor->pos;
    frame[2] = diff;

    if (GroundFrameUnder(actor, extra, frame) != 0) {
        actor->rot[0] = frame[0];
        actor->rot[1] = frame[1];
        actor->rot[2] = frame[2];
    }

    {
        f32 flat = 9.81f * part->gravityScale;
        f32 rise = 0.1f + target->pos.y - actor->pos.y;
        f32 vy;

        if (rise < 0.5f) {
            rise = 0.5f;
        }
        vy = FastSqrt(2.0f * rise * flat);
        flat = NormalizeVec3Into(&part->anchor, &diff) / (2.0f * vy / flat);
        if (flat > 1e-07f) {
            part->angle = -Atan2Poly(vy, flat);
        } else {
            part->angle = -1.553343f;
            flat = 0.017455066f * vy;
        }
        part->speed = FastSqrt(vy * vy + flat * flat);
        if (part->speed < 1e-07f) {
            part->speed = 0.001f;
        }
    }
    part->sideAccel = 0.0f;
    extra->poseParam = 0.0f;
    extra->crouchDuration = 0.7f;
    extra->bounceCount = 0;
    extra->bounceLimit = 0;
    SetMovementPose(actor, MOVEMENT_POSE_JUMP_TO_FLY);
}
/**
 * @note Address: 0x80021A18
 * @note Size: 0x118
 * @note Match: 100%
 *
 * Sets up the walker sweep record at extraData+0x110 for a launch along
 * `dir`: clears its angle and +0x8C, stores the normalised direction in
 * `anchor` (and moveDir), the actor's position in `origin` (and prevPos) and
 * `speed`, clears bounceCount and sets bounceLimit to the preset's bounces plus a
 * random bit less one. When SimulateProjectileLanding accepts the sweep it
 * collects the contacts, rewinds pathCursor, fires event 13 on the actor
 * and returns 1; otherwise returns 0.
 */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed, f32 angle) {
    ModelExtraData *extra = actor->extraData;
    MotionSweep *sweep = extra->sweep;

    AimSweepFromActor(sweep, dir, actor);
    sweep->speed = speed;
    extra->moveDir = sweep->anchor;
    extra->bounceCount = 0;
    extra->bounceLimit = extra->preset->bounces + (MTRandomSmall() & 1) - 1;
    extra->prevPos = actor->pos;
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
        sweep->pathCursor = 0;
        SetMovementPose(actor, MOVEMENT_POSE_FLY_FALLING);
        return 1;
    }
    return 0;
}
/* Real 3-arg signature - a genuine hidden 3rd float argument
 * some earlier callers still miss. */

/* The active stocked item, or -1 while the level flags hold it back (0x08000000). */
static inline s32 GetActiveItem(u32 levelFlags) {
    return (levelFlags & LEVEL_FLAG_ITEM_HIDDEN) ? -1 : g_levelData->activeItem;
}

/**
 * @note Address: 0x80021620
 * @note Size: 0x3F8
 * @note Match: 100%
 *
 * Tries to bounce `actor` off the ground it just landed on; `surface` is
 * the surface state (only its upper byte is used). Returns 1 when it
 * starts a bounce, 0 otherwise.
 *
 * First resets the active player's colour to 3 (refreshing the texture
 * cache entry of the kind preset's colour). No bounce while level flag
 * 0x800 is set, while item 0xE is active, or once the bounce counter
 * (`bounceCount`) reaches `bounceLimit`. Surface states 0x200, 0x400, 0x500 and
 * 0x900 never bounce; 0x8000 sets level flag 0x20 instead; 0x800/0xA00
 * bounce only the first time, 0x300/0x700 only while item 0x10 is active,
 * and 0x100 counts two bounces.
 *
 * A bounce restarts the sweep from the actor's position with its speed
 * scaled by 0.9 (level flag 1), 0.8 (item 9) or 0.5, and simulates the
 * landing. When the arc lands, the bounce is rejected unless the path's
 * end and every contact with a node lacking flag 0x800 lie further away
 * in XZ than the frog kind's minimum bounce distance. An accepted bounce
 * plays SFX_LANDING_BOUNCE (SFX_LANDING_BOUNCE_WADSWORTH for frog kind 7).
 */
s32 TryLandingBounce(Actor *actor, ModelExtraData *obj, u16 surface) {
    MotionSweep *track;

    {
        PlayerState *ps = &g_levelData->playerStates[g_levelData->activePlayer];

        if (ps->nextEnergy != FROG_ENERGY_NORMAL) {
            struct PlayerKindPreset *preset;

            ps->preset.energy = FROG_ENERGY_NORMAL;

            preset = obj->preset;
            if (preset != NULL) {
                ParsedBlobHeader *ctx = obj->link;
                ShapeRecord **chain = ctx->recordTable;
                ShapeRecord *entry = chain[2];
                u16 texId = entry->firstPrimitive.textureId;
                DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, texId);

                if (slot != NULL && slot->itemCount != 0) {
                    u16 sum = preset->energy + obj->firstTexIndex;
                    DrawItemRecord *dst = slot->items;
                    dst->texIndex = sum;
                }
            }
        }
    }

    {
        u32 flags = g_levelData->flags;

        if (flags & LEVEL_FLAG_FORCE_ADVANCE) {
            return 0;
        }
        if (GetActiveItem(flags) == ITEM_DE_BOUNCER) {
            return 0;
        }
    }

    if (++obj->bounceCount < obj->bounceLimit) {
        track = obj->sweep;
        switch (surface & SURFACE_TYPE_MASK) {
        case SURFACE_BOUNCE_COUNTS_TWICE:
            if (++obj->bounceCount >= obj->bounceLimit) {
                return 0;
            }
            break;
        case SURFACE_NO_GROUND:
            g_levelData->flags |= LEVEL_FLAG_SHOT_LOST;
            return 0;
        case SURFACE_ROUGH_A00:
        case SURFACE_ROUGH_800:
            if (obj->bounceCount == 1) {
                break;
            }
            /* fallthrough */
        case SURFACE_ROUGH_200:
            return 0;
        case SURFACE_SLIDE_700:
        case SURFACE_SLIDE_300:
            if (GetActiveItem(g_levelData->flags) == ITEM_ROCK) {
                break;
            }
            /* fallthrough */
        case SURFACE_SLIDE_SLOPE:
        case SURFACE_SLIDE_400:
        case SURFACE_NO_BOUNCE_900:
            return 0;
        default:
            break;
        }

        track->origin = actor->pos;

        {
            u32 flags = g_levelData->flags;

            if (!(flags & 1)) {
                if (GetActiveItem(flags) == ITEM_SUPER_SPRING) {
                    track->speed *= 0.8f;
                } else {
                    track->speed *= 0.5f;
                }
            } else {
                track->speed *= 0.9f;
            }
        }

        track->pathCursor = 0;
        track->sideAccel = 0.0f;
        track->anchor = obj->moveDir;

        if (SimulateProjectileLanding(track, &track->landing, 0) != 0) {
            Vec *path = (Vec *) track->path->data;
            Vec delta;
            f32 dist;

            SubVecXZ(&delta, path + track->pathCount - 1, path);
            dist = ComputeXZDistance(&delta.x);
            if (dist <= g_frogKindMovementParams[obj->modelKind].minBounceDist) {
                return 0;
            }

            CollectSweepHits(track);

            {
                s32 i;

                for (i = 0; i < track->contactCount; i++) {
                    if (!(track->contacts[i].node->flags & ACTOR_FLAG_PLATFORM)) {
                        Vec contactDelta;

                        SubVecXZ(&contactDelta, path + track->contacts[i].key - 1, path);
                        dist = ComputeXZDistance(&contactDelta.x);
                        if (dist <= g_frogKindMovementParams[obj->modelKind].minBounceDist) {
                            return 0;
                        }
                    }
                }
            }
        }

        {
            s32 code = (obj->modelKind == 7) ? (s32) SFX_LANDING_BOUNCE_WADSWORTH : (s32) SFX_LANDING_BOUNCE;
            PlaySfxAtPositionB(code, &actor->pos, 100.0f);
        }

        return 1;
    }

    return 0;
}
/* Moves the actor `dist` along its row `axis`, settles it on the ground and
 * advances the path cursor to it. */
static inline void StepAlongPath(Actor *actor, s32 axis, f32 dist, ModelExtraData *extra) {
    ScaleAddVec(&actor->pos, &actor->rot[axis], dist, &actor->pos);
    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
    SeekNearestPathNode(extra->sweep, &actor->pos);
}

/**
 * @note Address: 0x80020F78
 * @note Size: 0x6A8
 * @note Match: 100%
 *
 * The trajectory-follow movement state used past frame 0xD8 (extra->animTime), the
 * sibling of UpdateStrikeTrajectoryMovementState without the entry sound. Past the threshold it
 * re-seeks the track cursor on the first frame, walks the track one step,
 * turns the heading onto the motion, hands off to event 0xC from 0x14D on,
 * and then lets the ground classifier (FindGroundHeightWithOctree) decide: result GROUND_HEIGHT_WALL starts
 * the landing event 0x17 at the classifier's hit position, any other
 * non-negative result lifts the actor to the height it found. Before the
 * threshold it blends the position along the basis vector and creeps the
 * cursor forward while the next node is closer. Both paths end in the shared
 * probe sweep.
 */
void UpdateLockedLaunchTrajectoryMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (extra->animTime >= 0xD8U) {
        if (extra->flags & MODEL_POSE_SET) {
            extra->flags &= ~MODEL_POSE_SET;
            SeekTrackCursorToActorHeight(actor, extra);
        }

        {
            s32 atEnd;
            Vec *node = AdvanceTrackCursor(actor, extra, dt, &atEnd);

            actor->pos = *node;
            AlignActorToMotion(actor, extra);
        }

        if (extra->animTime >= 0x14DU) {
            SetMovementPose(actor, MOVEMENT_POSE_FLY_RISING);
        }

        {
            f32 height;
            s32 result = FindGroundHeightWithOctree(actor, extra, &height, NULL);

            if (result == GROUND_HEIGHT_WALL) {
                extra->wallNormal = g_groundHitPlane->normal;
                extra->supportNode = NULL;
                SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
            } else if (result >= 0) {
                actor->pos.y = height + extra->rootPos.z;
            }
        }
    } else {
        StepAlongPath(actor, 2, extra->rootDelta.y, extra);
    }

    ProbeForWall(actor, extra);
}
/**
 * @note Address: 0x80020874
 * @note Size: 0x704
 * @note Match: 100%
 *
 * Sibling of UpdateBounceTrajectoryMovementState (same "follow a trajectory of waypoint nodes"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares its
 * exact collision-dispatch tail (the `obj->flags` bit-0x2000 gate,
 * midpoint+BuildNodeLocalToWorldMtx+RotatePoint dance, and
 * FindNodeHitBySweep/PushSweepEndOutOfNode dispatch) verbatim.
 *
 * Branches on `obj->animTime` (a frame/phase counter): below 0x50c, blends
 * the actor's own cached position with 2 weighted vectors
 * (`self->0x50.../0x5c...` scaled by `obj->rootDelta.y`/`obj->rootDelta.z`) via
 * RefineActorGroundY, then re-scans forward from the trajectory cursor for the
 * closest node (a bounded search) and advances the
 * cursor if it improved. At/above 0x50c: if flag bit 0x800 is set,
 * scans forward from the cursor for the last node whose Y is still
 * within `0.0f` of self's own Y (tracking the closest
 * non-qualifying one as a fallback), storing the result back as the
 * new cursor; then does the SAME "advance to the next trajectory node,
 * normalize the remaining delta, scale by `1.0f/dt`" step as
 * UpdateBounceTrajectoryMovementState's own trajectory-advance block. Also computes (via
 * GetAttachPointPositions/ComputeNormalizedDelta) a
 * rotation axis as the cross product of 2 opaque outputs, and if
 * its dot with the trajectory delta clears `1e-07f`, builds a
 * rotation matrix from that axis (AxisAngleToMtx44) and applies it to
 * `actor->rot` (TransformAndNormalizeVectors) - the purpose of this
 * cross-product/rotation step is unknown.
 *
 * Once `obj->animTime >= 0x50c` (the track-following branch) it also calls
 * `SetMovementPose(self, MOVEMENT_POSE_FLY_RISING)` past 0x580, then always
 * `FindGroundHeightWithOctree`: GROUND_HEIGHT_WALL copies `g_groundHitPlane->normal` into
 * `obj->wallNormal`, clears `obj->supportNode` and switches to pose 0x17; >= 0 sets
 * `actor->pos.y = localVec[0] + obj->rootPos.z`. Only below 0x50c does it blend
 * the root motion, RefineActorGroundY and search the trajectory array;
 * both then reach the shared sweep tail.
 */
void UpdateLaunchTrajectoryMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    /* RefineActorGroundY takes four arguments. */

    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (obj->animTime >= 0x50CU) {
        if (obj->flags & MODEL_POSE_SET) {
            obj->flags &= ~MODEL_POSE_SET;
            SeekTrackCursorToActorHeight(actor, obj);
        }

        {
            s32 atEnd;
            Vec *node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

            actor->pos = *node;

            AlignActorToTrackSegment(actor, obj);
        }

        {
            f32 height;
            s32 result;

            if (obj->animTime >= 0x580U) {
                SetMovementPose(actor, MOVEMENT_POSE_FLY_RISING);
            }
            result = FindGroundHeightWithOctree(actor, obj, &height, NULL);

            if (result == GROUND_HEIGHT_WALL) {
                obj->wallNormal = g_groundHitPlane->normal;
                obj->supportNode = 0;
                SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
            } else if (result >= 0) {
                actor->pos.y = height + obj->rootPos.z;
            }
        }
    } else {
        ScaleAddVec(&actor->pos, &actor->rot[2], obj->rootDelta.y, &actor->pos);
        StepAlongPath(actor, 1, obj->rootDelta.z, obj);
    }

    ProbeForWall(actor, obj);
}

/* Sets the marker sweep up for a lob from the actor along moveDir at the
 * fixed lob angle (-1.0471976, 60 degrees), `angle` adding to its range. */
static inline void AimLobMarker(MotionSweep *marker, f32 angle, ModelExtraData *obj, Actor *actor) {
    marker->speed = CalcProjectileSpeed(2.0f + angle, -1.0471976f, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
}

/* The shot is lost: the lava sparkles stop, the lost-shot flag is set, the
 * loss sound plays and the actor takes `pose`. */
static inline void LoseShot(Actor *actor, s32 pose) {
    g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
    g_levelData->flags |= LEVEL_FLAG_SHOT_LOST;
    PlaySfxAtPositionB(SFX_RIBBETOPIA_NO_GROUND_LAND, &actor->pos, 100.0f);
    SetMovementPose(actor, pose);
}

/**
 * @note Address: 0x80020134
 * @note Size: 0x740
 * @note Match: 100%
 *
 * One of a cluster of near-identical per-actor "follow a trajectory of
 * waypoint nodes" movement-state handlers occupying this whole
 * 0x800114F4-0x80021000 span (siblings include
 * UpdateYBlendMovementState, UpdateYWindowMovementState, UpdateSwingRotationMovementState, UpdateLaunchTrajectoryMovementState, etc - all share
 * the same FindFirstGroundHit "classify against a movement band" call, the
 * same `obj->probeOffset` BuildNodeLocalToWorldMtx+RotatePoint dance, and the
 * same FindNodeHitBySweep/PushSweepEndOutOfNode collision-dispatch tail). `actor` is the
 * actor being moved, `obj` a per-actor movement record (flags @0x0,
 * cached position @0x38/0x3c/0x40, trajectory cursor @0x7e, target anchor
 * @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-marker
 * list head @0x110), `dt` the frame delta time.
 *
 * Ticks the keyframe/anim clock (AdvanceAnimTimerAndEvaluate), then uses FindFirstGroundHit
 * twice to classify the actor's cached X position against the level's
 * current movement band; if either call rejects it (return 0, or the
 * band record's own node doesn't have flag bit 0x1000 set) or the
 * classified boundary is below the actor's cached Y, forwards entirely
 * to UpdateTrajectoryFallbackSearchMovementState instead. Otherwise walks `obj`'s own trajectory-node
 * array (via its `+0x78` track descriptor's count/array fields) one
 * step per call, using its own `+0x7e` cursor: at the last node, spawns
 * a fade-out "trail marker" record (SimulateProjectileLanding/CollectSweepHits, same
 * record shape as DrawChampionAimRibbon's own trail-ribbon spawn) and
 * signals a state advance; otherwise re-derives a "remaining distance"
 * unit vector (NormalizeVec3) and a `1.0f/dt`-scaled delta into
 * `obj->0xac/0xb0/0xb4`, then dispatches the corresponding collision
 * probe (FindNodeHitBySweep, with a second PushSweepEndOutOfNode refinement against any
 * hit node) that rotates `obj->probeOffset` into world space first.
 */
void UpdateBounceTrajectoryMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec delta;
    u8 st[0x40];
    GroundProbe probe;
    GroundProbe floorProbe;
    GroundProbe landingProbe;
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(actor, dt);

    probe.pos = actor->pos;
    band = FindFirstGroundHit(&probe);
    if (band != 0 && (probe.platformNode->flags & ACTOR_FLAG_PLATFORM_BOUNDED)) {
        bound = FloorBoundAt(&floorProbe, &actor->pos);

        if (bound >= actor->pos.y) {
            s32 atEnd;
            Vec *node;

            atEnd = AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);
            actor->pos = *node;

            if (atEnd) {
                /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, pose 0xE);
                 * earlier ones play the bounce sounds, start the sparkle trail and
                 * steer along the stick. Without a stick direction (and always after
                 * the fifth) the bounce turns a random amount, then the trail marker
                 * is launched from the landing height. */
                u8 counter = ++obj->lavaBounces;
                Mtx44 rotMtx;
                f32 angle;
                MotionSweep *marker;

                if (counter > 4U) {
                    LoseShot(actor, 0xE);
                } else {
                    Vec stickDir;

                    PlaySfxAtPositionB(SFX_LAVA_BOUNCE_EXTRA, &actor->pos, 100.0f);
                    PlaySfxAtPositionB(SFX_LAVA_BOUNCE, &actor->pos, 100.0f);
                    g_levelData->flags |= LEVEL_FLAG_LAVA_BOUNCE;
                    StartSmokePuffs(&actor->pos, (s32) actor, 9999.9f);

                    if (GetStickWorldDirection(&stickDir) != 0) {
                        obj->moveDir = stickDir;
                        goto steered;
                    }
                }
                RotYToMtx44(rotMtx, 1.5707964f * (MTRandomFloat() - 0.5f));
                RotatePoint(&obj->moveDir, &obj->moveDir, rotMtx);
steered:

                bound = FloorBoundAt(&landingProbe, &actor->pos);
                if (actor->pos.y < bound) {
                    actor->pos.y = bound;
                }

                angle = MTRandomFloat();
                marker = obj->sweep;
                marker->angle = -1.0471976f;
                AimLobMarker(marker, angle, obj, actor);

                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_BOUNCE);
                    StartCourseEvent(8, 0);
                    {
                        s32 idx = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;
                        if (idx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, idx, 7650.0f, 970.0f, 255.0f, 0.0f);
                        }
                    }
                }
            } else {
                ProbeForWall(actor, obj);
            }
            return;
        }
    }

    UpdateTrajectoryFallbackSearchMovementState(actor, obj, dt);
}
/**
 * @note Address: 0x8001FA6C
 * @note Size: 0x6C8
 * @note Match: 100%
 *
 * The trajectory-follow movement state used past frame 0xD8 (extra->animTime), the
 * sibling of UpdateLockedLaunchTrajectoryMovementState that plays one of two entry sounds (SFX_LANDING_BOUNCE/SFX_LANDING_BOUNCE_WADSWORTH,
 * by the movement kind in extra->modelKind). Past the threshold it re-seeks the
 * track cursor on the first frame, walks the track one step, turns the
 * heading onto the motion, hands off to event 0xC from 0xE9 on,
 * and then lets the ground classifier (FindGroundHeightWithOctree) decide: result GROUND_HEIGHT_WALL starts
 * the landing event 0x17 at the classifier's hit position, any other
 * non-negative result lifts the actor to the height it found. Before the
 * threshold it blends the position along the basis vector and creeps the
 * cursor forward while the next node is closer. Both paths end in the shared
 * probe sweep.
 */
void UpdateWhiffTrajectoryMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (extra->animTime >= 0xD8U) {
        if (extra->flags & MODEL_POSE_SET) {
            extra->flags &= ~MODEL_POSE_SET;
            SeekTrackCursorToActorHeight(actor, extra);

            PlaySfxAtPositionB((extra->modelKind == 7) + SFX_LANDING_BOUNCE, &actor->pos, 100.0f);
        }

        {
            s32 atEnd;
            Vec *node = AdvanceTrackCursor(actor, extra, dt, &atEnd);

            actor->pos = *node;
            AlignActorToMotion(actor, extra);
        }

        if (extra->animTime >= 0xE9U) {
            SetMovementPose(actor, MOVEMENT_POSE_FLY_RISING);
        }

        {
            f32 height;
            s32 result = FindGroundHeightWithOctree(actor, extra, &height, NULL);

            if (result == GROUND_HEIGHT_WALL) {
                extra->wallNormal = g_groundHitPlane->normal;
                extra->supportNode = NULL;
                SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
            } else if (result >= 0) {
                actor->pos.y = height + extra->rootPos.z;
            }
        }
    } else {
        StepAlongPath(actor, 2, extra->rootDelta.y, extra);
    }

    ProbeForWall(actor, extra);
}

/* AdvanceTrackCursor for callers that do not need to know whether the
 * cursor had already run off the end. */
static inline Vec *NextTrackNode(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 atEnd;

    return AdvanceTrackCursor(actor, obj, dt, &atEnd);
}

/* Probes straight down at `point`, offset by the actor's probe offset, onto `node`. */
static inline s32 ProbeDownOnto(Actor *node, Actor *actor, ModelExtraData *obj, Vec *point) {
    Vec probeOut, probePos;

    EnsureProbeOffset(actor, obj);
    AddVec(&probePos, &obj->probeOffset, point);
    return TestVerticalProbeVsActor(node, actor, &probePos, &probeOut, 1.0f) != 0;
}

/* Probes the point 0x18 steps ahead on the track's path (clamped to its end) and, if the actor
 * can stand on what is below it, stands it upright in pose 0xE. */
static inline void LandJumpOnPath(MotionSweep *track, u16 cursor, u16 count, Actor *hitNode, Actor *actor, ModelExtraData *obj) {
    IndexedElementArray *path = track->path;
    s32 idx = cursor + 0x18;
    Vec *candidate;
    s32 probeResult;

    if (idx >= (s32) count) {
        idx = count - 1;
    }
    candidate = GetIndexedElement(path, idx);

    probeResult = ProbeDownOnto(hitNode, actor, obj, candidate);

    if (probeResult != 0) {
        StandUpright(actor);
        SetMovementPose(actor, MOVEMENT_POSE_LAND_PROBED);
    }
}

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 * @note Match: 100%
 *
 * Movement state of a frog jumping to a fly (pose 0x1F, set by StartJumpToFly
 * once the fly has held the frog for a second; supportNode is the fly). Runs
 * on animIndex (+0xBC):
 * - 0: the crouch. Plays the anim until poseParam reaches crouchDuration (0.7f), then
 *   switches to the jump anim (0x17), sets the sweep's landing and the
 *   jump is under way.
 * - 5 or 23 (the jump): until animTime (+0xB8) reaches 0xE9 the jump plays on
 *   as in default below. After that the frog follows its sweep path,
 *   testing what it passes (FindNodeHitBySweep/DispatchActorHit); reaching
 *   the fly, or dropping below where it started with a fly still targeted,
 *   eats it: SFX_EAT_FLY, EatFly, one more fly in the save slot's +0x8E count
 *   (Bottle Cap #19, "Fly", at 50), and the frog falls on (pose 0xC rising,
 *   0xD falling). Missing it, it searches the path ahead for something to
 *   land on (TestPointVsActor/TestVerticalProbeVsActor) and re-levels.
 * - default: advances the anim and, from animTime 0xD8, moves the frog
 *   8 path points a frame along the sweep, turning it to face its motion.
 *
 * Leaving pose 0x1F without having eaten the fly releases it (ReleaseFly).
 */
void UpdateJumpToFlyMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Actor *cachedHit = obj->supportNode;
    Vec nodePos;
    Vec delta;

    obj->groundNode = 0;
    obj->contact = 0;
    {
        s32 flags = obj->flags;
        if (flags & 0x800) {
            obj->flags = flags & ~(MODEL_POSE_SET | MODEL_GROUND_TOUCHED);
        }
    }

    switch (obj->animIndex) {
    case 0:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        obj->poseParam = obj->poseParam + dt;
        if (obj->poseParam >= obj->crouchDuration) {
            MotionSweep *marker;

            SwitchAnimChannel(actor, 0x17);
            obj->flags &= ~(MODEL_LANDED | MODEL_FALLING);

            marker = obj->sweep;
            {
                obj->moveDir = marker->anchor;

                if (SimulateProjectileLanding(marker, &marker->landing, 0) == 0) {
                    SwitchAnimChannel(actor, 4);
                } else {
                    CollectSweepHits(marker);
                }
            }
            marker->pathCursor = 0;
            obj->flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        }
        break;

    case 5:
    case 23:
        if (obj->animTime >= 0xE9U) {
            Vec *node;
            Actor *hitNode;

            AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);

            nodePos = *node;
            actor->pos = nodePos;

            hitNode = SweepProbeAt(actor, obj, &nodePos);
            if (hitNode != NULL) {
                if (!IsStoppedPose(obj) && hitNode == obj->supportNode
                    && hitNode->type == ACTOR_TYPE_ANIM_BLEND
                    && hitNode->subtype == ACTOR_CODE_FLY) {
finish_hit_reaction:
                    PlaySfxAtPositionB(SFX_EAT_FLY, &hitNode->pos, 100.0f);
                    EatFly(hitNode);
                    if (g_currentSaveSlot->fliesEaten < 0x32U) {
                        g_currentSaveSlot->fliesEaten++;
                        if (g_currentSaveSlot->fliesEaten >= 0x32U) {
                            UnlockBottleCap(BOTTLE_CAP_FLY);
                        }
                    }
                    obj->supportNode = NULL;
                    if (actor->pos.y > obj->prevPos.y) {
                        obj->flags |= MODEL_RISING;
                        obj->pose = MOVEMENT_POSE_FLY_RISING;
                    } else {
                        obj->flags |= MODEL_FALLING;
                        obj->pose = MOVEMENT_POSE_FLY_FALLING;
                    }
                    obj->flags |= MODEL_GROUND_TOUCHED;
                    obj->animIndex = 5;
                }
            } else {
                hitNode = FindSolidNodeAlongPathAhead(actor, obj, 0x18);

                if (hitNode != NULL) {
                    if (hitNode != obj->supportNode && (hitNode->flags & ACTOR_FLAG_STEPPABLE)) {
                        MotionSweep *track = obj->sweep;
                        u16 cursor = track->pathCursor;
                        u16 count = track->pathCount;
                        LandJumpOnPath(track, cursor, count, hitNode, actor, obj);
                    }
                } else {
                    AlignActorToMotion(actor, obj);

                    if (nodePos.y < obj->prevPos.y) {
                        hitNode = obj->supportNode;
                        if (hitNode != NULL) {
                            goto finish_hit_reaction;
                        }
                    }
                }
            }
            break;
        }
        /* Before frame 0xE9 the jump animation advances. Other indexes do
         * nothing here. */
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (obj->animTime >= 0xD8U) {
            Vec *node;

            obj->flags |= MODEL_ANIM_HOLD;
            node = NextTrackNode(actor, obj, dt);

            nodePos = *node;
            actor->pos = nodePos;

            AlignActorToMotion(actor, obj);
        }
        break;
    }

    if (obj->pose != MOVEMENT_POSE_JUMP_TO_FLY && !(obj->flags & MODEL_GROUND_TOUCHED)
        && cachedHit != NULL
        && (s32) cachedHit->type == ACTOR_TYPE_ANIM_BLEND
        && cachedHit->subtype == ACTOR_CODE_FLY) {
        ReleaseFly(cachedHit);
    }
}
/* Stands the actor upright and puts it in movement pose `pose`. */
static inline void StandUprightInPose(Actor *actor, s32 pose) {
    StandUpright(actor);
    SetMovementPose(actor, pose);
}

/* Puts the actor on the trajectory's point and stands it upright. */
static inline void SnapActorToTrajectory(Actor *actor, Vec *trajectoryPos) {
    actor->pos = *trajectoryPos;
    StandUpright(actor);
}

/**
 * @note Address: 0x8001E15C
 * @note Size: 0xDC4
 * @note Match: 100%
 *
 * Third and largest of this cluster's ground/ledge-probe state
 * handlers. Shares the trajectory-node walk with UpdateTrajectoryGroundNormalMovementState (same
 * `+0x110` track descriptor), but on reaching the LAST node instead
 * commits the position directly, re-derives the actor's own lean/normal
 * fields via CrossVec blended against `g_unitAxes`'s own row 1, and
 * returns a state-transition event (0xF). Otherwise ticks a marker
 * record (GetAttachPointPositions/ComputeNormalizedDelta), optionally re-orients the actor via
 * AxisAngleToMtx44/TransformAndNormalizeVectors when the delta to the
 * marker exceeds a threshold, dispatches on FindGroundHeight's own result,
 * then runs the same BuildNodeLocalToWorldMtx/RotatePoint +
 * FindNodeHitBySweep/PushSweepEndOutOfNode collision-probe dance as this cluster's other
 * members before falling back to a `GetIndexedElement` search
 * over nearby track nodes (via TestPointVsActor then
 * TestVerticalProbeVsActor) and finally the ground/ledge search
 * helpers (CollectLeavesInBox/FindNearestFaceInLeaves) as a last resort.
 */
void UpdateTrajectoryFallbackSearchMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 atEnd;
    Vec *node;
    Vec trajectoryPos;
    Vec start;
    Vec delta;

    obj->supportNode = obj->contact = obj->groundNode = NULL;
    atEnd = AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);

    trajectoryPos = *node;

    if (atEnd) {
        SnapActorToTrajectory(actor, &trajectoryPos);
        SetMovementPose(actor, MOVEMENT_POSE_LAND_PATH_END);
        return;
    }

    {
        s32 flags = obj->flags;
        if (flags & 4) {
            MotionSweep *track = obj->sweep;
            if (track->pathCursor >= track->apexStep) {
                obj->flags = (flags & ~MODEL_RISING) | MODEL_FALLING;
                obj->pose = MOVEMENT_POSE_FLY_FALLING;
            }
        }
    }

    actor->pos = trajectoryPos;

    AlignActorToMotion(actor, obj);

    {
        s32 code = FindGroundHeight(actor, obj, 0);
        switch (code) {
        case GROUND_HEIGHT_OCTREE:
        case GROUND_HEIGHT_FLOOR:
        case GROUND_HEIGHT_STEPPABLE_NODE:
            SetMovementPose(actor, MOVEMENT_POSE_LAND_PATH_END); return;
        case GROUND_HEIGHT_BOUNDED_PLATFORM:
            if (obj->animIndex == 0x14) {
                SetMovementPose(actor, MOVEMENT_POSE_DESCEND_WINDOW);
                return;
            }
            /* fallthrough */
        case GROUND_HEIGHT_PLATFORM:
            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_BLEND); return;
        default:
        case GROUND_HEIGHT_NONE: {
            Actor *hitNode = SweepProbeAt(actor, obj, &actor->pos);

            if (hitNode != NULL) {
                if (IsStoppedPose(obj)) {
                    return;
                }
                if (ACTOR_IS_WALL(hitNode->flags)) {
                    /* StopAgainstWall, with trajectoryPos as the sweep end. */
                    obj->supportNode = hitNode;
                    EnsureProbeOffset(actor, obj);
                    AddVec(&trajectoryPos, &obj->probeOffset, &actor->pos);
                    AddVec(&start, &obj->prevPos, &obj->probeOffset);
                    if (PushSweepEndOutOfNode(hitNode, actor, &start, &trajectoryPos, obj->collisionRadius) != 0) {
                        SubVec(&actor->pos, &trajectoryPos, &obj->probeOffset);
                    }
                    SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                    return;
                }
            } else {
                hitNode = FindSolidNodeAlongPathAhead(actor, obj, 0x18);
                if (hitNode != NULL) {
                    obj->supportNode = hitNode;

                    if (((Actor *) hitNode)->flags & ACTOR_FLAG_STEPPABLE) {
                        MotionSweep *track = obj->sweep;
                        u16 cursor = track->pathCursor;
                        u16 count = track->pathCount;
                        IndexedElementArray *path = track->path;
                        s32 idx = cursor + 0x18;
                        Vec *candidate;
                        s32 probeResult;

                        if (idx >= (s32) count) {
                            idx = count - 1;
                        }
                        candidate = GetIndexedElement(path, idx);

                        probeResult = ProbeDownOnto(hitNode, actor, obj, candidate);

                        if (probeResult != 0) {
                            StandUprightInPose(actor, MOVEMENT_POSE_LAND_PROBED);
                            return;
                        }

                        switch (ProbePathGroundAhead(actor, obj, 0x18, &trajectoryPos, 0)) {
                        case 2:
                            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                            break;
                        }
                        return;
                    }

                    if (ACTOR_IS_PROBED_SOLID(((Actor *) hitNode)->flags)) {
                        switch (ProbePathGroundAhead(actor, obj, 0x18, &trajectoryPos, 0)) {
                        case 1:
                            SetMovementPose(actor, MOVEMENT_POSE_LAND_PROBED);
                            break;
                        case 2:
                            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                            break;
                        }
                    }
                    return;
                }
            }

            switch (ProbePathGroundAhead(actor, obj, 0x18, &trajectoryPos, 0)) {
            case 2:
            event_10:
                SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                return;
            case 3: {
                OctreeNode *list;
                Plane *found;
                OctreeRoot *actorNode;
                f32 best;

                Vec *probe = &trajectoryPos;

                if (GroundHeightAbove(probe, &best) && best < actor->pos.y) {
                    goto event_10;
                }

                actorNode = g_scene->octree;
                found = NULL;
                list = CollectLeavesInBox(actorNode, &actor->pos, &trajectoryPos);
                if (list != NULL) {
                    found = FindNearestFaceInLeaves(actorNode, list, &trajectoryPos, NULL);
                }

                if (found != NULL) {
                    if ((actorNode->cachedKind & SURFACE_TYPE_MASK) == SURFACE_B00) {
                        return;
                    }
                    if (found->normal.y < 0.25881904f) {
                        obj->wallNormal = found->normal;
                        obj->supportNode = NULL;
                        SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                        return;
                    }
                }
            }
            /* fallthrough */
            case 1: {
                StandUprightInPose(actor, MOVEMENT_POSE_LAND_PROBED);
                break;
            }
            case 0:
                break;
            }
        }
        }
    }
}
/* Drops the walker's movement input: no acceleration, no walk request. */
static inline void ClearMoveInput(ModelExtraData *extra) {
    extra->moveAccel.x = 0.0f;
    extra->moveAccel.y = 0.0f;
    extra->walkRequest = 0.0f;
}

/* ClearMoveInput, but leaving gravity: the input accelerates `extra` down
 * by -9.81 times its scale. */
static inline void ClearMoveInputToGravity(ModelExtraData *extra) {
    extra->moveAccel.x = 0.0f;
    extra->moveAccel.y = -9.81f * extra->scale;
    extra->walkRequest = 0.0f;
}

/* Sends `actor` along its facing at `speed`, drops the move input and
 * switches to movement pose `pose`. */
static inline void MoveAlongFacingInPose(Actor *actor, ModelExtraData *extra, f32 speed, s32 pose) {
    ScaleVec(&extra->moveVelocity, &actor->rot[2], speed);
    ClearMoveInput(extra);
    SetMovementPose(actor, pose);
}

/* Sends `actor` along its facing at half the stored velocity's component
 * along the facing, then switches to movement pose `pose`.
 * Artificial: the extra inline level is kept for register allocation; the
 * other caller in UpdateTrajectoryGroundNormalMovementState calls
 * MoveAlongFacingInPose directly. */
static inline void MoveAlongHalfFacingVelocity(Actor *actor, ModelExtraData *extra, s32 pose) {
    MoveAlongFacingInPose(actor, extra, DotVec(&actor->rot[2], &extra->velocity) / 2.0f, pose);
}

/* dst = a x b, CrossVec's sequence.
 * Artificial: a copy of CrossVec that declares `az` first, kept for register
 * allocation (AlignActorToGroundNormal's last cross product). */
static inline void CrossVecAzFirst(register Vec *a, register Vec *b, register Vec *dst) {
    register f32 az;
    register f32 axy;
    register f32 bxy;
    register f32 bz;
    register f32 byx;

    asm {
        psq_l      bxy, 0(b), 0, 0
        lfs        az, 8(a)
        psq_l      axy, 0(a), 0, 0
        ps_merge10 byx, bxy, bxy
        lfs        bz, 8(b)
        ps_mul     az, bxy, az
        ps_muls0   bxy, bxy, axy
        ps_msub    az, axy, bz, az
        ps_msub    axy, axy, byx, bxy
        ps_merge11 bxy, az, az
        ps_merge01 axy, az, axy
        psq_st     bxy, 0(dst), 1, 0
        ps_neg     axy, axy
        psq_st     axy, 4(dst), 0, 0
    }
}

/* Finds the ground under the actor and, when it is a solid track, turns the actor's basis onto the
 * ground's normal; otherwise seats it on the ground by height. */
static inline void AlignActorToGroundNormal(ModelExtraData *extra, Actor *actor, Vec *normal) {
    void *hitTrack;

    extra->flags &= ~MODEL_CATAPULT_HIT;
    hitTrack = FindGroundUnderActor(actor, extra, &actor->pos, normal);

    if (hitTrack != NULL && (((Actor *) hitTrack)->flags & ACTOR_FLAG_TABLE_ENTRY)) {
        extra->groundNode = hitTrack;
        NormalizeVec3(normal);

        CrossVec(normal, &actor->rot[2], &actor->rot[0]);
        if (NormalizeVec3(&actor->rot[0]) < 1e-07f) {
            CrossVec(normal, &actor->rot[1], &actor->rot[0]);
            NormalizeVec3(&actor->rot[0]);
        }
        actor->rot[1] = *normal;
        CrossVecAzFirst(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
        NormalizeVec3(&actor->rot[2]);
    } else {
        SeatOnGround(actor, extra);
    }
}

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 * @note Match: 100%
 *
 * Second of this cluster's ground/ledge-probe state handlers, sharing
 * the same per-actor movement record as UpdateGroundLedgeProbeMovementState. Unlike that
 * sibling, this one drives its own trajectory-node walk directly (the same
 * `+0x110`-owned track descriptor as UpdateBounceTrajectoryMovementState's own trajectory
 * cluster) while `+0xB8` stays below 0x4A7, advancing the cursor each
 * tick and re-deriving the actor's own velocity/lean fields from the
 * delta to each node; once `+0xB8` reaches 0x4A7 it instead re-derives
 * the actor's cached ground-node normal (either from `+0x8`'s own cached
 * node or by re-querying FindNearestNodeAndCacheResult) via CrossVec.
 * At `+0xB8` >= 0x443 it also
 * clamps `+0x3c` to the trajectory node's own Y and runs the same
 * BuildNodeLocalToWorldMtx/RotatePoint + FindNodeHitBySweep collision-probe
 * dance as UpdateGroundLedgeProbeMovementState's own tail before
 * finally dispatching a `+0x114`-state-keyed marker/sound event and a
 * second state-transition event switch.
 */
void UpdateTrajectoryGroundNormalMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec probePos;
    Vec spos;
    Vec normal; /* FindGroundUnderActor's surface normal */
    s32 hasCode;

    {
        s32 flags = extra->flags;
        if (flags & 0x800) {
            extra->flags = flags & ~(MODEL_POSE_SET | MODEL_GROUND_TOUCHED);
            if (extra->lavaBounces <= 4U) {
                extra->lavaBounces = 0;
                g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
                StopSmokePuffs();
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (extra->animTime < 0x4A7U) {
        if (extra->contact == NULL) {
            s32 atEnd;
            Vec *node = AdvanceTrackCursor(actor, extra, dt, &atEnd);

            spos = *node;

            if (!atEnd) {
                Actor *hitNode = SweepProbeAt(actor, extra, &spos);

                if (hitNode != NULL) {
                    if (IsStoppedPose(extra)) {
                        return;
                    }
                    if (hitNode == extra->supportNode || (hitNode->flags & ACTOR_FLAG_STEPPABLE)) {
                        f32 combinedH = hitNode->extentMax.y + hitNode->pos.y;

                        EnsureProbeOffset(actor, extra);

                        /* Y-band check: the probe point's Y (probe offset
                         * plus node Y) must land within 0.25f of
                         * `combinedH`. */
                        AddVec(&probePos, &extra->probeOffset, &spos);
                        if (probePos.y >= (combinedH - 0.25f) && probePos.y < (combinedH + 0.25f)) {
                            extra->contact = hitNode;
                        }
                    } else if (ACTOR_IS_WALL(hitNode->flags)) {
                        extra->supportNode = hitNode;
                        SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                        return;
                    }
                }
            }

            actor->pos = spos;
        } else {
            spos = actor->pos;
        }

        FindGroundUnderActor(actor, extra, &spos, &normal);
        if (actor->pos.y < spos.y) {
            actor->pos.y = spos.y;
        }

        if (extra->animTime >= 0x443U) {
            SeatOnGround(actor, extra);
        }

        if (FindGroundHeight(actor, extra, 0) == GROUND_HEIGHT_OCTREE) {
            s32 sel;

            extra->surface = g_scene->octree->cachedKind;
            sel = extra->surface & SURFACE_TYPE_MASK;
            if (sel == SURFACE_SLIDE_300 || sel == SURFACE_SLIDE_700 || sel == SURFACE_SLIDE_400) {
                /* keep half the stored velocity's component along the facing (the s32 casts keep the ?: an int: enum operands compile differently) */
                MoveAlongFacingInPose(actor, extra, DotVec(&actor->rot[2], &extra->velocity) / 2.0f,
                                      (sel == SURFACE_SLIDE_300) ? (s32) MOVEMENT_POSE_SLIDE_GROUND_300 : ((sel == SURFACE_SLIDE_700) ? (s32) MOVEMENT_POSE_SLIDE_GROUND_700 : (s32) MOVEMENT_POSE_SLIDE_GROUND_400));
            }

            {
                s32 flags = extra->flags;
                if (!(flags & MODEL_GROUND_TOUCHED)) {
                    extra->flags = flags | MODEL_GROUND_TOUCHED;
                    PlaySfxAtPositionB((extra->modelKind == 7) ? (s32) SFX_GROUND_TOUCH_WADSWORTH : (s32) SFX_GROUND_TOUCH, &actor->pos, 100.0f);
                }
            }
        }
    } else {
        AlignActorToGroundNormal(extra, actor, &normal);

        if (extra->lavaBounces > 4U) {
            SetMovementPose(actor, MOVEMENT_POSE_LAVA_SINK);
            g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
            StopSmokePuffs();
            return;
        }

        {
            s32 hitEvent = TryLandingBounce(actor, extra, extra->surface);
            s32 sel = extra->surface & SURFACE_TYPE_MASK;
            s32 code = 0;

            switch (sel) {
            case SURFACE_BOUNCE_COUNTS_TWICE:
                code = 1;
                break;
            case SURFACE_NO_GROUND:
                if (GetCoursePlanetIndex() == PLANET_LAVATRON) {
                    code = -1;
                } else {
                    code = 2;
                }
                break;
            case SURFACE_ROUGH_A00:
            case SURFACE_ROUGH_800:
            case SURFACE_ROUGH_200:
                PlaySfxAtPositionB(SFX_LAND_ROUGH_GROUND, &actor->pos, 100.0f);
                /* fallthrough */
            case SURFACE_SLIDE_700:
            case SURFACE_NO_BOUNCE_900:
            case SURFACE_SLIDE_300:
            case SURFACE_SLIDE_SLOPE:
            case SURFACE_SLIDE_400:
                code = -1;
                break;
            }

            if (code == 0 && (s32) g_levelData->courseIndex == COURSE_TECHTRON_2) {
                PlaySfxAtPositionB(SFX_TECHTRON_LAND_COURSE_11, &actor->pos, 100.0f);
            } else {
                hasCode = code >= 0;
                if (hasCode) {
                    s32 table = g_landingSurfaceSfxIds[code][GetCoursePlanetIndex()];
                    if (table >= 0) {
                        PlaySfxAtPositionB(table, &actor->pos, 100.0f);
                    }
                }
            }

            if (hitEvent != 0) {
                SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
                if (extra->bounceCount == 1) {
                    StartDustCloud(actor, 0.2f);
                }
            } else {
                u16 surfaceState = extra->surface;
                s32 surface = surfaceState & 0xFF00;

                if (surface == SURFACE_SLIDE_SLOPE) {
                    ProjectToPlaneVec(&extra->moveVelocity, &extra->velocity, &g_scene->octree->cachedPlane.normal);
                    ClearMoveInput(extra);
                    SetMovementPose(actor, MOVEMENT_POSE_SLIDE_SLOPE);
                } else if (surface == SURFACE_SLIDE_300 || surface == SURFACE_SLIDE_700 || surface == SURFACE_SLIDE_400 || SURFACE_GRIP(surfaceState) < 0) {

                    MoveAlongHalfFacingVelocity(actor, extra, surface == SURFACE_SLIDE_300 ? MOVEMENT_POSE_SLIDE_GROUND_300 : surface == SURFACE_SLIDE_700 ? MOVEMENT_POSE_SLIDE_GROUND_700 : surface == SURFACE_SLIDE_400 ? MOVEMENT_POSE_SLIDE_GROUND_400 : MOVEMENT_POSE_SKID);
                } else {
                    AbandonGroundMovement(actor, extra);
                }

                if (surface == SURFACE_ROUGH_200 || surface == SURFACE_ROUGH_800) {
                    if (extra->pose == MOVEMENT_POSE_SKID) {
                        StartDustCloudAt(&actor->pos, actor, 9999.9f);
                    } else {
                        StartDustCloudAt(&actor->pos, actor, 0.5f);
                    }
                }
            }
        }
    }
}
/* Launches `actor` off the nearest steep face within half a unit of it, as
 * LaunchLedgeMarker does with no angle. Returns 1 once launched. */
static inline s32 LaunchOffNearbyLedge(Actor *actor, ModelExtraData *obj, void *actorNode, Vec *boxMin, Vec *boxMax) {
    OctreeNode *boxList = CollectLeavesInBox(actorNode, boxMin, boxMax);
    if (boxList != NULL) {
        f32 ledgeDist;
        Plane *ledge = FindNearestFaceInLeaves(actorNode, boxList, &actor->pos, &ledgeDist);
        /* Artificial: repeated NULL test, kept for the branch layout. */
        if (ledge != NULL)
        if (ledge != NULL
            && ledge->normal.y <= 0.70710677f
            && ledgeDist < 0.5f) {
            MotionSweep *marker;
            f32 speed;

            obj->moveDir.x = ledge->normal.x;
            obj->moveDir.y = 0.0f;
            obj->moveDir.z = ledge->normal.z;
            NormalizeVec3(&obj->moveDir);

            speed = 0.5f * MTRandomFloat() + 0.5f;
            marker = obj->sweep;
            marker->angle = 0.0f;
            marker->speed = CalcProjectileSpeed(speed, 0.0f, obj->scale);
            marker->anchor = obj->moveDir;
            marker->origin = actor->pos;
            marker->sideAccel = 0.0f;
            if (TryCollectMotionSweep(marker)) {
                SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
                return 1;
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 * @note Match: 100%
 *
 * One of a cluster of "ground/ledge probe" per-actor movement-state
 * handlers sharing the same 0x120+-byte per-actor movement record as
 * UpdateBounceTrajectoryMovementState's own trajectory-follow sibling cluster (flags @0x0,
 * cached position @0x38/0x3c/0x40, direction @0x2c/0x30/0x34, target
 * anchor @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-
 * marker list head @0x110) - but this cluster ALSO probes the
 * FindNearestFaceInLeaves/CollectLeavesInBox/FindNearestNodeAndCacheResult/SpawnSfxEmitterActor ground/ledge search
 * helpers and drives its own state entirely through a 2-byte `+0x114`
 * field (high byte a state code compared against 0x200/0x300/0x400/
 * 0x700/0x800/0xA00/0xB00/0x8000, low byte a signed blend selector) plus
 * a `+0x120` "already spawned a marker" cache.
 *
 * `actor` is the actor, `extra` the movement record, `dt` the frame
 * delta time.
 *
 * Roughly: ticks the anim clock, projects a candidate probe point ahead
 * of the actor along the record's own direction vector, blends the
 * record's own direction with its accumulated "accel" field, re-scales
 * the direction by a state-dependent factor (byte-encoded in `+0x114`'s
 * low byte), then
 * asks FindNearestNodeAndCacheResult to find the nearest ground/ledge node to the probe
 * point. If nothing is found, forces state 0x8000 ("no ground"). If the
 * found node is a legitimate candidate (either an "in-air" state or a
 * shallow-enough slope), solves a plane equation for the actor's real Y
 * position there via RefineActorGroundY, updates `+0x114` from the ground
 * node's own cached kind, and - unless fully airborne (`+0x1C` set) -
 * either commits the new position directly or (when close enough to the
 * current position) blends a rotated "lean" direction and possibly spawns
 * a fade-out trail marker (same SimulateProjectileLanding/CollectSweepHits shape as
 * DrawChampionAimRibbon's own trail-ribbon spawn) before dispatching a state
 * transition event. Otherwise (no usable found node initially), builds
 * an AABB from the candidate probe box via CollectLeavesInBox/FindNearestFaceInLeaves to
 * look for a nearby ledge and, if close enough, spawns its own trail
 * marker directly. Both marker-spawn paths converge on the same
 * `+0x114`-keyed event-dispatch switch, then the same
 * BuildNodeLocalToWorldMtx/RotatePoint + FindNodeHitBySweep/PushSweepEndOutOfNode
 * collision-probe tail already established in UpdateBounceTrajectoryMovementState. Finally lazily
 * spawns a "type 0x14F" companion actor via SpawnSfxEmitterActor the first time
 * `+0x120` is still zero.
 *
 * The ledge search sits right after the drop test and is also entered
 * directly when the found node is too steep; the "no ground found" 0x8000
 * assignment is the else of the found test.
 */
void UpdateGroundLedgeProbeMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    f32 scale;
    Vec boxMax;
    Vec boxMin;
    Vec proj;
    Vec spProbe; /* candidate probe position, projected ahead along obj's own direction */
    Plane *found; /* FindNearestNodeAndCacheResult's own result: the ground plane under the probe */

    {
        s32 flags = extra->flags;
        if (flags & 0x800) {
            extra->flags = flags & ~0x800;
        }
    }
    extra->groundNode = NULL;
    AdvanceAnimTimerAndEvaluate(actor, dt);

    scale = 2.0f * dt;
    ScaleAddVec(&spProbe, &extra->moveVelocity, scale, &actor->pos);

    scale = scale / extra->scale;
    ScaleAddVec(&extra->moveVelocity, &extra->moveAccel, scale, &extra->moveVelocity);

    switch (extra->surface & SURFACE_TYPE_MASK) {
    case SURFACE_ROUGH_200:
    case SURFACE_ROUGH_800:
    case SURFACE_ROUGH_A00:
        scale = 0.2f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.8f;
        break;
    default:
        scale = 0.1f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.9f;
        break;
    }
    ScaleVec(&extra->moveVelocity, &extra->moveVelocity, scale);

    found = FindNearestNodeAndCacheResult(g_scene->octree, &spProbe);
    ClearMoveInput(extra);

    if (found != NULL) {
        if (((extra->surface & SURFACE_TYPE_MASK) != SURFACE_B00) && (found->normal.y < 0.17364818f)) {
            goto ledge_search;
        }

        {
            f32 nx = found->normal.x;
            f32 ny = found->normal.y;
            f32 nz = found->normal.z;
            f32 nd = found->d;
            s32 band;

            spProbe.y = -(nd + ((nx * spProbe.x) + (nz * spProbe.z))) / ny;
            band = RefineActorGroundY(actor, extra, &spProbe, extra->rootPos.z);

            if (band == REFINE_GROUND_NODE_FOUND) {
                extra->surface = g_scene->octree->cachedKind;
            } else {
                extra->surface = 0;
            }

            if (extra->groundNode != NULL) {
                actor->pos = spProbe;
                AbandonGroundMovement(actor, extra);
                goto collision_tail;
            }

            if ((actor->pos.y - spProbe.y) > 0.5f) {
ledge_search:
                {
                    void *actorNode = g_scene->octree;

                    AddVec(&boxMin, &actor->pos, &actor->extentMin);
                    AddVec(&boxMax, &actor->pos, &actor->extentMax);

                    if (LaunchOffNearbyLedge(actor, extra, actorNode, &boxMin, &boxMax)) {
                        return;
                    }

                    JitterHeading(extra, 0.0f);

                    if (!LaunchLedgeMarker(actor, extra, -1.0471976f, 0.5f, 0.5f)) {
                        AbandonGroundMovement(actor, extra);
                    }
                    return;
                }
            }

            actor->pos = spProbe;

            if ((band & 4) && CommitSwingHitReaction(actor, extra, dt) > 0) {
                return;
            }

            actor->rot[1] = *(Vec *) found;

            /* Re-derive the tangent frame from the new ground normal. */
            CrossVec((Vec *) found, &actor->rot[2], &actor->rot[0]);
            NormalizeVec3(&actor->rot[0]);
            CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
            NormalizeVec3(&actor->rot[2]);

            if (DotVec(&actor->rot[1], &g_unitAxes[1]) <= 0.8944272f) {
                s32 sel = extra->surface & SURFACE_TYPE_MASK;

                if (sel == SURFACE_ROUGH_200 || sel == SURFACE_ROUGH_800 || sel == SURFACE_ROUGH_A00) {
                    scale = 0.8f * (-9.81f * extra->scale);
                } else {
                    scale = -9.81f * extra->scale;
                }

                spProbe.y = scale;
                spProbe.x = 0.0f;
                spProbe.z = 0.0f;
                /* `proj` is never read back. */
                RejectVecScaleNz(&extra->moveAccel, &proj, &spProbe, &actor->rot[1]);
            }

            {
                Vec dir;

                SubVecXZ(&dir, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&dir) > 1e-07f) {
                    if (DotVec(&dir, &actor->rot[2]) < 0.0f && extra->rootDelta.y < 0.0f) {
                        extra->moveDir.x = -dir.x;
                        extra->moveDir.y = -dir.y;
                        extra->moveDir.z = -dir.z;
                    } else {
                        extra->moveDir = dir;
                    }
                }
            }
        }
    } else {
        extra->surface = SURFACE_NO_GROUND;
    }

    {
        s32 sel = extra->surface & SURFACE_TYPE_MASK;
        switch (sel) {
        case SURFACE_SLIDE_400:
            SetMovementPose(actor, MOVEMENT_POSE_SLIDE_GROUND_400);
            break;
        case SURFACE_SLIDE_300:
            SetMovementPose(actor, MOVEMENT_POSE_SLIDE_GROUND_300);
            break;
        case SURFACE_SLIDE_700:
            SetMovementPose(actor, MOVEMENT_POSE_SLIDE_GROUND_700);
            break;
        default: {
            f32 dirSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
            f32 velSq = DotVec(&extra->moveAccel, &extra->moveAccel);

            if ((velSq < 1e-07f && dirSq < 0.001f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
                AbandonGroundMovement(actor, extra);
            }
            if (IsDustCloudActive() != 0) {
                s32 sel2 = extra->surface & SURFACE_TYPE_MASK;
                if ((sel2 != SURFACE_ROUGH_200 && sel2 != SURFACE_ROUGH_800) || dirSq < 0.1f) {
                    StopDustCloud();
                }
            }
            break;
        }
        }
    }

collision_tail:
    /* Shared collision-dispatch tail, the same as
     * UpdateBounceTrajectoryMovementState's own copy. */
    {
        {
            Actor *hitNode = SweepProbeAt(actor, extra, &actor->pos);

            if (hitNode != NULL && !IsStoppedPose(extra) && ACTOR_IS_WALL(hitNode->flags)) {
                Vec start;
                Vec end;

                extra->supportNode = hitNode;
                EnsureProbeOffset(actor, extra);
                AddVec(&end, &extra->probeOffset, &actor->pos);
                AddVec(&start, &extra->prevPos, &extra->probeOffset);
                if (PushSweepEndOutOfNode(hitNode, actor, &start, &end, extra->collisionRadius) != 0) {
                    SubVec(&actor->pos, &end, &extra->probeOffset);
                }
            }

            if (hitNode != NULL) {
                if (!IsStoppedPose(extra) && ACTOR_IS_PROBED_SOLID(hitNode->flags)) {
                    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
                    SetMovementPose(actor, MOVEMENT_POSE_RESTING);
                }
            }
        }

        if (extra->sfxEmitter == NULL) {
            extra->sfxEmitter = SpawnSfxEmitterActor(SFX_MOVEMENT_LOOP, actor, 100.0f);
        }
    }

    return;
}
/**
 * @note Address: 0x8001C3B8
 * @note Size: 0x410
 * @note Match: 100%
 *
 * Moves an actor along its facing by the forward distance its animation's root
 * bone covered this frame (`rootDelta.y` scaled by `poseParam`) and settles it on
 * the ground: the point is probed (FindFirstGroundHit) and its height eased a
 * quarter of the way onto the floor under it (or the ceiling over it, or the
 * nearer of the two when both are found). On a surface steeper than
 * 0.9659258f the actor is also pushed down the slope by `dt` (a random way
 * when it is flat), and turns to face down it (the facing is mixed a quarter
 * of the way, the basis rebuilt around the surface normal). Returns 1 when it
 * is on such a slope, 0 otherwise.
 */
s32 StepRootMotionOnGround(Actor *actor, ModelExtraData *obj, f32 dt) {
    GroundProbe probe;
    Vec newPos;
    Vec normal;
    Vec slide;
    Vec facing;
    s32 onSlope = 0;
    s32 hit;

    if (fabsf(obj->rootDelta.y) > 1e-07f) {
        f32 travel = obj->rootDelta.y * obj->poseParam;

        ScaleAddVec(&newPos, &actor->rot[2], travel, &actor->pos);
    } else {
        newPos = actor->pos;
    }
    newPos.y = newPos.y - obj->rootPos.z;
    probe.pos = newPos;
    hit = FindFirstGroundHit(&probe);
    switch (hit) {
    case 1:
        if (newPos.y - probe.floorY > 1e-07f) {
            newPos.y = (probe.floorY - newPos.y) / 4.0f + newPos.y;
        }
        normal = probe.normal;
        break;
    case 2: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap > 1e-07f) {
            newPos.y += gap / 4.0f;
        }
        normal = probe.normal;
        break;
    }
    case 3: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap < 0.6f) {
            newPos.y = gap / 4.0f + newPos.y;
        } else {
            newPos.y = (probe.floorY - newPos.y) / 4.0f + newPos.y;
        }
        normal = probe.normal;
        break;
    }
    }
    if (hit != 0 && normal.y <= 0.9659258f) {
        slide.x = 0.0f;
        slide.y = -4.905f;
        slide.z = 0.0f;
        RejectVec(&slide, &facing, &slide, &normal);
        if (fabsf(slide.x) < 1e-07f && fabsf(slide.z) < 1e-07f) {
            slide.x = slide.y * MTRandomFloat();
            slide.z = slide.y * MTRandomFloat();
        }
        ScaleAddVec(&newPos, &slide, dt, &newPos);
        if (NormalizeVec3(&slide) > 1e-07f) {
            LerpVec3(&facing, &actor->rot[2], &slide, 0.25f);
            if (NormalizeVec3(&facing) > 1e-07f) {
                CrossVec(&normal, &facing, &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[0], &normal, &actor->rot[2]);
                NormalizeVec3(&actor->rot[2]);
                actor->rot[1] = normal;
            }
        }
        onSlope = 1;
    }
    actor->pos.x = newPos.x;
    actor->pos.y = newPos.y + obj->rootPos.z;
    actor->pos.z = newPos.z;
    return onSlope;
}

/* FloorBoundAt with its own scratch probe. */
static inline f32 FloorBoundUnder(Vec *pos) {
    GroundProbe probe;

    return FloorBoundAt(&probe, pos);
}

/* Spawns a spark on the floor under the middle of the actor's first shape
 * record, pushed halfway to its far end. */
static inline void SparkUnderShapeMidpoint(Actor *actor, ModelExtraData *obj) {
    ShapeRecord *p2;
    Vec mid;

    p2 = obj->link->recordTable[0];
    MidpointVec(&mid, &p2->min, &p2->max);
    mid.z = (mid.z + p2->max.z) / 2.0f;

    {
        Mtx44 mtx;
        BuildNodeLocalToWorldMtx(mtx, actor);
        TransformPoint(&mid, &mid, mtx);
    }

    mid.y = FloorBoundUnder(&mid);
    SpawnSpark(&mid.x);
}

/**
 * @note Address: 0x8001B718
 * @note Size: 0xCA0
 * @note Match: 100%
 *
 * Largest sibling of the actor movement/collision cluster filling this
 * whole 0x800114F4-0x80021000 span (UpdateBounceTrajectoryMovementState/UpdateLaunchTrajectoryMovementState/
 * UpdateSwingRotationMovementState/UpdateYWindowMovementState). Shares UpdateSwingRotationMovementState's own entry dispatch
 * shape (bit 0x80000000 forwards to UpdateSwingTrajectoryMovementState or UpdateSwingRotationMovementState; bit
 * 0x800 clears and re-derives a fixed local frame from `actor->rot[2]` via
 * a cross-product against `g_unitAxes`'s row, then tries
 * FindGroundReachFraction/FindSteppableNodeAhead against the shared `g_frogKindMovementParams` per-segment
 * table) and its own tail (fixed-axis cross-product/rotation, then the
 * standard collision-dispatch block).
 *
 * The middle section blends `self`'s cached Y toward `extra->rootPos.z` (a
 * target), scaled by `extra->rootDelta.y*extra->poseParam` when clamped by
 * `1e-07f`, classifies the blended position against the movement
 * band (FindFirstGroundHit) twice (once to decide whether to
 * spawn a trail-marker record when the actor is moving the "wrong way"
 * relative to `extra->rootDelta.z`'s sign, like UpdateBounceTrajectoryMovementState's own
 * spawn block; once more - only when NOT spawning - to nudge the
 * blended Y toward one of 3 band-boundary candidates before committing
 * it and calling StepRootMotionOnGround), then runs the same normalized-delta /
 * negate-if-wrong-way mirroring and swing-counter position-nudge blocks
 * as UpdateSwingRotationMovementState.
 */
void UpdateYBlendMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    GroundProbe hitProbe;
    GroundProbe probe;
    GroundProbe bandProbe;
    GroundProbe landingProbe;

    if (extra->flags & MODEL_ANIM_DONE) {
        extra->flags = (extra->flags & ~(MODEL_CATAPULT_HIT | MODEL_UNUSED_200 | MODEL_MARKER1_DONE)) | MODEL_MARKER4_DONE;
        g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
        StopSmokePuffs();
        if (extra->flags & MODEL_GROUND_AHEAD) {
            SetMovementPose(actor, MOVEMENT_POSE_SWING_HOP);
            UpdateSwingTrajectoryMovementState(actor, extra, dt);
            return;
        }
        SetMovementPose(actor, MOVEMENT_POSE_SWING_ROTATE);
        UpdateSwingRotationMovementState(actor, extra, dt);
        return;
    }

    if (extra->flags & MODEL_POSE_SET) {
        extra->flags &= ~(MODEL_POSE_SET | MODEL_GROUND_TOUCHED);
        NormalizeVec3Into(&actor->rot[2], &extra->moveDir);

        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        actor->rot[1] = g_unitAxes[1];

        if (FindGroundReachFraction(actor, extra, &extra->poseParam, g_frogKindMovementParams[extra->modelKind].pose17Reach) != 0 ||
            FindSteppableNodeAhead(actor, g_frogKindMovementParams[extra->modelKind].pose17Reach) != 0) {
            extra->flags |= MODEL_GROUND_AHEAD;
        }

        extra->sparkFrames = ((MTRandomSmall() & 3) + 3);
        if (!(extra->flags & MODEL_GROUND_TOUCHED)) {
            extra->flags |= MODEL_GROUND_TOUCHED;
            StartSparkleFlash(actor);
            PlaySfxAtPositionB(SFX_SPARKLE_FLASH, &actor->pos, 100.0f);
        }
    }

    AdvanceAnimTimerAndEvaluate(actor, dt);

    {
        Vec pos = actor->pos;

        pos.y -= extra->rootPos.z;
        if (fabsf(extra->rootDelta.y) > 1e-07f) {
            ScaleAddVec(&pos, &actor->rot[2], extra->rootDelta.y * extra->poseParam, &pos);
        }

        {
            f32 bound;
            f32 stepB;
            bound = FloorBoundAt(&probe, &pos);

            stepB = extra->rootDelta.z;
            if ((stepB > 0.0f && bound < pos.y) ||
                (stepB < 0.0f && bound > pos.y)) {
                if (!(extra->preset->abilityFlags & ABILITY_FLAG_LAVA_PROOF)) {
                    s32 zone;
                    if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
                        zone = -1;
                    } else {
                        zone = g_levelData->activeItem;
                    }

                    if (zone != ITEM_INSTA_ICE) {
                        s32 band2;

                        hitProbe.pos = actor->pos;
                        band2 = FindFirstGroundHit(&hitProbe);

                        if (band2 != 0 && (hitProbe.platformNode->flags & ACTOR_FLAG_PLATFORM_BOUNDED)) {
                            /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, pose 0xE);
                             * earlier ones play the bounce sounds, start the sparkle trail and
                             * steer along the stick. Without a stick direction (and always after
                             * the fifth) the bounce turns a random amount, then the trail marker
                             * is launched from the landing height.
                             * The spawn then returns, skipping the collision tail below for
                             * this frame. */
                            u8 counter = ++extra->lavaBounces;
                            Mtx44 rotMtx;
                            f32 bound;
                            f32 angle;
                            MotionSweep *marker;

                            if (counter > 4U) {
                                LoseShot(actor, 0xE);
                            } else {
                                Vec stickDir;

                                PlaySfxAtPositionB(SFX_LAVA_BOUNCE_EXTRA, &actor->pos, 100.0f);
                                PlaySfxAtPositionB(SFX_LAVA_BOUNCE, &actor->pos, 100.0f);
                                g_levelData->flags |= LEVEL_FLAG_LAVA_BOUNCE;
                                StartSmokePuffs(&actor->pos, (s32) actor, 9999.9f);

                                if (GetStickWorldDirection(&stickDir) != 0) {
                                    extra->moveDir = stickDir;
                                    goto steered;
                                }
                            }
                            RotYToMtx44(rotMtx, 1.5707964f * (MTRandomFloat() - 0.5f));
                            RotatePoint(&extra->moveDir, &extra->moveDir, rotMtx);
steered:

                            bound = FloorBoundAt(&landingProbe, &actor->pos);
                            if (actor->pos.y < bound) {
                                actor->pos.y = bound;
                            }

                            angle = MTRandomFloat();
                            marker = extra->sweep;
                            marker->angle = -1.0471976f;
                            AimLobMarker(marker, angle, extra, actor);

                            {
                                if (TryCollectMotionSweep(marker)) {
                                    SetMovementPose(actor, MOVEMENT_POSE_BOUNCE);
                                    StartCourseEvent(8, 0);
                                    {
                                        s32 idx = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;
                                        if (idx >= 0) {
                                            InitRumbleChannelPattern(g_padRumbleChannels, idx, 7650.0f, 970.0f, 255.0f, 0.0f);
                                        }
                                    }
                                }
                            }
                            return;
                        }
                    }
                }
            } else {
                ScaleAddVec(&pos, &actor->rot[1], stepB, &pos);
            }

            /* not spawning this frame - nudge the blended Y toward a
             * 2nd band-boundary classification before committing it */
            if (extra->animTime >= 0x31FU) {
                s32 band3;

                bandProbe.pos = pos;
                band3 = FindFirstGroundHit(&bandProbe);
                switch (band3) {
                case 1:
                    if ((pos.y - bandProbe.floorY) > 1e-07f) {
                        pos.y += (bandProbe.floorY - pos.y) / 4.0f;
                    }
                    break;
                case 2: {
                    f32 d = bandProbe.ceilY - pos.y;
                    if (d > 1e-07f) {
                        pos.y += d / 4.0f;
                    }
                    break;
                }
                case 3: {
                    f32 d = bandProbe.ceilY - pos.y;
                    if (d < 0.6f) {
                        pos.y += d / 4.0f;
                    } else {
                        pos.y += (bandProbe.floorY - pos.y) / 4.0f;
                    }
                    break;
                }
                }
            }

            pos.y += extra->rootPos.z;
            actor->pos = pos;

            {
                s32 stepped = StepRootMotionOnGround(actor, extra, dt);
                Vec delta;

                SubVecXZ(&delta, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&delta) > 1e-07f) {
                    f32 dot = DotVec(&delta, &actor->rot[2]);
                    if (dot < 0.0f && extra->rootDelta.y < 0.0f) {
                        extra->moveDir.x = -delta.x;
                        extra->moveDir.y = -delta.y;
                        extra->moveDir.z = -delta.z;
                    } else {
                        extra->moveDir = delta;
                    }
                }

                if (extra->sparkFrames != 0) {
                    extra->sparkFrames -= 1;
                    SparkUnderShapeMidpoint(actor, extra);
                }

                if (stepped == 0) {
                    TiltTowardUpright(actor);
                }
            }

            if (extra->animTime >= 0x3E7U) {
                if (extra->flags & MODEL_GROUND_AHEAD) {
                    SetMovementPose(actor, MOVEMENT_POSE_SWING_HOP_RISE);
                } else {
                    extra->animSpeed = 1.5f;
                }
            }

            ProbeForWall(actor, extra);
        }
    }
}
/**
 * @note Address: 0x8001AF10
 * @note Size: 0x808
 * @note Match: 100%
 *
 * Sibling of UpdateBounceTrajectoryMovementState/UpdateLaunchTrajectoryMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster) - shares UpdateSwingRotationMovementState's own delta-normalize/dot/
 * cross-product/tail-dispatch block verbatim (the `else` branch below),
 * and UpdateBounceTrajectoryMovementState's own trail-marker-spawn block verbatim (the `if`
 * branch), but gates between them on the ACTOR'S OWN cached Y position
 * vs a window (`actor->pos.y` vs `actor->pos.y+actor->extentMin.y`) rather than a
 * trajectory-array cursor - this variant has no trajectory array at all.
 *
 * On entry, if `obj->flags` bit 0x100000 is set, clears it and derives a
 * fixed local frame from `actor->rot[2]` (NormalizeVec3Into + a Gekko paired-
 * single cross-product against `g_unitAxes`'s row) into `self->0x44/
 * 0x48` and `self->0x50/0x54/0x58`. Ticks the anim clock, integrates
 * `self`'s own position by its cached velocity (`self->0xac...`
 * scaled by `dt`), then classifies the new Y against the movement band
 * (FindFirstGroundHit) to pick a boundary. If that boundary
 * exceeds `actor->pos.y+actor->extentMin.y`, spawns a fade-out trail-marker
 * record (same shape as UpdateBounceTrajectoryMovementState's own); otherwise
 * normalizes the self-to-obj delta, mirrors it (negated if pointing
 * the "wrong way") into `obj->0xf8...`, and runs the same fixed-axis
 * cross-product/rotation step as UpdateSwingRotationMovementState before falling into the
 * shared collision-dispatch tail (FindNodeHitBySweep/PushSweepEndOutOfNode).
 */
void UpdateYWindowMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~MODEL_POSE_SET;
        NormalizeVec3Into(&actor->rot[2], &obj->moveDir);

        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        actor->rot[1] = g_unitAxes[1];
    }

    AdvanceAnimTimerAndEvaluate(actor, dt);

    ScaleAddVec(&actor->pos, &obj->velocity, dt, &actor->pos);

    {
        f32 bound;
        GroundProbe probe;

        bound = FloorBoundAt(&probe, &actor->pos);

        if (bound > actor->pos.y + actor->extentMin.y) {
            /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, pose 0xE);
             * earlier ones play the bounce sounds, start the sparkle trail and
             * steer along the stick. Without a stick direction (and always after
             * the fifth) the bounce turns a random amount, then the trail marker
             * is launched from the landing height. */
            Mtx44 rotMtx;
            GroundProbe landingProbe;
            f32 bound;
            f32 angle;
            MotionSweep *marker;

            if (++obj->lavaBounces > 4U) {
                LoseShot(actor, 0xE);
            } else {
                Vec stickDir;

                PlaySfxAtPositionB(SFX_LAVA_BOUNCE_EXTRA, &actor->pos, 100.0f);
                PlaySfxAtPositionB(SFX_LAVA_BOUNCE, &actor->pos, 100.0f);
                g_levelData->flags |= LEVEL_FLAG_LAVA_BOUNCE;
                StartSmokePuffs(&actor->pos, (s32) actor, 9999.9f);

                if (GetStickWorldDirection(&stickDir) != 0) {
                    obj->moveDir = stickDir;
                    goto steered;
                }
            }
            RotYToMtx44(rotMtx, 1.5707964f * (MTRandomFloat() - 0.5f));
            RotatePoint(&obj->moveDir, &obj->moveDir, rotMtx);
steered:

            bound = FloorBoundAt(&landingProbe, &actor->pos);
            if (actor->pos.y < bound) {
                actor->pos.y = bound;
            }

            angle = MTRandomFloat();
            marker = obj->sweep;
            marker->angle = -1.0471976f;
            AimLobMarker(marker, angle, obj, actor);

            {
                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_BOUNCE);
                    StartCourseEvent(8, 0);
                    {
                        s32 idx = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;
                        if (idx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, idx, 7650.0f, 970.0f, 255.0f, 0.0f);
                        }
                    }
                }
            }
        } else {

            AimAlongMotion(actor, obj);

            TiltTowardUpright(actor);

            ProbeForWall(actor, obj);
        }
    }
}
/**
 * @note Address: 0x8001A7B8
 * @note Size: 0x758
 * @note Match: 100%
 *
 * Sibling of UpdateBounceTrajectoryMovementState/UpdateLaunchTrajectoryMovementState (same "actor movement/collision"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * Unlike the trajectory-follower siblings, this variant doesn't walk a
 * waypoint array: on entry, if `obj->flags` bit 0x80000000 is set,
 * forwards to UpdateSwingTrajectoryMovementState (bit 0x1000 also set) or fires a
 * PlaySfxAtPositionB event (SFX_WAYPOINT_EVENT/SFX_WAYPOINT_EVENT_DIPSY based on
 * `obj->modelKind==4`) and falls through. If bit 0x800 is set, clears it and
 * tries FindGroundReachFraction then FindSteppableNodeAhead (both passed a per-segment
 * threshold from the shared `g_frogKindMovementParams` table, indexed by
 * `obj->modelKind`), forwarding to UpdateSwingTrajectoryMovementState on success; otherwise resets
 * `obj->swingStage` (a sub-phase byte) and `obj->animSpeed` (from one of 2 level-
 * state-gated constants). Then ticks the anim clock and calls
 * StepRootMotionOnGround (its return latched for later), normalizes the
 * self-to-obj delta and mirrors it into `obj->0xf8.../0x100...`
 * (negated if it and `obj->rootDelta.y` both point the "wrong way" against
 * `self->0x5c...`, a fixed heading vector). Runs `obj->swingStage`'s own
 * 2-stage swing-duration state machine (gated by
 * `g_frogKindMovementParams[obj->modelKind].pose19SparkFrame/pose19SparkFrame2`), and while `obj->sparkFrames`'s swing
 * counter is running, applies a scaled position nudge (segment
 * midpoint blended via FindFirstGroundHit's band classification) then
 * SpawnSpark. If StepRootMotionOnGround returned 0, computes a fixed-axis
 * (`g_unitAxes` row) cross-product/rotation step identical in shape
 * to UpdateLaunchTrajectoryMovementState's own GetAttachPointPositions-derived one, applied to `actor->rot`
 * when the dot product clears `0.9961947f`.
 */
void UpdateSwingRotationMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 stepped;

    if (obj->flags & MODEL_ANIM_DONE) {
        if (obj->flags & MODEL_GROUND_AHEAD) {
            SetMovementPose(actor, MOVEMENT_POSE_SWING_HOP);
            UpdateSwingTrajectoryMovementState(actor, obj, dt);
            return;
        }
        SetMovementPose(actor, MOVEMENT_POSE_SWING_ROTATE);
        PlaySfxAtPositionB((obj->modelKind == 4) + SFX_WAYPOINT_EVENT, &actor->pos, 100.0f);
    }

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~MODEL_POSE_SET;

        if (FindGroundReachFraction(actor, obj, &obj->poseParam, g_frogKindMovementParams[obj->modelKind].pose19Reach) != 0) {
            obj->flags |= MODEL_GROUND_AHEAD;
            if (obj->poseParam < 0.5f) {
                SetMovementPose(actor, MOVEMENT_POSE_SWING_HOP);
                UpdateSwingTrajectoryMovementState(actor, obj, dt);
                return;
            }
        } else if (FindSteppableNodeAhead(actor, g_frogKindMovementParams[obj->modelKind].pose19Reach) != 0) {
            obj->flags |= MODEL_GROUND_AHEAD;
            SetMovementPose(actor, MOVEMENT_POSE_SWING_HOP);
            UpdateSwingTrajectoryMovementState(actor, obj, dt);
            return;
        }

        obj->swingStage = 0;
        if (g_levelData->courseIndex == COURSE_TECHTRON_4) {
            obj->animSpeed = 0.8f;
        } else {
            obj->animSpeed = 1.5f;
        }
    }

    AdvanceAnimTimerAndEvaluate(actor, dt);
    stepped = StepRootMotionOnGround(actor, obj, dt);

    {
        Vec delta;

        SubVecXZ(&delta, &actor->pos, &obj->prevPos);
        if (NormalizeVec3(&delta) > 1e-07f) {
            f32 dot = DotVec(&delta, &actor->rot[2]);
            if (dot < 0.0f && obj->rootDelta.y < 0.0f) {
                obj->moveDir.x = -delta.x;
                obj->moveDir.y = -delta.y;
                obj->moveDir.z = -delta.z;
            } else {
                obj->moveDir = delta;
            }
        }
    }

    {
        u8 stage = obj->swingStage;

        switch (stage) {
        case 0:
            if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].pose19SparkFrame) {
                obj->swingStage = stage + 1;
                obj->sparkFrames = ((MTRandomSmall() & 7) + 4);
            }
            break;
        case 1:
            if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].pose19SparkFrame2) {
                obj->swingStage = stage + 1;
                obj->sparkFrames += (MTRandomSmall() & 7) + 4;
            }
            break;
        }
    }

    if (obj->sparkFrames != 0) {
        obj->sparkFrames -= 1;
        SparkUnderShapeMidpoint(actor, obj);
    }

    if (stepped == 0) {
        TiltTowardUpright(actor);
    }

    ProbeForWall(actor, obj);
}

/* Launches the walker's motion sweep at `angle` over `radius`; nonzero when
 * the sweep found a landing. */
static inline s32 LaunchSwingSweep(Actor *actor, ModelExtraData *obj, f32 radius, f32 angle) {
    MotionSweep *marker = obj->sweep;

    marker->angle = angle;
    marker->speed = CalcProjectileSpeed(radius, angle, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
    return TryCollectMotionSweep(marker);
}

/**
 * @note Address: 0x800191D4
 * @note Size: 0x15E4
 * @note Match: 100%
 *
 * Movement state of a walker swinging along a trajectory. Anim 15 is the
 * swing itself: it runs the swing-duration sub-state machine (swingStage/sparkFrames,
 * as UpdateSwingRotationMovementState does), spawns sparks at the segment
 * midpoint while the counter runs, and at the end either launches the
 * walker along a new motion sweep or steps it by its root motion. Anim 5
 * follows the track cursor and, at the track's end, seats the walker on
 * the cached or nearest ground node and fires the event picked by the
 * marker's sound group. Both fall into the shared sweep-collision tail,
 * which probes the track position (`pos`, the same point the final
 * RefineActorGroundY uses) against the node hit.
 * The swing launches at -60 degrees on the courses from 0x18 on and on
 * course 0x12, at -45 degrees elsewhere.
 *
 * A swept node that is neither stepped onto nor a wall still lets the actor
 * follow the ground, as when nothing is hit; only a stopped pose skips that.
 * The spark comes from SparkUnderShapeMidpoint, as in the two swing
 * siblings.
 */
void UpdateSwingTrajectoryMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec pos;
    f32 along;
    f32 candidate;

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_POSE_SET | MODEL_MARKER4_DONE | MODEL_ABOVE_GROUND);
        obj->bounceLimit = 0;
        obj->swingStage = 0;
    }

    switch (obj->animIndex) {
    case 15: {
        AdvanceAnimTimerAndEvaluate(actor, dt);

        {
            u8 stage = obj->swingStage;

            if (stage == 0) {
                if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].pose20SparkFrame) {
                    obj->swingStage = stage + 1;
                    obj->sparkFrames = 3;
                }
            }
        }

        if (obj->sparkFrames != 0) {
            obj->sparkFrames -= 1;
            SparkUnderShapeMidpoint(actor, obj);
        }

        if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].pose20LaunchFrame) {
            f32 dur;

            if (obj->flags & MODEL_GROUND_AHEAD) {
                obj->flags &= ~MODEL_GROUND_AHEAD;
            }
            obj->flags |= MODEL_ANIM_HOLD;

            dur = IsSteepSwingCourse() ? -1.0471976f : -0.7853982f;

            {
                f32 launchRadius = 1.5f * g_frogKindMovementParams[obj->modelKind].pose19Reach;

                if (!LaunchSwingSweep(actor, obj, launchRadius, dur)) {
                    SwitchAnimChannel(actor, 4);
                } else {
                    SeekAnimChannel(actor, 5, 0x64);

                    {
                        Vec *node;
                        s32 atEnd;

                        node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

                        pos = *node;
                        actor->pos = pos;

                        AlignActorToTrackSegment(actor, obj);

                        PlaySfxAtPositionB(SFX_TRACK_ENTER, &actor->pos, 100.0f);
                    }
                }
            }
        } else {
            ScaleAddVec(&actor->pos, &actor->rot[1], obj->rootDelta.z, &actor->pos);
            if (fabsf(obj->rootDelta.y) > 1e-07f) {
                ScaleAddVec(&actor->pos, &actor->rot[2], obj->rootDelta.y, &actor->pos);
            }
            AimAlongMotion(actor, obj);
        }

        if (!(obj->flags & MODEL_ABOVE_GROUND)) {
            if (GroundHeightAbove(&actor->pos, &candidate) && actor->pos.y > candidate) {
                obj->flags |= MODEL_ABOVE_GROUND;
            }
        }

        ProbeForWall(actor, obj);
        return;
    }

    case 5: {
        Vec *node;
        s32 atEnd;

        node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

        pos = *node;
        actor->pos = pos;

        if (!(obj->flags & MODEL_ABOVE_GROUND)) {
            if (GroundHeightAbove(&actor->pos, &candidate) && actor->pos.y > candidate) {
                obj->flags |= MODEL_ABOVE_GROUND;
            }
        } else {
            if (GroundHeightAbove(&actor->pos, &candidate) && actor->pos.y < candidate) {
                CommitSwingHitReaction(actor, obj, dt);
                return;
            }
        }

        if (atEnd) {
            if (SeatOnGround(actor, obj) == 1) {
                obj->surface = g_scene->octree->cachedKind;
            }

            {
                s32 hi = obj->surface & SURFACE_TYPE_MASK;
                if (hi == SURFACE_SLIDE_SLOPE) {
                    Vec *groundNormal = &g_scene->octree->cachedPlane.normal;

                    /* slide the stored velocity along the ground plane */
                    ProjectToPlaneVec(&obj->moveVelocity, &obj->velocity, groundNormal);
                    ClearMoveInput(obj);
                    SetMovementPose(actor, MOVEMENT_POSE_SLIDE_SLOPE);
                    return;
                } else if (hi == SURFACE_SLIDE_300 || hi == SURFACE_SLIDE_700 || hi == SURFACE_SLIDE_400 || SURFACE_GRIP(obj->surface) < 0) {
                    /* keep half the stored velocity's component along the facing */
                    along = DotVec(&actor->rot[2], &obj->velocity) / 2.0f;
                    MoveAlongFacingInPose(actor, obj, along, hi == SURFACE_SLIDE_300 ? MOVEMENT_POSE_SLIDE_GROUND_300 : hi == SURFACE_SLIDE_700 ? MOVEMENT_POSE_SLIDE_GROUND_700 : hi == SURFACE_SLIDE_400 ? MOVEMENT_POSE_SLIDE_GROUND_400 : MOVEMENT_POSE_SKID);
                    return;
                } else {
                    AbandonGroundMovement(actor, obj);
                    return;
                }
            }
        }
        {
            Actor *hitNode = SweepProbeAt(actor, obj, &pos);

            if (hitNode != NULL) {
                u32 flags;

                if (IsStoppedPose(obj)) {
                    break;
                }
                flags = hitNode->flags;
                if (flags & ACTOR_FLAG_STEPPABLE) {
                    Vec out;

                    if (TestVerticalProbeVsActor(hitNode, actor, &pos, &out, 1.0f) != 0) {
                        f32 span = hitNode->extentMax.y + hitNode->pos.y;

                        if (pos.y >= span - 0.25f && pos.y < 0.25f + span) {
                            obj->contact = hitNode;
                            SeatOnGround(actor, obj);
                            AbandonGroundMovement(actor, obj);
                            return;
                        }
                    }
                } else if (ACTOR_IS_WALL(flags)) {
                    obj->supportNode = hitNode;
                    SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                    return;
                }
            }
            AlignActorToMotion(actor, obj);

            RefineActorGroundY(actor, obj, &pos, 0.0f);
            if (actor->pos.y < pos.y) {
                actor->pos.y = pos.y;
            }
        }
        break;
    }
    }
}
/**
 * @note Address: 0x80018EF0
 * @note Size: 0x2E4
 * @note Match: 100%
 *
 * The ball's state while it rolls along a surface that carries a texture
 * animation. On entry (flag 0x800) it settles onto the node it touches,
 * picks the course-mode sound state kept in the active player slot
 * (slot + 0x84, mirrored to slot + 0x7B once the sound plays) and points the
 * surface texture at the matching frame. Each frame it follows the ground
 * (RefineActorGroundY); when that finds nothing it launches the trail marker from the
 * actor's own record (event 0xD), and after the state timer (extra->poseParam)
 * passes 1.0f it hands off to event 4.
 */
void UpdateTexturedSurfaceRollMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    MotionSweep *marker;
    u32 flags = extra->flags;

    if (flags & 0x800) {
        PlayerState *slot;
        s32 courseMode;

        extra->flags = flags & ~0x800;

        {
            Actor *hit = extra->contact;

            if (hit != NULL && (s32) hit->type == ACTOR_TYPE_ANIM_BLEND) {
                DispatchActorHit(hit, actor, &actor->pos);
            }
        }

        slot = &g_levelData->playerStates[g_levelData->activePlayer];
        if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
            courseMode = -1;
        } else {
            courseMode = g_levelData->activeItem;
        }
        if (courseMode == ITEM_FROCKET) {
            slot->nextEnergy = FROG_ENERGY_DIZZY;
        }

        if (extra->modelKind == FROG_KIND_SCRAPPY) {
            PlayerKindPreset *owner;

            slot->preset.energy = FROG_ENERGY_NORMAL;
            slot->nextEnergy = FROG_ENERGY_NORMAL;
            owner = extra->preset;
            if (owner != NULL) {
                ApplyMovementTextureFrame(extra, owner);
            }
        } else if (slot->nextEnergy != slot->preset.energy) {
            PlayerKindPreset *owner;

            slot->preset.energy = slot->nextEnergy;
            PlaySfxAtPositionB((slot->nextEnergy <= FROG_ENERGY_NORMAL ? (s32) SFX_FROG_EAT_LOW_COLOR : (s32) SFX_FROG_EAT_HIGH_COLOR), &actor->pos, 100.0f);
            owner = extra->preset;
            if (owner != NULL) {
                ApplyMovementTextureFrame(extra, owner);
            }
        }
    }

    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z) == 0) {
        ModelExtraData *record = actor->extraData;

        marker = record->sweep;
        AimSweepFromActor(marker, &actor->rot[2], actor);
        marker->speed = 0.0f;
        record->moveDir = marker->anchor;
        record->bounceCount = 0;
        record->bounceLimit = record->preset->bounces + (MTRandomSmall() & 1) - 1;
        record->prevPos = actor->pos;

        if (SimulateProjectileLanding(marker, &marker->landing, 1) != 0) {
            CollectSweepHits(marker);
            marker->pathCursor = 0;
            SetMovementPose(actor, MOVEMENT_POSE_FLY_FALLING);
        }
    }

    extra->poseParam = extra->poseParam + dt;
    if (extra->poseParam >= 1.0f) {
        SetMovementPose(actor, MOVEMENT_POSE_RESTED);
    }
}

/* Lands the actor on `found` when the vertical probe from path point `pathPoint`
 * (plus the probe offset) hits it: `found` becomes the support node, the
 * contact is cleared, the actor stands upright and takes pose 0xE. */
static inline void LandIfProbeHits(Actor *actor, ModelExtraData *obj, Actor *found, Vec *pathPoint) {
    Vec out;
    Vec point;
    s32 probeResult;

    EnsureProbeOffset(actor, obj);
    AddVec(&point, &obj->probeOffset, pathPoint);

    probeResult = TestVerticalProbeVsActor(found, actor, &point, &out, 1.0f) != 0;
    if (probeResult != 0) {
        obj->supportNode = found;
        obj->contact = NULL;
        StandUpright(actor);
        SetMovementPose(actor, MOVEMENT_POSE_LAND_PROBED);
    }
}

/**
 * @note Address: 0x8001884C
 * @note Size: 0x6A4
 * @note Match: 100%
 *
 * The movement state that walks the trajectory towards its last node while
 * looking for a surface to land on. Each frame it steps the track cursor
 * (the shared helper), moves the actor onto the node and sweeps the probe box
 * (FindNodeHitBySweep); a hit on a steppable node ends the state with event 0x17.
 * Without a hit it looks ahead along the next eight track nodes for a node
 * whose box contains the point (TestPointVsActor). Finding one, it
 * checks the vertical probe on the node the cursor will reach next: when
 * that lands, the node becomes the contact and the actor's basis is turned
 * onto the world up axis (event 0xE); otherwise any node that is neither
 * kind 0xC nor kind 4 ends the state with event 0x17. With no node found at
 * all, a cursor that has run off the end falls back to AbandonGroundMovement.
 */
void UpdateTrajectoryLandingSearchMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    u32 flags = obj->flags;
    s32 atEnd;
    Vec *node;
    Vec pos;
    Vec delta;
    Actor *hitNode;
    IndexedElementArray *pathArray;

    if (flags & 0x800) {
        obj->flags = flags & ~(MODEL_CATAPULT_HIT | MODEL_POSE_SET);
    }

    atEnd = AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);
    pos = *node;
    actor->pos = pos;

    hitNode = SweepProbeAt(actor, obj, &pos);
    if (hitNode != NULL) {
        if (!IsStoppedPose(obj) && ACTOR_IS_PROBED_SOLID(hitNode->flags)) {
            obj->supportNode = hitNode;
            SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
        }
        return;
    }

    {
        Actor *found = FindSolidNodeAlongPathAhead(actor, obj, 8);

        if (found != NULL) {
            if (found->flags & ACTOR_FLAG_STEPPABLE) {
                u32 next = obj->sweep->pathCursor + 8;
                MotionSweep *track = obj->sweep;
                void *candidate;
                pathArray = track->path;

                if ((s32) next >= track->pathCount) {
                    next = track->pathCount - 1;
                }
                candidate = GetIndexedElement(pathArray, next);
                LandIfProbeHits(actor, obj, found, candidate);
            }

            {
                u8 kind = found->type;

                if (kind != 0xC && kind != 4) {
                    obj->supportNode = found;
                    SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                }
            }
            return;
        }
    }

    if (atEnd) {
        AbandonGroundMovement(actor, obj);
    }
}
/**
 * @note Address: 0x80018320
 * @note Size: 0x52C
 * @note Match: 100%
 *
 * Swing-trajectory cluster's shared "commit a hit reaction, maybe spawn a
 * swing-trail marker or hand off to UpdateSwingRotationMovementState"
 * helper (UpdateGroundLedgeProbeMovementState/
 * UpdateWallSplatMovementState/
 * UpdateSwingTrajectoryMovementState's caller). Runs
 * FindFirstGroundHit against `self`'s own
 * position to classify it against the level's lean-node graph; if bit
 * 0x2 isn't set in the result, does nothing further and returns 0.
 *
 * Otherwise turns the actor to face away from prevPos in the XZ plane,
 * upright, with rot[0] = up x forward. When it is too close to prevPos for
 * a heading it keeps its current forward (flipped in XZ for pose 0x17 with
 * flag 0x10) and squares up rot[0] and rot[2] against the Y axis instead.
 *
 * Then, if the hit node FindFirstGroundHit found has its own 0x1000 flag set
 * and the companion object's own linked node (`obj->preset`) doesn't
 * already have flag 0x2 set (and the level isn't in the final-hole
 * "sunk" dispatch state), either bumps the "no-progress" shot counter
 * (`obj->markerTime`) toward a give-up bailout (event 0xe, once it exceeds
 * 4) or fires 2 hazard marker callbacks plus a fade-out trail-marker
 * re-aim (`StartSmokePuffs`/`GetStickWorldDirection`, falling back to a fixed-angle
 * `RotYToMtx44`/`RotatePoint` re-aim when that fails) before
 * re-deriving a swing-duration bound (FindFirstGroundHit's 2nd, differently-
 * shaped call, same case-1/2/3/default bound select as
 * UpdateYWindowMovementState's own sibling block) and spawning
 * a splash/impact hit-reaction node into `obj->sweep` (CalcProjectileSpeed
 * duration, SimulateProjectileLanding probe, CollectSweepHits spawn, SetMovementPose event
 * 0xB, InitRumbleChannelPattern) - same shared shape as
 * UpdateGroundProbeMovementState's own sibling block. Returns 2.
 *
 * If that whole condition is false, instead fires event 0x13 and hands
 * off entirely to UpdateSwingRotationMovementState, returning 1.
 */
s32 CommitSwingHitReaction(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 flags;
    f32 markerAngle;
    GroundProbe probe;

    probe.pos = actor->pos;
    flags = FindFirstGroundHit(&probe);

    if (flags & 2) {
        {
            Vec delta;

            SubVecXZ(&delta, &actor->pos, &obj->prevPos);
            if (NormalizeVec3(&delta) >= 1e-07f) {
                actor->rot[2] = delta;
                actor->rot[1] = g_unitAxes[1];
                CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
            } else {
                if ((obj->pose == MOVEMENT_POSE_WALL_SPLAT) && (obj->flags & MODEL_GROUND_TOUCHED)) {
                    actor->rot[2].x = -actor->rot[2].x;
                    actor->rot[2].z = -actor->rot[2].z;
                }
                CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);

                actor->rot[1] = g_unitAxes[1];
                CrossVec(&actor->rot[0], &g_unitAxes[1], &actor->rot[2]);
                NormalizeVec3(&actor->rot[2]);
            }
        }

        if ((probe.platformNode->flags & ACTOR_FLAG_PLATFORM_BOUNDED) && !(obj->preset->abilityFlags & ABILITY_FLAG_LAVA_PROOF)) {
            if (GetActiveItem(g_levelData->flags) != ITEM_INSTA_ICE) {
                /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, pose 0xE);
                 * earlier ones play the bounce sounds, start the sparkle trail and
                 * steer along the stick. Without a stick direction (and always after
                 * the fifth) the bounce turns a random amount, then the trail marker
                 * is launched from the landing height. */
                Mtx44 mtx;
                GroundProbe landingProbe;
                f32 bound;
                f32 dur;
                MotionSweep *marker;

                if (++obj->lavaBounces > 4U) {
                    LoseShot(actor, 0xe);
                } else {
                    Vec aim;

                    PlaySfxAtPositionB(SFX_LAVA_BOUNCE_EXTRA, &actor->pos, 100.0f);
                    PlaySfxAtPositionB(SFX_LAVA_BOUNCE, &actor->pos, 100.0f);
                    g_levelData->flags |= LEVEL_FLAG_LAVA_BOUNCE;
                    StartSmokePuffs(&actor->pos, (s32) actor, 9999.9f);

                    if (GetStickWorldDirection(&aim) != 0) {
                        obj->moveDir = aim;
                        goto steered;
                    }
                }
                RotYToMtx44(mtx, 1.5707964f * (MTRandomFloat() - 0.5f));
                RotatePoint(&obj->moveDir, &obj->moveDir, mtx);
steered:
                bound = FloorBoundAt(&landingProbe, &actor->pos);
                if (actor->pos.y < bound) {
                    actor->pos.y = bound;
                }

                dur = MTRandomFloat();
                marker = obj->sweep;
                markerAngle = -1.0471976f;
                marker->angle = markerAngle;
                AimLobMarker(marker, dur, obj, actor);

                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_BOUNCE);
                    StartCourseEvent(8, 0);
                    {
                        s32 rumbleIdx = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;
                        if (rumbleIdx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, rumbleIdx, 7650.0f, 970.0f, 255.0f, 0.0f);
                        }
                    }
                }

                return 2;
            }
        }

        SetMovementPose(actor, MOVEMENT_POSE_SWING_ROTATE);
        UpdateSwingRotationMovementState(actor, obj, dt);
        return 1;
    }
    return 0;
}
/**
 * @note Address: 0x80016ADC
 * @note Size: 0x1844
 * @note Match: 100%
 *
 * The movement state of a frog splatting against a wall (the special case of the wall being the
 * hole's own edge is a success: AnnounceFrogIn). On its first frame
 * (flag 0x800) it zeroes the slide and walk velocities, sets gravity, and in
 * course mode 3 starts the frog-in camera. Once the animation has ended
 * (0x80000000) it copies the active view's camera into view 0 (mode 3),
 * seats the actor on the ground and ends: with no ground, or ground marked
 * 0x8000, it plays SFX_RIBBETOPIA_NO_GROUND_LAND once and takes pose 6, otherwise it abandons
 * ground movement.
 *
 * While none of flags 0x1A are set it follows the sweep path: the next path
 * point is pushed out of the floor while the path runs, and at its end the
 * frog-in is announced (sound, score, rumble). With a support node the probe
 * box is swept to the point, and a hit announces the frog-in and pushes the
 * point back out of the support node. Poses 7 and 8 end the state after a
 * sweep.
 *
 * Below frame 0x425 it moves along the root motion and sweeps the probe box.
 * Later, until it has landed, it launches a short hop away from its heading
 * once (the state abandons ground movement when the hop finds no landing),
 * follows that path with the same sweep and push-out, and at the end of the
 * path settles on the ground. Finally, until it has landed, FindGroundHeight
 * decides whether it rests on the ground (flag 2).
 */
void UpdateWallSplatMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_CATAPULT_HIT | MODEL_POSE_SET | MODEL_MARKER1_DONE | MODEL_ABOVE_GROUND | MODEL_LANDED);
        ClearMoveInputToGravity(obj);
        obj->moveVelocity.x = 0.0f;
        obj->moveVelocity.y = 0.0f;
        obj->moveVelocity.z = 0.0f;

        if (*(s8 *) g_levelData == 3) {
            StartHoleCompletionCamera(actor, obj);
        }
    }

    if (obj->flags & MODEL_ANIM_DONE) {

        if (*(s8 *) g_levelData == 3) {
            SceneView *src = g_scene->activeView;
            SceneView *dst = ActivateSceneView(g_scene, 0);

            dst->camera.eye = src->camera.eye;
            dst->camera.right = src->camera.right;
            dst->camera.up = src->camera.up;
            dst->camera.forward = src->camera.forward;
        }

        switch (SeatOnGround(actor, obj)) {
        case 1:
            obj->surface = g_scene->octree->cachedKind;
            if (obj->surface != SURFACE_NO_GROUND) {
                break;
            }
            /* fallthrough */
        case 0:
            if (!(g_levelData->flags & LEVEL_FLAG_SHOT_LOST)) {
                PlaySfxAtPositionB(SFX_RIBBETOPIA_NO_GROUND_LAND, &actor->pos, 100.0f);
                g_levelData->flags |= LEVEL_FLAG_SHOT_LOST;
            }
            SetMovementPose(actor, MOVEMENT_POSE_RESTING);
            return;
        case 2:
            break;
        }
        AbandonGroundMovement(actor, obj);
        return;
    }

    if (!(obj->flags & (MODEL_GROUND_TOUCHED | MODEL_ABOVE_GROUND | MODEL_LANDED))) {
        Vec end;
        Vec nodePos;
        Vec start;
        Vec *node;
        s32 atEnd;

        node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

        nodePos = *node;

        if (!atEnd) {
            void *tree = g_scene->octree;
            OctreeNode *list = CollectLeavesInBox(tree, &actor->pos, &nodePos);
            if (list != NULL) {
                f32 planeY;
                Plane *plane = FindNearestFaceInLeaves(tree, list, &nodePos, &planeY);

                if (plane != NULL && planeY < 0.0f) {
                    ScaleAddVec(&nodePos, &plane->normal, -planeY, &nodePos);
                }
            }
        } else if (obj->supportNode == NULL) {
            obj->flags |= MODEL_GROUND_TOUCHED;
            AnnounceFrogIn(actor);
            RumbleFrogIn();
            SweepProbeAt(actor, obj, &nodePos);
            if (IsStoppedPose(obj)) {
                actor->pos = nodePos;
                return;
            }
        }

        if (obj->supportNode != NULL) {
            if (SweepProbeAt(actor, obj, &nodePos) != NULL) {
                AnnounceFrogIn(actor);
                if (IsStoppedPose(obj)) {
                    actor->pos = nodePos;
                    return;
                }
                obj->flags |= MODEL_GROUND_TOUCHED;
                EnsureProbeOffset(actor, obj);
                AddVec(&end, &obj->probeOffset, &nodePos);
                AddVec(&start, &obj->prevPos, &obj->probeOffset);
                if (PushSweepEndOutOfNode(obj->supportNode, actor, &start, &end, obj->collisionRadius) != 0) {
                    SubVec(&nodePos, &end, &obj->probeOffset);
                }
                RumbleFrogIn();
            }
        }

        actor->pos = nodePos;
    }

    if (obj->animTime < 0x425U) {
        AdvanceAnimTimerAndEvaluate(actor, dt);

        if (!(obj->flags & MODEL_GROUND_TOUCHED)) {
            ScaleAddVec(&actor->pos, &actor->rot[2], obj->rootDelta.y, &actor->pos);
        }

        if (SweepProbeAt(actor, obj, &actor->pos) != NULL && IsStoppedPose(obj)) {
            return;
        }
    } else if (!(obj->flags & MODEL_LANDED)) {
        Vec pos;

        if (!(obj->flags & MODEL_ABOVE_GROUND)) {
            if (obj->supportNode == NULL || (obj->flags & MODEL_GROUND_TOUCHED)) {
                Vec nudge;
                f32 dot;

                {
                    Vec *tangent = &actor->rot[2];

                    if (fabsf(tangent->y) > 0.9396926f) {
                        tangent = &actor->rot[1];
                    }
                    dot = DotVec(&obj->moveDir, tangent);
                }
                if (dot < 0.0f) {
                    nudge.x = obj->moveDir.x;
                    nudge.y = 0.0f;
                    nudge.z = obj->moveDir.z;
                } else {
                    nudge.x = -obj->moveDir.x;
                    nudge.y = 0.0f;
                    nudge.z = -obj->moveDir.z;
                }

                if (!LaunchSweepFromActor(actor, obj, &nudge)) {
                    AbandonGroundMovement(actor, obj);
                    return;
                }
            }

            obj->flags |= MODEL_PIN_ROOT | MODEL_ABOVE_GROUND;
            obj->animTime = 0x53F;
        }

        {
            Vec *node;
            s32 atEnd;

            atEnd = AdvanceTrackCursorAt(actor, obj, dt, &node);

            pos = *node;

            if (!atEnd) {
                Actor *hitNode;

                if (obj->animTime < 0x960U) {
                    AdvanceAnimTimerAndEvaluate(actor, dt);
                    if (obj->animTime > 0x960U) {
                        obj->animTime = 0x960;
                    }
                }

                hitNode = SweepProbeAt(actor, obj, &pos);
                if (hitNode != NULL && IsStoppedPose(obj)) {
                    actor->pos = pos;
                    return;
                }
                if (hitNode != NULL) {
                    Vec end;
                    Vec start;

                    EnsureProbeOffset(actor, obj);
                    AddVec(&end, &obj->probeOffset, &pos);
                    AddVec(&start, &obj->prevPos, &obj->probeOffset);
                    if (PushSweepEndOutOfNode(hitNode, actor, &start, &end, obj->collisionRadius) != 0) {
                        SubVec(&pos, &end, &obj->probeOffset);
                    }
                }

                actor->pos = pos;
            } else {
                AdvanceAnimTimerAndEvaluate(actor, dt);
                SettleOnGround(actor, obj, dt);
            }
        }
    } else {
        AdvanceAnimTimerAndEvaluate(actor, dt);
        SettleOnGround(actor, obj, dt);
    }

    if (!(obj->flags & MODEL_LANDED)) {
        void *hitOut;
        s32 kind = FindGroundHeight(actor, obj, &hitOut);
        switch (kind) {
        case GROUND_HEIGHT_OCTREE:
            if (g_scene->octree->cachedPlane.normal.y >= 0.25881904f) {
                obj->flags |= MODEL_LANDED;
                return;
            }
            break;
        case GROUND_HEIGHT_STEPPABLE_NODE:
            obj->contact = hitOut;
            /* fallthrough */
        case GROUND_HEIGHT_FLOOR:
        case GROUND_HEIGHT_PLATFORM:
        case GROUND_HEIGHT_BOUNDED_PLATFORM:
            obj->flags |= MODEL_LANDED;
            break;
        default:
            break;
        }
    }
}
/**
 * @note Address: 0x80016468
 * @note Size: 0x674
 * @note Match: 100%
 *
 * The movement state that follows the trajectory while the frame counter
 * (obj->animTime) is past 0x1D2, a sibling of UpdateLaunchTrajectoryMovementState.
 * Past the threshold: on the first frame (flag 0x800) it re-seeks the track
 * cursor to the nearest node at or below the actor's height and plays the
 * entry sound for the current course mode; then it walks the track one step
 * with the shared cursor helper, turns the heading onto the segment it landed
 * on, and past 0x258 hands off to event 0xC. Before the threshold it blends
 * the position along the two basis vectors and creeps the cursor forward
 * while the next node is closer. Both paths end in the shared probe sweep.
 */
void UpdateStrikeTrajectoryMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {

    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (obj->animTime >= 0x1D2U) {
        if (obj->flags & MODEL_POSE_SET) {
            s32 modeFlags;
            s32 sfx;

            obj->flags &= ~MODEL_POSE_SET;
            SeekTrackCursorToActorHeight(actor, obj);

            modeFlags = g_levelData->flags;
            if (modeFlags & LEVEL_FLAG_WEAK_LAUNCH) {
                sfx = SFX_LAUNCHED_FROG_WEAK;
            } else {
                sfx = SFX_LAUNCHED_FROG_NORMAL;
                if (modeFlags & LEVEL_FLAG_PERFECT_LAUNCH) {
                    sfx = SFX_LAUNCHED_FROG_PERFECT;
                }
            }
            PlaySfxAtPositionB(sfx, &actor->pos, 100.0f);
        }

        {
            s32 atEnd;
            Vec *node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

            actor->pos = *node;
            AlignActorToMotion(actor, obj);
        }

        if (obj->animTime >= 0x258U) {
            SetMovementPose(actor, MOVEMENT_POSE_FLY_RISING);
        }
    } else {
        StepAlongPath(actor, 2, obj->rootDelta.y, obj);
    }

    ProbeForWall(actor, obj);
}

static inline void *GetExtraData(Actor *actor) {
    return actor->extraData;
}

/* Moves the actor along the summed scroll velocity and turns its basis onto that heading. */
static inline void CarryAndTurnAlongScroll(Actor *actor, Vec *total, f32 dt, s32 count, f32 *cosine, Vec *velocity, AlignedMtx44 *turn) {
    ScaleAddVec(&actor->pos, total, dt / count, &actor->pos);
    NormalizeVec3(total);
    *cosine = DotVec(&actor->rot[2], total);
    if (*cosine < 0.99939084f) {
        CrossVec(&actor->rot[2], total, velocity);
        NormalizeVec3(velocity);
        AxisAngleToMtx44(turn->m, velocity, ArcCosPoly(*cosine));
        TransformAndNormalizeVectors(turn->m, actor->rot, actor->rot, 3);
    }
}

/**
 * @note Address: 0x80015C70
 * @note Size: 0x7F8
 * @note Match: 100%
 *
 * A movement state for an actor standing on a conveyor belt (a texture-scrolling
 * surface): the belt carries it. The node it stands on (`groundNode`, found
 * again from its position when the probe misses it) is asked how fast its
 * surface moves under the actor (GetConveyorBeltVelocity), the actor's basis
 * turns onto the surface's normal and the same is done for the ground a tenth
 * ahead of the actor and a tenth behind it, along its aim. When any of them
 * is a conveyor belt the actor is moved by the mean of their velocities
 * and turned toward it, the aim follows how it has moved and, if it has no
 * sound yet, a looping one starts on the course's two scrolling planets.
 * With no such ground it is launched along its aim like a walker leaving the
 * ground (a random speed, its arc simulated and event 10 fired) and, if that
 * fails, put to the state that comes next with the sound released.
 */
void UpdateConveyorBeltMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Actor *ground = obj->groundNode;
    s32 count = 0;
    f32 cosine;
    Actor *holder;
    Vec total;
    Vec pos;
    Vec velocity;

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~MODEL_POSE_SET;
        obj->stateTime = 0.0f;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    total.x = 0.0f;
    total.y = 0.0f;
    total.z = 0.0f;
    if (ground != NULL) {
        AnimationNodeState *link;

        holder = ground->extraData;
        if (holder != NULL && holder->type == ACTOR_TYPE_ANIMATION && (link = holder->extraData)->kind == ANIMATION_KIND_CONVEYOR_BELT) {
            GroundProbe probe;
            s32 retried = 0;

            probe.node = ground;
            probe.pos = actor->pos;
            while (TRUE) {
                if (ProbeNodeGroundHeight(&probe) != 0) {
                    if (GetConveyorBeltVelocity(ground, link, &probe.local, probe.faceIndex, &velocity) != 0) {
                        AlignedMtx44 mtx;

                        BuildNodeLocalToWorldMtx(mtx.m, ground);
                        RotatePoint(&total, &velocity, mtx.m);
                        RotatePoint(&probe.normal, &probe.normal, mtx.m);
                        cosine = DotVec(&actor->rot[1], &probe.normal);
                        if (cosine < 0.99939084f) {
                            CrossVec(&actor->rot[1], &probe.normal, &velocity);
                            NormalizeVec3(&velocity);
                            AxisAngleToMtx44(mtx.m, &velocity, ArcCosPoly(cosine));
                            TransformAndNormalizeVectors(mtx.m, actor->rot, actor->rot, 3);
                        }
                        count = 1;
                    }
                    break;
                }
                if (retried != 0) {
                    break;
                }
                retried = 1;
                if (FindGroundHeightFromActorPos(actor, obj, &cosine, &ground) == GROUND_HEIGHT_FLOOR && (holder = GetExtraData(ground)) != NULL
                    && holder->type == ACTOR_TYPE_ANIMATION && ground != obj->groundNode && (link = holder->extraData)->kind == ANIMATION_KIND_CONVEYOR_BELT) {
                    obj->groundNode = ground;
                    continue;
                }
                obj->groundNode = NULL;
                break;
            }
        }
        if (SampleConveyorBelt(actor, obj, 0.1f, &velocity, &pos)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (SampleConveyorBelt(actor, obj, -0.1f, &velocity, &pos)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (count > 0) {
            AlignedMtx44 turn;

            CarryAndTurnAlongScroll(actor, &total, dt, count, &cosine, &velocity, &turn);
            AimAlongMotion(actor, obj);
            RefineActorGroundY(actor, obj, &actor->pos, obj->rootPos.z);
            if (obj->sfxEmitter == NULL) {
                switch (GetCoursePlanetIndex()) {
                case PLANET_TECHTRON:
                    obj->sfxEmitter = SpawnSfxEmitterActor(SFX_TECHTRON_CONVEYOR, actor, 120.0f);
                    break;
                case PLANET_FROSTICLE:
                    obj->sfxEmitter = SpawnSfxEmitterActor(SFX_FROSTICLE_CONVEYOR, actor, 120.0f);
                    break;
                }
            }
            return;
        }
    }
    obj->groundNode = NULL;
    JitterHeading(obj, 0.0f);
    if (!LaunchLedgeMarker(actor, obj, -1.0471976f, 1.0f, 2.0f)) {
        AbandonGroundMovement(actor, obj);
        if (obj->sfxEmitter != NULL) {
            ReleaseActor(actor->poolBackLink, obj->sfxEmitter);
            obj->sfxEmitter = NULL;
        }
    }
}
/**
 * @note Address: 0x800151E8
 * @note Size: 0xA88
 * @note Match: 100%
 *
 * The slope slide of movement kinds 26 and 29, the same ground follow as
 * UpdateGroundSlideMovementState: advance and damp the velocity, find the
 * plane under the next position, re-seat the frame on it (or hand over to the
 * swing rotation state on a floor hit, or mark the kind 0x8000 without
 * ground) and recompute the slope acceleration. What differs is the ending.
 * Kind 26 launches the trail marker (event 0xA) unless the ground kind is
 * already 0x300; kind 29, unless it is already 0x700, fires event 0x1C on a
 * 0x400 surface and otherwise launches the marker with a spread scaled by how
 * fast the actor is moving (capped at 1). Otherwise a rest check falls back to
 * AbandonGroundMovement. The probe sweep closes the frame, except for a kind-0x13 level
 * while the record's byte at +0x7B is 0x17.
 */
void UpdateSurfaceSlideMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    s32 surface;
    Vec proj;
    void *found;
    f32 step;
    Vec pos;
    GroundPlane *plane;
    u8 kind;

    AdvanceAnimTimerAndEvaluate(actor, dt);

    step = 2.0f * dt;
    ScaleAddVec(&pos, &extra->moveVelocity, step, &actor->pos);
    step = step / extra->scale;
    ScaleAddVec(&extra->moveVelocity, &extra->moveAccel, step, &extra->moveVelocity);
    step = 0.1f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.9f;
    ScaleVec(&extra->moveVelocity, &extra->moveVelocity, step);

    found = FindNearestNodeAndCacheResult(g_scene->octree, &pos);
    ClearMoveInput(extra);

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(actor, extra, &pos, extra->rootPos.z);

        if (band == REFINE_GROUND_NODE_FOUND) {
            extra->surface = g_scene->octree->cachedKind;
        } else {
            extra->surface = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindFirstGroundHit(&probe) & 2) {
                actor->pos = pos;
                SubVecXZ(&pos, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&pos) >= 1e-07f) {
                    actor->rot[2] = pos;
                    actor->rot[1] = g_unitAxes[1];
                    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                    NormalizeVec3(&actor->rot[0]);
                }
                SetMovementPose(actor, MOVEMENT_POSE_SWING_ROTATE);
                UpdateSwingRotationMovementState(actor, extra, dt);
                return;
            }
        }

        actor->pos = pos;
        actor->rot[1] = plane->normal;
        CrossVec(&plane->normal, &actor->rot[2], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
        CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
        NormalizeVec3(&actor->rot[2]);

        if (DotVec(&actor->rot[1], &g_unitAxes[1]) <= 0.8944272f) {
            /* The projection is never read back. */
            step = -9.81f * extra->scale;
            pos.z = 0.0f;
            pos.x = 0.0f;
            pos.y = step;
            RejectVecScaleNz(&extra->moveAccel, &proj, &pos, &actor->rot[1]);
        }

        AimAlongMotion(actor, extra);
    } else {
        extra->surface = SURFACE_NO_GROUND;
    }

    extra->velocity = extra->moveVelocity;

    kind = extra->pose;
    surface = extra->surface & SURFACE_TYPE_MASK;
    if (kind == MOVEMENT_POSE_SLIDE_GROUND_300 && surface != SURFACE_SLIDE_300) {
        JitterHeading(extra, 0.0f);
        if (!LaunchLedgeMarker(actor, extra, -1.0471976f, 0.5f, 1.0f)) {
            AbandonGroundMovement(actor, extra);
        }
    } else if (kind == MOVEMENT_POSE_SLIDE_GROUND_700 && surface != SURFACE_SLIDE_700) {
        if (surface == SURFACE_SLIDE_400) {
            SetMovementPose(actor, MOVEMENT_POSE_SLIDE_GROUND_400);
        } else {
            if (!HopOffGround(actor, extra)) {
                AbandonGroundMovement(actor, extra);
            }
        }
    } else {
        f32 speedSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
        f32 accelSq = DotVec(&extra->moveAccel, &extra->moveAccel);

        if ((accelSq < 1e-07f && speedSq < 0.01f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
            AbandonGroundMovement(actor, extra);
        }
    }

    if ((s32) g_levelData->courseIndex != COURSE_TECHTRON_4 || extra->prevPose != MOVEMENT_POSE_WALL_SPLAT) {
        ProbeForWall(actor, extra);
    }
}
/**
 * @note Address: 0x80014928
 * @note Size: 0x8C0
 * @note Match: 100%
 *
 * The movement state of an actor sliding down a slope (movement kind 27), a
 * sibling of UpdateGroundLedgeProbeMovementState. Each frame it advances the
 * velocity by the slope acceleration, damps it by a factor read from the low
 * byte of the ground kind (obj + 0x114), and finds the ground plane under the
 * next position. On a plane it solves the height there (RefineActorGroundY); a
 * vertical hit that FindFirstGroundHit reports as a floor hands the actor to the swing
 * rotation state (event 0x13), anything else re-seats the actor's frame on the
 * plane and recomputes the slope acceleration (gravity less its component
 * along the normal) and the heading. Without ground it marks the kind
 * 0x8000. A rest check (small acceleration and speed, or a stop kind) or
 * leaving the 0x500 ground kind then launches the trail marker (event 0xA)
 * or falls back to AbandonGroundMovement, and the shared probe sweep closes the frame.
 */
void UpdateGroundSlideMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec proj;
    Vec pos;
    f32 step;
    f32 damp;
    void *found;
    GroundPlane *plane;

    AdvanceAnimTimerAndEvaluate(actor, dt);

    damp = 2.0f * dt;
    step = damp;
    ScaleAddVec(&pos, &extra->moveVelocity, step, &actor->pos);
    ScaleAddVec(&extra->moveVelocity, &extra->moveAccel, step, &extra->moveVelocity);
    damp = 0.1f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.9f;
    ScaleVec(&extra->moveVelocity, &extra->moveVelocity, damp);

    found = FindNearestNodeAndCacheResult(g_scene->octree, &pos);
    ClearMoveInput(extra);

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(actor, extra, &pos, extra->rootPos.z);

        if (band == REFINE_GROUND_NODE_FOUND) {
            extra->surface = g_scene->octree->cachedKind;
        } else {
            extra->surface = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindFirstGroundHit(&probe) & 2) {
                actor->pos = pos;
                SubVecXZ(&pos, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&pos) >= 1e-07f) {
                    actor->rot[2] = pos;
                    actor->rot[1] = g_unitAxes[1];
                    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                    NormalizeVec3(&actor->rot[0]);
                }
                SetMovementPose(actor, MOVEMENT_POSE_SWING_ROTATE);
                UpdateSwingRotationMovementState(actor, extra, dt);
                return;
            }
        }

        actor->pos = pos;
        actor->rot[1] = plane->normal;
        CrossVec(&plane->normal, &actor->rot[2], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
        CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
        NormalizeVec3(&actor->rot[2]);

        pos.z = 0.0f;
        pos.x = 0.0f;
        pos.y = -9.81f;
        /* The projection is never read back. */
        RejectVecScaleNz(&extra->moveAccel, &proj, &pos, &actor->rot[1]);

        AimAlongMotion(actor, extra);
    } else {
        extra->surface = SURFACE_NO_GROUND;
    }

    extra->velocity = extra->moveVelocity;

    if ((extra->surface & SURFACE_TYPE_MASK) != SURFACE_SLIDE_SLOPE) {
        JitterHeading(extra, 0.5235988f);
        if (!LaunchLedgeMarker(actor, extra, -1.0471976f, 0.5f, 1.0f)) {
            AbandonGroundMovement(actor, extra);
        }
    } else {
        f32 velSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
        f32 accelSq = DotVec(&extra->moveAccel, &extra->moveAccel);

        if ((accelSq < 1e-07f && velSq < 0.001f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
            AbandonGroundMovement(actor, extra);
        }
    }

    ProbeForWall(actor, extra);
}
/**
 * @note Address: 0x80013E44
 * @note Size: 0xAE4
 * @note Match: 100%
 *
 * Sibling of UpdateBounceTrajectoryMovementState/UpdateLaunchTrajectoryMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster filling this whole 0x800114F4-0x80021000 span) -
 * shares their exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->flags` bit 0x800 is set, clears bits 0x4810 and
 * fires StartSceneViewFollow(g_scene->0xC, self, 0). Ticks the anim clock
 * (AdvanceAnimTimerAndEvaluate), then scales `obj->0x2C...` (a velocity-shaped vec3) by
 * `2.0f * dt` into a scratch (`velAccum`, NOT written back to
 * `obj->moveVelocity` yet). If bit 0x2000 isn't set, computes the midpoint of
 * the current track node into `obj->0x104...` and rotates it to world
 * space. Pushes a sphere moving by `velAccum` from `posAccum =
 * obj->0x104... + self->0x38...` out of the ground octree twice
 * (PushSphereOutOfOctree, radius `obj->probeOffset.y`, then `obj->collisionRadius`), each
 * hit adding the push to `velAccum` and subtracting the radius from its Y. Recomputes
 * `posAccum = self->0x38... + velAccum`, then integrates the walker's
 * acceleration into its velocity (`moveVelocity += moveAccel * (2.0f*dt) /
 * obj->scale`) - and if `obj->flags` bit 0x100 is set (left over from a prior
 * frame's reflection below), damps it by `g_groundMoveDamping`.
 *
 * Resets a second accumulator to 0 and, if the pool-node list is
 * non-empty, sweeps the collision tree around `posAccum`
 * (GetActorWorldBounds/QueryCollisionTreeRange/AccumulateSweepAgainstFaceRecordList),
 * each hit accumulating `hitPos - posAccum` into that accumulator and
 * advancing `posAccum` to the hit position. Looks up the final ground
 * node via FindNearestNodeAndCacheResult: if found, adopts `posAccum` as `self`'s new
 * position, computes a plane-intersection duration from the node's own
 * plane equation, and (if it beats `actor->pos.y`) adopts the node as
 * `self`'s new ground normal (`self->0x50...`) and dots
 * `{0,-9.81f*obj->scale,0}` against the normal; a dot whose
 * magnitude clears `1e-07f` projects a purely-vertical
 * reference vector onto the ground plane into `obj->0x6C.../0x74`,
 * scaling `obj->moveAccel.y` by `0.5f` if still positive, and sets
 * `obj->flags` bit 0x100 (the gravity and its rejected part reuse the
 * posAccum and velAccum locals). On ground of class 0x400 a walker whose
 * XZ acceleration and velocity have both died out (or ground marked 0x7F)
 * abandons ground movement; otherwise with bit 0x100 set it hops off the
 * ground (HopOffGround), abandoning ground movement when the hop finds no
 * landing.
 *
 * When a ground node is adopted, the tangent frame at self+0x44/+0x5c is
 * re-derived from the new normal (two cross products, each normalized), and
 * the slide result is offset by the sweep accumulator. The travel direction
 * across the ground (self position minus obj+0xec, Y flattened) is stored
 * at obj+0xf8, flipped when it runs against the tangent. The plane
 * intersection height is written into posAccum.y before RefineActorGroundY sees it.
 */
void UpdateGroundProbeMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec velAccum;
    f32 scale;

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_CATAPULT_HIT | MODEL_POSE_SET | MODEL_MARKER1_DONE);
        StartSceneViewFollow(g_scene->activeView, actor, 0);
    }

    AdvanceAnimTimerAndEvaluate(actor, dt);
    scale = 2.0f * dt;

    ScaleVec(&velAccum, &obj->moveVelocity, scale);

    EnsureProbeOffset(actor, obj);

    {
        Vec posAccum;
        Vec push;

        AddVec(&posAccum, &obj->probeOffset, &actor->pos);

        if (PushSphereOutOfOctree(g_scene->octree, &posAccum, &velAccum, &push, obj->probeOffset.y) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= obj->probeOffset.y;
        }

        if (PushSphereOutOfOctree(g_scene->octree, &posAccum, &velAccum, &push, obj->collisionRadius) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= obj->collisionRadius;
        }

        AddVec(&posAccum, &actor->pos, &velAccum);

        ScaleAddVec(&obj->moveVelocity, &obj->moveAccel, scale / obj->scale, &obj->moveVelocity);

        if (obj->flags & MODEL_GROUND_DAMPED) {
            ScaleVec(&obj->moveVelocity, &obj->moveVelocity, g_groundMoveDamping);
        }

        push.x = 0.0f;
        push.y = 0.0f;
        push.z = 0.0f;

        {
            Actor *pool = g_scene->collisionActors[0];
            Actor *face = NULL;

            if (pool != NULL && pool->child != NULL) {
                Vec box[2];

                GetActorWorldBounds(actor, box, 1.0f);
                /* Nothing reads this copy before the face loop below reuses
                 * velAccum as scratch. */
                velAccum = posAccum;

                face = QueryCollisionTreeRange(pool->child, &box[0].x, &box[1].x, 0);

                while (face != NULL) {
                    Vec hitPos;

                    if (AccumulateSweepAgainstFaceRecordList(face, actor, &posAccum, &hitPos, obj->collisionRadius) != 0) {
                        SubVec(&velAccum, &hitPos, &posAccum);
                        AddVecInPlace(&push, &velAccum);
                        posAccum = hitPos;
                    }
                    face = face->listNext;
                }
            }
        }

        {
            Plane *hit = FindNearestNodeAndCacheResult(g_scene->octree, &posAccum);

            obj->flags &= ~MODEL_GROUND_DAMPED;
            ClearMoveInput(obj);

            if (hit != NULL) {
                actor->pos = posAccum;

                posAccum.y = -(hit->d + ((hit->normal.x * posAccum.x) + (hit->normal.z * posAccum.z))) / hit->normal.y;

                if (RefineActorGroundY(actor, obj, &posAccum, obj->rootPos.z) == REFINE_GROUND_NODE_FOUND) {
                    obj->surface = g_scene->octree->cachedKind;
                } else {
                    obj->surface = 0;
                }

                if (posAccum.y > actor->pos.y) {
                    f32 dot;

                    actor->pos = posAccum;
                    actor->rot[1] = hit->normal;

                    /* Re-derive the tangent frame from the new ground normal. */
                    CrossVec(&hit->normal, &actor->rot[2], &actor->rot[0]);
                    NormalizeVec3(&actor->rot[0]);
                    CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
                    NormalizeVec3(&actor->rot[2]);

                    posAccum.x = 0.0f;
                    posAccum.y = -9.81f * obj->scale;
                    posAccum.z = 0.0f;

                    dot = DotVec(&posAccum, &actor->rot[1]);

                    if (fabsf(dot) > 1e-07f) {
                        ScaleVec(&velAccum, &actor->rot[1], dot);
                        SubVec(&obj->moveAccel, &posAccum, &velAccum);

                        if (obj->moveAccel.y > 0.0f) {
                            obj->moveAccel.y *= 0.5f;
                        }
                        obj->flags |= MODEL_GROUND_DAMPED;
                    }
                } else {
                    ClearMoveInputToGravity(obj);
                }

                AddVecInPlace(&obj->moveAccel, &push);

                /* Travel direction across the ground, flipped when it runs against the tangent. */
                {

                    AimAlongMotion(actor, obj);
                }
            } else {
                obj->surface = SURFACE_NO_GROUND;
            }
        }

        obj->velocity = obj->moveVelocity;

        if ((obj->surface & SURFACE_TYPE_MASK) != SURFACE_SLIDE_400) {
            if (obj->flags & MODEL_GROUND_DAMPED) {
                if (!HopOffGround(actor, obj)) {
                    AbandonGroundMovement(actor, obj);
                }
            }
        } else {
            f32 velSq = DotVec(&obj->moveVelocity, &obj->moveVelocity);
            f32 az = obj->walkRequest;
            f32 ax = obj->moveAccel.x;

            ax *= ax;
            ax += az * az;
            if ((ax < 1e-07f && velSq < 0.01f) ||
                (SURFACE_GRIP(obj->surface) == SURFACE_GRIP_MAX)) {
                AbandonGroundMovement(actor, obj);
            }
        }
    }

    ProbeForWall(actor, obj);
}

static inline Actor *GetItemIcon(void) {
    return g_levelData->itemIcon;
}

/* Sweeps the probe box to the actor's position and, when it hits a wall
 * node (and the actor is not stopped), makes that node the support node and
 * pushes the actor back out of it. */
static inline void PushOutOfWallAhead(Actor *actor, ModelExtraData *obj) {
    Actor *hitNode = SweepProbeAt(actor, obj, &actor->pos);

    if (hitNode != NULL && !IsStoppedPose(obj) && ACTOR_IS_WALL(hitNode->flags)) {
        Vec end;
        Vec start;

        obj->supportNode = hitNode;
        EnsureProbeOffset(actor, obj);
        AddVec(&end, &obj->probeOffset, &actor->pos);
        AddVec(&start, &obj->prevPos, &obj->probeOffset);
        if (PushSweepEndOutOfNode(hitNode, actor, &start, &end, obj->collisionRadius) != 0) {
            SubVec(&actor->pos, &end, &obj->probeOffset);
        }
    }
}

/* AlignActorToMotion with TurnActorAttachPointsToward written out.
 * Artificial: the turn is one inline level shallower than in the shared
 * helper, kept for register allocation (UpdateDescendProbingMovementState).
 * The PS2 build calls its one out-of-line AlignActorToMotion there, as from
 * every other state. Flattening the shared helper instead matches here but
 * breaks UpdateJumpToFlyMovementState and
 * UpdateTrajectoryFallbackSearchMovementState. */
static inline void AlignActorToMotionDirect(Actor *actor, ModelExtraData *obj) {
    AttachPointSpan span;
    Mtx44 rotMtx;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    SubVec(&span.to, &actor->pos, &obj->prevPos);
    if (!(NormalizeVec3(&span.to) < 1e-07f)) {
        CrossVec(&span.dir, &span.to, &span.from);
        NormalizeVec3(&span.from);
        AxisAngleToMtx44(rotMtx, &span.from, ArcCosPoly(DotVec(&span.dir, &span.to)));
        TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    }
}

/* Snaps the actor onto the item icon's attach points unless the icon is
 * disabled. One out-of-line function in the PS2 build, called from both sites. */
static inline void SnapToItemIcon(Actor *actor) {
    Actor *partner = GetItemIcon();

    if (!(partner->flags & ACTOR_FLAG_DISABLED)) {
        SnapToAttachPoints(actor, partner);
    }
}

/* DispatchActorMovementState, MOVEMENT_POSE_IDLE / MOVEMENT_POSE_RESTED. */
static inline void UpdateIdleMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    AdvanceAnimTimerAndEvaluate(actor, dt);
    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
}

/* DispatchActorMovementState, MOVEMENT_POSE_CATAPULT_READY. */
static inline void UpdateCatapultReadyMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    extra->lavaBounces = 0;
    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
}

/* DispatchActorMovementState, MOVEMENT_POSE_DESCEND_PROBING: steps along the
 * track, turns toward the motion and probes the ground ahead. */
static inline void UpdateDescendProbingMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec *node;
    s32 atEnd;
    Vec pos;
    void *hitOut;
    s32 kind;

    node = AdvanceTrackCursor(actor, extra, dt, &atEnd);

    pos = *node;
    actor->pos = pos;

    AlignActorToMotionDirect(actor, extra);

    kind = ProbePathGroundAhead(actor, extra, 4, &pos, &hitOut);
    switch (kind) {
    case 2:
        if (!(extra->preset->abilityFlags & ABILITY_FLAG_LAVA_PROOF) && GetActiveItem(g_levelData->flags) != ITEM_INSTA_ICE && hitOut != NULL && (((Actor *) hitOut)->flags & ACTOR_FLAG_PLATFORM_BOUNDED)) {
            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_WINDOW);
            goto turn;
        }
        /* fallthrough */
    case 3:
        SetMovementPose(actor, MOVEMENT_POSE_DESCEND_BLEND);
    turn:
        NormalizeVec3Into(&actor->rot[2], &extra->moveDir);
        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        actor->rot[1] = g_unitAxes[1];
        break;
    }
}

/* DispatchActorMovementState, MOVEMENT_POSE_PATH_REPLAY. */
static inline void UpdatePathReplayMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    MotionSweep *track = extra->sweep;
    u16 cursor = track->pathCursor;
    Vec *nodes = (Vec *) track->path->data;

    if (cursor >= extra->replayPathEnd) {
        actor->pos = extra->replayEndPos;
        extra->pose = MOVEMENT_POSE_CARRIED;
        return;
    }

    actor->pos = nodes[cursor];
    track->pathCursor += 2;

    AlignActorToTrackSegment(actor, extra);
}

/* DispatchActorMovementState, MOVEMENT_POSE_ACTION_ANIM. */
static inline void UpdateActionAnimMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec moved;

    AdvanceAnimTimerAndEvaluate(actor, dt);

    ScaleAddVec(&moved, &actor->rot[1], extra->rootDelta.z, &actor->pos);
    ScaleAddVec(&moved, &actor->rot[2], extra->rootDelta.y, &moved);
    actor->pos = moved;

    if (extra->flags & MODEL_ANIM_DONE) {
        SetMovementPose(actor, extra->prevPose);
    }

    PushOutOfWallAhead(actor, extra);
}

/* Adds `dist` to the player's distance tallies (the swing tally too while
 * rotating through a swing). The PS2 build has this and TallyDistanceMoved
 * inline in the dispatcher, so the split is a guess; it is the one that
 * numbers `dist` as retail does. */
static inline void AddDistanceMoved(ModelExtraData *extra, f32 dist) {
    if (dist > kFloatEpsilon) {
        AddPlayerSlotFloatDelta(0, dist);
        if (extra->pose == MOVEMENT_POSE_SWING_ROTATE) {
            AddPlayerSlotFloatDelta(1, dist);
        }
    }
}

/* Adds the flat distance the actor moved this frame to the player's tallies. */
static inline void TallyDistanceMoved(Actor *actor, ModelExtraData *extra) {
    Vec delta;

    SubVecXZ(&delta, &actor->pos, &extra->prevPos);
    AddDistanceMoved(extra, ComputeXZDistance(&delta.x));
}

/**
 * @note Address: 0x80013024
 * @note Size: 0xE20
 * @note Match: 100%
 *
 * Top-level per-state dispatcher for actor movement: switches on
 * `extra->pose` to one of ~30 movement-state
 * handlers, including the siblings UpdateBounceTrajectoryMovementState/
 * UpdateLaunchTrajectoryMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState/UpdateSwingTrajectoryMovementState/
 * UpdateGroundProbeMovementState/UpdateWallSplatMovementState.
 *
 * On entry, if the actor is being rewound (MODEL_REWOUND), restores it
 * with RestoreActorSnapshot (from `AllocSnapshotRingSlot()`'s slot, or
 * `g_levelData->fallbackSnapshot` when there is none), snaps it to the item
 * icon's attach points unless the icon is disabled, then returns
 * immediately (never reaching the switch below).
 *
 * Otherwise, dispatches on `extra->pose`, one helper per state as in the PS2
 * build (its dispatcher calls them out of line). Cases 0/4 tick the anim clock
 * and reset a pending "reduce accuracy" flag. Cases 16 and 5 each
 * independently re-derive the same "advance to next trajectory node,
 * cross-product-rotate `actor->rot` if the delta clears a threshold,
 * then dispatch on ProbePathGroundAhead's own classification" shape. Case 33 blends `self`'s
 * position toward a fixed target using `self->0x50/0x58`/`self->0x5C/
 * 0x64` weights, then runs the exact same collision-dispatch tail as
 * UpdateSwingRotationMovementState's own ending. After the switch, if the level has a
 * course event (`g_resolvedCourseHandle.courseEventId`) and the state is one of
 * 0x11/0x13/0x18/0x1E, accumulates dt into `extra->stateTime` and fires
 * `StartKeroEvent` once it crosses a threshold; if `extra->pose>=7`, checks
 * `ComputeXZDistance` against `kFloatEpsilon` for `AddPlayerSlotFloatDelta`;
 * if this actor owns the level's "active" slot, re-derives the same
 * course-state cross-product axes as the entry block and checks
 * `g_levelData->0x85F0` against several difficulty-scaled Y thresholds
 * to flag a sticky-error counter; finally releases `extra->sfxEmitter`'s pool
 * node once the state leaves 0x18/0x19.
 */
void DispatchActorMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    s32 rewound;
    f32 whole;

    rewound = MODEL_REWOUND;
    if (extra->flags & rewound) {
        ActorSnapshot *slot = AllocSnapshotRingSlot();

        if (slot != NULL) {
            RestoreActorSnapshot(slot, actor, extra);
            extra->flags |= MODEL_REWOUND;
        } else {
            RestoreActorSnapshot(&g_levelData->fallbackSnapshot, actor, extra);
        }

        SnapToItemIcon(actor);
        return;
    }

    extra->prevPos = actor->pos;
    extra->flags &= ~MODEL_PROBE_OFFSET;

    switch (extra->pose) {
    case MOVEMENT_POSE_IDLE:
    case MOVEMENT_POSE_RESTED:
        UpdateIdleMovementState(actor, extra, dt);
        if (g_levelData->flags & LEVEL_FLAG_SCRIPT_CAMERA) {
            g_levelData->flags &= ~LEVEL_FLAG_SCRIPT_CAMERA;
        }
        break;

    case MOVEMENT_POSE_LAUNCH_LOCKED:
        UpdateLockedLaunchTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_LAUNCH:
        UpdateLaunchTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_BOUNCE:
        UpdateBounceTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_CATAPULT_WHIFF:
        UpdateWhiffTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_FLY_RISING:
    case MOVEMENT_POSE_FLY_FALLING:
        UpdateTrajectoryFallbackSearchMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_LAND_PROBED:
    case MOVEMENT_POSE_LAND_PATH_END:
        UpdateTrajectoryGroundNormalMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_RESTING:
    case MOVEMENT_POSE_LAVA_SINK:
        UpdateTexturedSurfaceRollMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_JUMP_TO_FLY:
        UpdateJumpToFlyMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SKID:
        UpdateGroundLedgeProbeMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_DESCEND_PROBING:
        UpdateDescendProbingMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_DESCEND_BLEND:
        UpdateYBlendMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_DESCEND_WINDOW:
        UpdateYWindowMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SWING_ROTATE:
        UpdateSwingRotationMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SWING_HOP:
    case MOVEMENT_POSE_SWING_HOP_RISE:
        UpdateSwingTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_LANDING_SEARCH:
        UpdateTrajectoryLandingSearchMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_WALL_SPLAT:
        UpdateWallSplatMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_CATAPULT_READY:
        UpdateCatapultReadyMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_CATAPULT_STRIKE:
        UpdateStrikeTrajectoryMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_PATH_REPLAY:
        UpdatePathReplayMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_CONVEYOR:
        UpdateConveyorBeltMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SLIDE_GROUND_300:
    case MOVEMENT_POSE_SLIDE_GROUND_700:
        UpdateSurfaceSlideMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_GRABBED:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case MOVEMENT_POSE_SLIDE_SLOPE:
        UpdateGroundSlideMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SLIDE_GROUND_400:
        UpdateGroundProbeMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_ACTION_ANIM:
        UpdateActionAnimMovementState(actor, extra, dt);
        break;
    }

    if (g_resolvedCourseHandle.courseEventId != 0) {
        u8 state = extra->pose;
        if (state == MOVEMENT_POSE_DESCEND_BLEND || state == MOVEMENT_POSE_SWING_ROTATE || state == MOVEMENT_POSE_CONVEYOR || state == MOVEMENT_POSE_TUBE) {
            f32 accum = extra->stateTime + dt;

            SplitFloatToFloat(&whole, accum);
            if (whole > extra->stateTime) {
                s32 idx;

                if (extra->pose == MOVEMENT_POSE_CONVEYOR) {
                    idx = 3;
                } else {
                    idx = 1;
                    if (extra->pose == MOVEMENT_POSE_TUBE) {
                        idx = 0xA;
                    }
                }
                StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.courseEventId, idx, whole);
            }
            extra->stateTime = accum;
        }
    }

    if (extra->pose >= MOVEMENT_POSE_GRABBED) {
        TallyDistanceMoved(actor, extra);
    }

    {
        if (g_levelData->playerStates[g_levelData->activePlayer].frog == actor) {
            s32 nudge = 0;

            SnapToItemIcon(actor);

            switch (g_levelData->courseIndex) {
            case 0x14: {
                if (extra->pose != MOVEMENT_POSE_CARRIED && extra->pose != MOVEMENT_POSE_GRABBED && actor->pos.y < 0.05f) {
                    CountFrogOutOfBoundsFrame();
                }
                break;
            }
            case 0x15:
            case 0x16:
            case 0x17: {
                if (extra->pose != MOVEMENT_POSE_CARRIED && extra->pose != MOVEMENT_POSE_GRABBED && actor->pos.y < -0.95f) {
                    CountFrogOutOfBoundsFrame();
                }
                break;
            }
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
                if (actor->pos.y < -5.0f) {
                    nudge = 1;
                }
                break;
            default:
                if (actor->pos.y < g_scene->octree->node.min.y - 5.0f) {
                    nudge = 1;
                }
                break;
            }

            if (nudge) {
                SceneView *am = g_scene->activeView;

                g_levelData->flags |= LEVEL_FLAG_SCRIPT_CAMERA | LEVEL_FLAG_SHOT_LOST;
                if (am->status != 4) {
                    am->status = 4;
                }
            }

            PushActorSnapshot(actor, extra);
        }
    }

    if (extra->sfxEmitter != NULL) {
        if (extra->pose != MOVEMENT_POSE_SKID && extra->pose != MOVEMENT_POSE_CONVEYOR) {
            ReleaseActor(actor->poolBackLink, extra->sfxEmitter);
            extra->sfxEmitter = NULL;
        }
    }
}

/* Stands `actor` upright: its up row becomes the world's up axis, and a
 * forward row that was (nearly) vertical takes the old up row's place
 * first, then the basis is made orthonormal again. */
static void StandUpright(Actor *actor) {
    f32 dot = DotVec(&g_unitAxes[1], &actor->rot[2]);

    if (dot > 0.9f) {
        actor->rot[2].x = -actor->rot[1].x;
        actor->rot[2].y = -actor->rot[1].y;
        actor->rot[2].z = -actor->rot[1].z;
    } else if (dot < -0.9f) {
        actor->rot[2] = actor->rot[1];
    }
    actor->rot[1] = g_unitAxes[1];
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    NormalizeVec3(&actor->rot[0]);
    CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
    NormalizeVec3(&actor->rot[2]);
}

/* Turns `actor` a quarter of the way back toward upright when it leans
 * more than five degrees off the world's up axis. */
static void TiltTowardUpright(Actor *actor) {
    f32 dot = DotVec(&g_unitAxes[1], &actor->rot[1]);

    if (dot < 0.9961947f) {
        Vec axis;

        CrossVec(&g_unitAxes[1], &actor->rot[1], &axis);
        if (NormalizeVec3(&axis) > 1e-07f) {
            Mtx44 rotMtx;
            f32 angle = -ArcCosPoly(dot) / 4.0f;

            AxisAngleToMtx44(rotMtx, &axis, angle);
            TransformAndNormalizeVectors(rotMtx, &actor->rot[0], &actor->rot[0], 3);
        }
    }
}

/**
 * @note Address: 0x80012E04
 * @note Size: 0x220
 * @note Match: 100%
 *
 * Ground-probe "adopt/refine the actor's real Y position at `pos`"
 * helper shared by this whole ground/ledge-probe + swing-trajectory
 * cluster (UpdateGroundLedgeProbeMovementState, DispatchActorMovementState/
 * UpdateWallSplatMovementState, UpdateSwingTrajectoryMovementState all call it as
 * `RefineActorGroundY(actor, obj, pos, weight)`).
 *
 * If `obj->contact` (a cached collision-node pointer) is set, runs
 * TestVerticalProbeVsActor against `pos`; on a hit, blends
 * `pos->y` (Y) toward the probe's own found height by `weight` whenever
 * the gap exceeds `0.5f` in either direction, and returns 8. On
 * a miss, it clears `obj->contact` and falls through into the same re-search
 * block used when no cached node exists at all.
 *
 * The re-search block calls FindNearestNodeAndStoreResult against
 * `g_scene->octree`'s own collision tree, defaulting the found
 * distance to `-3.402823e+38f` on a miss and OR-ing flag bit 0x10 in on a
 * hit. It copies `pos`'s own 3 words into a local scratch struct and
 * runs FindSurfacesAboveAndBelow against it, OR-ing its own low 2 result bits into the
 * same flag word as a 2-bit "which refinement rule" code. Codes 0/1/2
 * each independently nudge the search distance (weighted toward either
 * a fixed constant, the probe's floor height, or a
 * threshold derived from the actor's extents vs the probe's ceiling
 * height), caching the surface node in `obj->groundNode` on 2
 * of those 3 paths; code 3 is not a 4th independent rule - it branches
 * into code 2's or code 1's own shared code, picked by which of the 2
 * output fields is closer to `pos->y`. A final bias check (identical
 * shape to the `obj->contact` path above) then adjusts `pos->y` toward the
 * resulting distance and returns a masked combination of the
 * search-found flag and FindSurfacesAboveAndBelow's own status bits.
 */
s32 RefineActorGroundY(Actor *actor, ModelExtraData *obj, Vec *pos, f32 weight) {
    void *node = obj->contact;

    if (node != NULL) {
        Vec out;

        if (TestVerticalProbeVsActor(node, actor, pos, &out, 1.0f) != 0) {
            if (0.5f + pos->y > out.y && out.y > pos->y - 0.5f) {
                pos->y = out.y + weight;
            }
            return 8;
        }

        obj->contact = NULL;
        /* falls through to the re-search below, same as node == NULL */
    }

    {
        s32 flags = 0;
        f32 outDist;
        GroundProbe probe;
        s32 code;
        s32 found;

        found = FindNearestNodeAndStoreResult(g_scene->octree, pos, &outDist);
        if (found == 0) {
            outDist = -FLT_MAX;
        }
        if (found != 0) {
            flags = REFINE_GROUND_NODE_FOUND;
        }

        probe.pos = *pos;
        flags |= FindSurfacesAboveAndBelow(&probe);

        code = flags & GROUND_PROBE_FLOOR_AND_CEILING;

        switch (code) {
        case 0:
            if (outDist > -FLT_MAX) {
                outDist += weight;
            }
            break;
        case GROUND_PROBE_FLOOR:
        doCode1:
            if (probe.floorY > outDist) {
                outDist = probe.floorY + weight;
                obj->groundNode = probe.floorNode;
            } else {
                outDist += weight;
                flags &= ~GROUND_PROBE_FLOOR_AND_CEILING;
            }
            break;
        case GROUND_PROBE_CEILING:
        doThreshold:
            {
                f32 threshold = pos->y + actor->extentMax.y - actor->extentMin.y;

                if (probe.ceilY <= threshold) {
                    outDist = probe.ceilY + weight;
                    obj->groundNode = probe.ceilNode;
                }
            }
            break;
        case GROUND_PROBE_FLOOR_AND_CEILING:
            if ((probe.ceilY - pos->y) < (pos->y - probe.floorY)) {
                goto doThreshold;
            }
            goto doCode1;
        }
        if (0.5f + pos->y > outDist && outDist > pos->y - 0.5f) {
            pos->y = outDist;
            return flags;
        }

        return flags & 0x14;
    }
}

/**
 * @note Address: 0x80012BD4
 * @note Size: 0x230
 * @note Match: 100%
 *
 * The ground lookup of the trajectory movement states. If the state (`obj`)
 * still tracks a node (obj+8) and it holds, uses it: `outNormal` is the
 * actor's second basis row, pos->y the probe height plus obj+0x9C, and the
 * node is returned. Otherwise forgets it and takes the octree's nearest
 * surface (marking the octree "no ground" with 0x8000 when there is none),
 * then tries the single-node ground probe of each entry under obj+0x110
 * (count at +0x94, nodes from +0xA8, 0x14 bytes apart): a floor surface wins
 * when it is closer to `pos` than the current best, a ceiling one when it is
 * within the state's reach (obj+0xF0) or closer too. The winner's normal goes
 * to `outNormal`. Stores the octree's mark in obj+0x114 (0 when a node won),
 * moves pos->y to the best height plus obj+0x9C and returns the winning node.
 */
void *FindGroundUnderActor(Actor *actor, ModelExtraData *obj, Vec *pos, Vec *outNormal) {
    GroundProbe probe;
    f32 best;
    Actor *found;
    Actor *tracked = obj->contact;
    MotionSweep *sweep = obj->sweep;
    f32 distance;
    s32 i;
    Vec out;

    if (tracked != NULL) {
        if (TestVerticalProbeVsActor(tracked, actor, pos, &out, 1.0f) != 0) {
            *outNormal = actor->rot[1];
            pos->y = out.y + obj->rootPos.z;
            return tracked;
        }
        obj->contact = NULL;
    }
    found = NULL;
    if (FindNearestNodeAndStoreResult(g_scene->octree, pos, &best) == 0) {
        g_scene->octree->cachedKind = 0x8000;
        best = -FLT_MAX;
    }
    for (i = 0; i < sweep->contactCount; i++) {
        probe.node = sweep->contacts[i].node;
        probe.pos = *pos;
        switch (ProbeNodeGroundHeight(&probe)) {
        case 1:
            distance = pos->y - probe.floorY;
            if (distance < fabsf(best - pos->y)) {
                best = probe.floorY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        case 2:
            if (probe.ceilY <= obj->prevPos.y || probe.ceilY - pos->y < fabsf(best - pos->y)) {
                best = probe.ceilY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        case 0:
            break;
        }
    }
    if (found != NULL) {
        obj->surface = 0;
    } else {
        obj->surface = g_scene->octree->cachedKind;
    }
    if (best > -FLT_MAX) {
        pos->y = best + obj->rootPos.z;
    }
    return found;
}

/**
 * @note Address: 0x800128F8
 * @note Size: 0x2DC
 * @note Match: 100%
 *
 * The movement states' shared fallback when the actor loses its footing:
 * clears the level's 0x04000000 bit and calls StopSmokePuffs; with level flag
 * 0x20 already set it just fires event 6.
 *
 * Standing on a ground node whose owner (groundNode->extraData) is a
 * animation node, it fires event 0x18 when that owner's kind byte is 0x18.
 * With no ground node it fires event 6 when there is a contact, else
 * dispatches on the high byte of the cached ground kind (`surface`):
 *  - 0x700/0x400/0x300 pick events 0x1D/0x1C/0x1A (event 6 when the actor
 *    is already in that pose). Unless the forward axis is nearly
 *    perpendicular to the velocity, moveVelocity becomes the forward axis
 *    scaled by half that dot product and moveAccel is cleared.
 *  - 0x8000 (no ground): plays the hazard sound once (flag 0x20) and
 *    fires event 6.
 *  - anything else: unless the actor is nearly upright, sets moveAccel to
 *    gravity (-9.81 * scale on Y) plus its projection on the up axis
 *    (AddProjectionVec), clears moveVelocity and fires event 0x19.
 */
void AbandonGroundMovement(Actor *actor, ModelExtraData *obj) {

    g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
    StopSmokePuffs();

    if (g_levelData->flags & LEVEL_FLAG_SCRIPT_CAMERA) {
        g_levelData->flags &= ~LEVEL_FLAG_SCRIPT_CAMERA;
    }

    if (g_levelData->flags & LEVEL_FLAG_SHOT_LOST) {
        SetMovementPose(actor, MOVEMENT_POSE_RESTING);
        return;
    }

    {
        Actor *ground = obj->groundNode;

        if (ground != NULL) {
            Actor *owner = ground->extraData;

            if (owner != NULL && owner->type == ACTOR_TYPE_ANIMATION) {
                AnimationNodeState *ownerExtra = owner->extraData;

                if (ownerExtra->kind == ANIMATION_KIND_CONVEYOR_BELT) {
                    SetMovementPose(actor, MOVEMENT_POSE_CONVEYOR);
                }
            } else {
                SetMovementPose(actor, MOVEMENT_POSE_RESTING);
            }
            return;
        }

        if (obj->contact != NULL) {
            SetMovementPose(actor, MOVEMENT_POSE_RESTING);
            return;
        }

        {
            s32 sel2 = obj->surface & SURFACE_TYPE_MASK;
            s32 idx;

            switch (sel2) {
            case SURFACE_SLIDE_400:
                idx = MOVEMENT_POSE_SLIDE_GROUND_400;
                break;
            case SURFACE_SLIDE_700:
                idx = MOVEMENT_POSE_SLIDE_GROUND_700;
                break;
            case SURFACE_SLIDE_300:
                idx = MOVEMENT_POSE_SLIDE_GROUND_300;
                break;
            case SURFACE_NO_GROUND:
                goto sel2_no_ground;
            default:
                goto sel2_unrecognized;
            }

            if (idx == obj->pose) {
                SetMovementPose(actor, MOVEMENT_POSE_RESTING);
                return;
            }

            {
                f32 dot1 = DotVec(&actor->rot[2], &obj->velocity);

                if (fabsf(dot1) < 1e-07f) {
                    SetMovementPose(actor, MOVEMENT_POSE_RESTING);
                    return;
                }

                MoveAlongFacingInPose(actor, obj, dot1 / 2.0f, idx);
            }
            return;

sel2_no_ground:
            if (!(g_levelData->flags & LEVEL_FLAG_SHOT_LOST)) {
                PlaySfxAtPositionB(SFX_RIBBETOPIA_NO_GROUND_LAND, &actor->pos, 100.0f);
                g_levelData->flags |= LEVEL_FLAG_SHOT_LOST;
            }
            SetMovementPose(actor, MOVEMENT_POSE_RESTING);
            return;

sel2_unrecognized: {
                /* True default: no recognized sel2 value. */
                f32 dot2 = DotVec(&actor->rot[1], &g_unitAxes[1]);
                f32 zero;

                if (dot2 > 0.8944272f) {
                    SetMovementPose(actor, MOVEMENT_POSE_RESTING);
                    return;
                }

                {
                    Vec proj;
                    Vec gravity;

                    zero = 0.0f;
                    gravity.z = zero;
                    gravity.x = zero;
                    gravity.y = -9.81f * obj->scale;
                    AddProjectionVec(&obj->moveAccel, &proj, &gravity, &actor->rot[1]);
                }

                obj->moveVelocity.x = zero;
                obj->moveVelocity.y = zero;
                obj->moveVelocity.z = zero;
                SetMovementPose(actor, MOVEMENT_POSE_SKID);
                return;
            }
        }
    }
}

/**
 * @note Address: 0x8001267C
 * @note Size: 0x27C
 * @note Match: 100%
 *
 * Ground/ledge-probe search helper. `obj->sweep` owns the same
 * `track` descriptor documented across this cluster's siblings (`track->
 * 0x78` an indexed Vec3 array context passed to `GetIndexedElement`,
 * `track->0x7e` the current cursor, `track->0x80` its count, `track->0x94`
 * a 2nd, distinct loop-iteration count).
 *
 * 2 early-out paths, both ending in the same "fetch a track Vec3 and copy
 * it into `*pos` (a Vec copy), return 3" shape: one when the next
 * cursor position (`pathCursor + kind`) would run past `pathCount` (fetches the LAST element instead), one when there are no contacts (returns 0 with no fetch at all).
 *
 * Otherwise fetches path point `pathCursor + kind` into `*pos`, lazily
 * builds a per-node local-to-world transform the first time this object is
 * touched (`obj->0 & 0x2000` guard, same `average 4 corners via kHalf then
 * BuildNodeLocalToWorldMtx/RotatePoint` idiom as DispatchActorMovementState's
 * own case 33/UpdateTrajectoryFallbackSearchMovementState's sibling copies, reading the
 * model's first shape record, `link->recordTable[0]`), combines `obj->probeOffset` (the just-built
 * transformed Vec3) with `*pos` into a local Vec3, then probes each
 * of the sweep's contacts' nodes at that point
 * with `ProbeNodeGroundHeight`. A floor (1) or ceiling (2) hit moves `*pos` onto the
 * hit height less `obj->collisionRadius` and returns a classification from the hit
 * node's flags; anything else continues the loop; falling off the end
 * returns 0.
 */
s32 ProbePathGroundAhead(Actor *actor, ModelExtraData *obj, s32 kind, Vec *pos, void **hitOut) {
    MotionSweep *track = obj->sweep;
    u16 cursor = track->pathCursor;
    u16 count = track->pathCount;
    s32 nextIdx = cursor + kind;

    if (nextIdx >= (s32) count) {
        void *ctx = track->path;
        *pos = *(Vec *) GetIndexedElement(ctx, (count - 1));
        return 3;
    }

    if (track->contactCount > 0) {
        {
            void *ctx = track->path;
            *pos = *(Vec *) GetIndexedElement(ctx, nextIdx);
        }

        EnsureProbeOffset(actor, obj);

        {
            Vec vec;
            s32 i;
            GroundProbe probe;

            AddVec(&vec, &obj->probeOffset, pos);
            for (i = 0; i < track->contactCount; i++) {
                probe.node = track->contacts[i].node;
                probe.pos = vec;

                switch (ProbeNodeGroundHeight(&probe)) {
                case 1: {
                    if (hitOut != NULL) {
                        *hitOut = probe.node;
                    }

                    pos->x = probe.pos.x;
                    pos->y = probe.floorY - obj->collisionRadius;
                    pos->z = probe.pos.z;

                    if (!(vec.y - probe.floorY <= obj->collisionRadius)) {
                        continue;
                    }

                    return ((probe.node->flags & ACTOR_FLAG_PLATFORM) != 0) + 1;
                }
                case 2: {
                    if (hitOut != NULL) {
                        *hitOut = probe.node;
                    }

                    pos->x = probe.pos.x;
                    pos->y = probe.ceilY - obj->collisionRadius;
                    pos->z = probe.pos.z;

                    if (probe.node->flags & ACTOR_FLAG_PLATFORM) {
                        if (probe.ceilY - vec.y <= 0.75f) {
                            return 2;
                        }
                    } else {
                        if (probe.ceilY - vec.y <= 0.5f) {
                            return 1;
                        }
                    }
                    continue;
                }
                case 0:
                default:
                    continue;
                }
            }
        }

    }

    return 0;
}

/**
 * @note Address: 0x8001211C
 * @note Size: 0x560
 * @note Match: 100%
 *
 * Looks for a steppable collision node ahead of `actor`: the box of its extents
 * grown `reach` along its facing (rot[2]) is made the frame of a SweepQuery
 * (CollectSweepQueryNodes finds the nodes around a wider, 4 times larger box
 * grown half as far again) and each node found that touches the box is tested
 * by what it is (a box or a capsule against the corners, a sphere by the
 * distance to the box). The last steppable (flag 0x100) one is kept as the
 * extra data's supportNode, which starts out cleared. Returns whether there
 * is one.
 */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach) {
    ModelExtraData *extra = actor->extraData;
    SweepQuery query;
    AlignedMtx44 mtx;
    Vec corners[8];
    Vec *c;
    Vec scaledMin;
    Vec scaledMax;
    f32 grow;
    Actor *node;
    s32 hit;
    s32 i;

    EnsureProbeOffset(actor, extra);
    AddVec(&query.origin, &extra->probeOffset, &actor->pos);
    grow = 1.5f * reach;
    *&query.axes[0] = actor->rot[0];
    *&query.axes[1] = actor->rot[1];
    *&query.axes[2] = actor->rot[2];
    query.frameMin = actor->extentMin;
    query.frameMax.x = actor->extentMax.x;
    query.frameMax.y = actor->extentMax.y;
    query.frameMax.z = actor->extentMax.z + grow;
    BuildNodeLocalToWorldMtx(mtx.m, actor);
    ScaleVec(&scaledMin, &actor->extentMin, 4.0f);
    ScaleVec(&scaledMax, &actor->extentMax, 4.0f);
    scaledMax.z = actor->extentMax.z + grow;
    BuildAabbCorners(corners, &scaledMin, &scaledMax, mtx.m);
    query.boxMin.x = FLT_MAX;
    query.boxMin.y = FLT_MAX;
    query.boxMin.z = FLT_MAX;
    query.boxMax.x = -FLT_MAX;
    query.boxMax.y = -FLT_MAX;
    query.boxMax.z = -FLT_MAX;
    for (i = 0, c = corners; i < 8; i++, c++) {
        if (query.boxMin.x > c->x) {
            query.boxMin.x = c->x;
        }
        if (query.boxMin.y > c->y) {
            query.boxMin.y = c->y;
        }
        if (query.boxMin.z > c->z) {
            query.boxMin.z = c->z;
        }
        if (query.boxMax.x < c->x) {
            query.boxMax.x = c->x;
        }
        if (query.boxMax.y < c->y) {
            query.boxMax.y = c->y;
        }
        if (query.boxMax.z < c->z) {
            query.boxMax.z = c->z;
        }
    }
    query.hasToLocal = 0;
    if (CollectSweepQueryNodes(&query)) {
        ((ModelExtraData *) actor->extraData)->supportNode = NULL;
        query.frameMax.z = actor->extentMax.z + reach;
        BuildSweepQueryCorners(&query);
        TransformPoints(query.toWorld, query.frameCorners, query.frameCorners, 8);
        for (node = query.hits; node != NULL; node = node->listNext) {
            switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
            case 0:
            case 1:
                hit = TestNodeBoxVsCorners(node, query.frameCorners);
                break;
            case 3:
                hit = TestCapsuleNodeVsCorners(node, query.frameCorners);
                break;
            case 2:
                BuildSweepQueryToLocal(&query, (f32 *) query.toLocal, 0.0f, 1.0f);
                hit = TestSphereNodeVsBox(node, &query.frameMin, query.toLocal);
                break;
            }
            if (hit != 0 && (node->flags & ACTOR_FLAG_STEPPABLE)) {
                ((ModelExtraData *) actor->extraData)->supportNode = node;
            }
        }
        if (((ModelExtraData *) actor->extraData)->supportNode != NULL) {
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80011DD0
 * @note Size: 0x34C
 * @note Match: 100%
 *
 * How far along the actor's facing (rot[2]) the ground stays under it, as a
 * fraction of `reach`: the distance runs from its movement kind's distance
 * limit to that limit plus `reach`. Probes the point at the far end, then
 * bisects (four halvings, or three quarter steps when the far end is blocked
 * by a platform) toward the edge of the ground, a nearest octree surface or
 * an overhead surface deciding which side each probe falls on. Stores the
 * fraction in `dst` (0 when it comes out negative) and returns whether a
 * bisection ran.
 */
s32 FindGroundReachFraction(Actor *actor, ModelExtraData *extra, f32 *dst, f32 reach) {
    f32 distance;
    f32 step;
    f32 nearest;
    OctreeRoot *root;
    f32 span;
    f32 limit;
    s32 i;
    s32 result; /* FindSurfacesAboveAndBelow's bits, then the return value */
    f32 fraction;
    GroundProbe probe;

    limit = g_frogKindMovementParams[extra->modelKind].minBounceDist;
    span = reach + limit;
    /* Artificial: no-op cast, kept for register allocation. */
    ScaleAddVec(&probe.pos, &actor->rot[2], (f32) span, &actor->pos);
    root = g_scene->octree;
    if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0) {
        nearest = -FLT_MAX;
    }
    result = FindSurfacesAboveAndBelow(&probe);
    if (result & 4) {
        if (probe.platformY < nearest) {
            step = 0.5f;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step / 2.0f;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, &actor->rot[2], distance, &actor->pos);
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) != 0) {
                    if (nearest < probe.pos.y) {
                        fraction += step;
                    } else {
                        fraction -= step;
                    }
                } else {
                    fraction += step;
                }
            }
            result = 1;
        } else if ((result & 2) && probe.ceilY - probe.pos.y <= 0.6f) {
            step = 0.5f;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step / 2.0f;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, &actor->rot[2], distance, &actor->pos);
                if (FindSurfacesAboveAndBelow(&probe) & 2) {
                    fraction -= step;
                } else {
                    fraction += step;
                }
            }
            result = 1;
        } else {
            result = 0;
            fraction = 0.75f;
            for (i = 0; i < 3; i++) {
                distance = fraction * span;
                ScaleAddVec(&probe.pos, &actor->rot[2], distance, &actor->pos);
                if (!(FindSurfacesAboveAndBelow(&probe) & 4)) {
                    result = 1;
                    break;
                }
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0 || !(nearest < probe.platformY)) {
                    fraction -= 0.25f;
                } else {
                    break;
                }
            }
            if (result) {
                f32 over = span * fraction - limit;

                if (over <= 0.0f) {
                    fraction = 0.0f;
                } else {
                    fraction = over / reach;
                }
            }
        }
    } else {
        step = 0.5f;
        fraction = step;
        for (i = 0; i < 4; i++) {
            step = step / 2.0f;
            ScaleAddVec(&probe.pos, &actor->rot[2], fraction * reach + limit, &actor->pos);
            if (FindFirstGroundHit(&probe) != 0) {
                fraction += step;
            } else {
                fraction -= step;
            }
        }
        result = 1;
    }
    *dst = fraction;
    return result;
}

/**
 * @note Address: 0x80011BA8
 * @note Size: 0x228
 * @note Match: 100%
 *
 * A ground/ledge-probe classifier: tries a handful of search helpers against `g_scene->octree`'s
 * collision context, then walks the `Actor` result list returned
 * by `CollectActorsAlongSweep` looking for the highest-Y steppable node
 * (`TestVerticalProbeVsActor`'s own `out.y`), then runs one more
 * search (`FindSurfacesAboveAndBelow`) whose 3-bit result mask can either return `1`
 * immediately (a hard "hazard" classification) or feed 2 more
 * best-so-far updates. The whole thing funnels into a single running
 * `best` (highest Y value seen) plus `code` (the classification to
 * return), gated at the very end by whether `actor`'s own Y sits in the
 * half-open `[best, best + 0.25f)` band - i.e. `code` is only
 * actually returned when `best` is a close, slightly-above match for the
 * actor's current Y; otherwise the whole search reports "no match" (-1).
 */
s32 FindGroundHeight(Actor *actor, ModelExtraData *obj, void **hitOut) {
    Actor *self = actor;
    GroundProbe probe;
    Actor *node[1];
    s32 bits;
    s32 code = -1;
    void *ctx;
    void *candidate;
    f32 best;

    probe.pos = self->pos;
    best = -FLT_MAX;
    ctx = g_scene->octree;

    candidate = CollectLeavesInBox(ctx, &obj->prevPos, &self->pos);
    if (candidate != NULL) {
        Plane *hit = FindNearestFaceInLeaves(ctx, candidate, &self->pos, NULL);
        if (hit != NULL && hit->normal.y < 0.0f) {
            code = 5;
        } else {
            /* FindSegmentFaceHitInLeaf (game/OctreeCollision.c) writes the
             * segment hit point here; only its Y is used. */
            Vec tmp;
            if (SegmentHitsLeafFaces(ctx, candidate, &obj->prevPos, &self->pos, &tmp) != 0) {
                best = tmp.y;
                code = 0;
            } else if (FindClosestGroundPlane(ctx, candidate, &self->pos, &best) != 0) {
                code = 0;
            }
        }
    }

    node[0] = CollectActorsAlongSweep(actor, &probe.pos, obj->collisionRadius);

    for (; node[0] != NULL; node[0] = node[0]->listNext) {
        if (node[0]->flags & ACTOR_FLAG_STEPPABLE) {
            Vec out;
            if (TestVerticalProbeVsActor(node[0], actor, &probe.pos, &out, 1.0f) != 0) {
                if (best < out.y) {
                    if (hitOut != NULL) {
                        *hitOut = node[0];
                    }
                    best = out.y;
                    code = 3;
                }
            }
        }
    }

    bits = FindSurfacesAboveAndBelow(&probe);

    if (bits & 1) {
        if (best < probe.floorY) {
            best = probe.floorY;
            code = 1;
        }
    }

    if (bits & 2) {
        if (obj->prevPos.y >= probe.ceilY) {
            return 1;
        }
    }

    if (bits & 4) {
        if (best < probe.platformY) {
            best = probe.platformY;
            if (probe.platformNode->flags & ACTOR_FLAG_PLATFORM_BOUNDED) {
                code = 4;
            } else {
                code = 2;
            }
        }
    }

    if (self->pos.y <= best && self->pos.y + 0.25f > best) {
        return code;
    }

    return -1;
}

/**
 * @note Address: 0x80011944
 * @note Size: 0x264
 * @note Match: 100%
 *
 * Ground lookup for `actor` that also reports a hit on the octree's own
 * surface (code 5) and stays inside the state `obj`'s reach: the octree gives
 * the starting height (or -1 when it holds nothing there), and the surface
 * face under `actor` is recorded in g_groundHitPlane when it is within
 * obj->collisionRadius and its normal's y is below 0.087155744f. Steppable nodes near `actor` (code 3), then the
 * ground probe's floor and ceiling (code 1) and platform (code 2) surfaces
 * replace it when higher and below the reach in obj+0xF0. Fails (-1) unless
 * the best height is at or above `actor`'s own and within 0.25f of it;
 * otherwise stores the height in `heightOut`, the node it came from in
 * `hitOut` (if not NULL) and returns the code.
 */
s32 FindGroundHeightWithOctree(Actor *actor, ModelExtraData *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    OctreeRoot *root;
    OctreeNode *leaves;
    Actor *node[1];
    Actor *hit;
    Plane *surface;
    GroundProbe probe;
    Vec hitPos;
    f32 best;
    f32 dist;
    Vec out;
    s32 bits;

    probe.pos = actor->pos;
    hit = NULL;
    code = 0;
    root = g_scene->octree;
    leaves = CollectLeavesInBox(root, &obj->prevPos, &probe.pos);
    if (leaves != NULL) {
        surface = FindNearestFaceInLeaves(root, leaves, &probe.pos, &dist);
        if (surface != NULL && fabsf(dist) < obj->collisionRadius && surface->normal.y < 0.087155744f) {
            g_groundHitPlane = surface;
            code = 5;
        }
        if (SegmentHitsLeafFaces(root, leaves, &obj->prevPos, &probe.pos, &hitPos) != 0) {
            best = hitPos.y;
        } else {
            FindClosestGroundPlane(root, leaves, &probe.pos, &best);
        }
    } else {
        code = -1;
        best = -FLT_MAX;
    }
    node[0] = CollectActorsAlongSweep(actor, &probe.pos, obj->collisionRadius);
    for (; node[0] != NULL; node[0] = node[0]->listNext) {
        if ((node[0]->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node[0], actor, &probe.pos, &out, 1.0f) != 0 &&
            best < out.y && out.y < obj->prevPos.y) {
            best = out.y;
            hit = node[0];
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && probe.ceilY < obj->prevPos.y && best < probe.ceilY) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if ((bits & 4) && probe.platformY < obj->prevPos.y && best < probe.platformY) {
        best = probe.platformY;
        code = 2;
    }
    if (((Actor *) actor)->pos.y <= best && 0.25f + ((Actor *) actor)->pos.y > best) {
        if (hitOut != NULL) {
            *hitOut = hit;
        }
        *heightOut = best;
        return code;
    }
    return -1;
}

/**
 * @note Address: 0x800117AC
 * @note Size: 0x198
 * @note Match: 100%
 *
 * Sibling of FindGroundHeightForActor that probes from `actor`'s own position and takes
 * the floor, ceiling and platform surfaces of the ground probe when they lie
 * below the reach in `obj` (+0xF0) and above the best height so far. Stores
 * the height found in `heightOut`, gives the node it came from to `hitOut`
 * (if not NULL) and returns the kind of surface found.
 */
s32 FindGroundHeightFromActorPos(Actor *actor, ModelExtraData *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    Actor *node;
    Actor *hit;
    GroundProbe probe;
    f32 best;
    Vec out;
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = actor->pos;
    if (FindNearestNodeAndStoreResult(g_scene->octree, &probe.pos, &best) == 0) {
        code = -1;
        best = -FLT_MAX;
    }
    node = CollectActorsAlongSweep(actor, &probe.pos, obj->collisionRadius);
    for (; node != NULL; node = node->listNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos, &out, 1.0f) != 0 &&
            best < out.y && out.y < obj->prevPos.y) {
            best = out.y;
            hit = node;
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && probe.ceilY < obj->prevPos.y && best < probe.ceilY) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if ((bits & 4) && probe.platformY < obj->prevPos.y && best < probe.platformY) {
        best = probe.platformY;
        code = 2;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    *heightOut = best;
    return code;
}

/**
 * @note Address: 0x80011624
 * @note Size: 0x188
 * @note Match: 100%
 *
 * Sibling of FindGroundHeight: the height of the ground under `pos` for `actor`
 * (`obj` holds its reach: +0x80 for the node search, +0xF0 as the highest a
 * steppable surface may be). Starts from the octree's nearest surface
 * (-1 when there is none), then takes the highest steppable node below that
 * reach, then the floor and the ceiling of the ground probe when they are
 * within half a unit of the current height. Stores the height back in
 * pos->y, gives the node the result came from to `hitOut` (if not NULL) and
 * returns the kind of surface found.
 */
s32 FindGroundHeightForActor(Actor *actor, ModelExtraData *obj, Vec *pos, Actor **hitOut) {
    s32 code;
    Actor *node;
    Actor *hit;
    GroundProbe probe;
    f32 best;
    Vec out;
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = *pos;
    if (FindNearestNodeAndStoreResult(g_scene->octree, &probe.pos, &best) == 0) {
        code = -1;
        best = -FLT_MAX;
    }
    node = CollectActorsAlongSweep(actor, &probe.pos, obj->collisionRadius);
    for (; node != NULL; node = node->listNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos, &out, 1.0f) != 0 &&
            best < out.y && out.y < obj->prevPos.y) {
            best = out.y;
            hit = node;
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY && pos->y - probe.floorY < 0.5f) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && best < probe.ceilY && probe.ceilY - pos->y < 0.5f) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    pos->y = best;
    return code;
}

/**
 * @note Address: 0x80011598
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Copies the point of `actor`'s sweep path at the apex step into `dest` and
 * returns 1 when that step lies inside the path. With no apex recorded
 * (step -1) it copies the first point and returns 0; a step past the end
 * copies the last point and returns 0.
 */
s32 GetSweepPathApexPoint(Actor *actor, Vec *dest) {
    MotionSweep *tr = ((ModelExtraData *) actor->extraData)->sweep;
    s32 idx;
    s32 inPath = 0;

    idx = tr->apexStep;
    if (idx == -1) {
        idx = 0;
    } else if (idx >= tr->pathCount) {
        idx = tr->pathCount - 1;
    } else {
        inPath = 1;
    }

    *dest = *(Vec *) GetIndexedElement(tr->path, idx);

    return inPath;
}

/**
 * @note Address: 0x800114F4
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Puts `anim` back `rank` snapshots (at most one per eight sweep path
 * points it has covered): saves its current pose as the level's
 * fallbackSnapshot, rewinds the snapshot ring, and restores the pose it
 * gives back, marking the extra data with flag 0x80.
 */
void RewindActorSnapshot(Actor *anim, s32 rank) {
    ModelExtraData *extraData = anim->extraData;
    u32 raw = extraData->sweep->pathCursor;
    s32 maxRank = (raw >> 3) - 1;
    ActorSnapshot *slot;

    if (maxRank < 0) {
        maxRank = 0;
    }
    if (maxRank < rank) {
        rank = maxRank;
    }

    SaveActorSnapshot(&g_levelData->fallbackSnapshot, anim, extraData);
    RewindSnapshotRing(rank + 1);

    slot = AllocSnapshotRingSlot();
    if (slot != NULL) {
        RestoreActorSnapshot(slot, anim, extraData);
        extraData->flags |= MODEL_REWOUND;
    }
}

/**
 * @note Address: 0x8001149C
 * @note Size: 0x58
 * @note Match: 100%
 *
 * The snapshot rank to rewind `actor` by, given a wanted `rank`: -1 when it
 * is out of range (one snapshot is kept per eight points along the sweep
 * path) or when fewer than 0x78 path points are left; otherwise `rank`, but
 * at least 0xF snapshots short of the oldest.
 */
s32 PickRewindRank(Actor *actor, s32 rank) {
    s32 max;
    s32 want;
    u16 cursor;
    MotionSweep *sweep;

    want = rank;
    sweep = ((ModelExtraData *) actor->extraData)->sweep;
    cursor = sweep->pathCursor;
    max = ((cursor >> 3U) & 0x1FFF) - 1;
    if ((max < 0) || (max <= want)) {
        return -1;
    }
    if ((sweep->pathCount - cursor) < 0x78) {
        return -1;
    }
    if ((max - want) < 0xF) {
        want = max - 0xF;
    }
    return want;
}

/**
 * @note Address: 0x80011418
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Points the texture of the first primitive of `obj`'s model record 2 at
 * the model's texture for its preset's throw kind (the model's first
 * texture plus the kind), when it has a preset. `actor` is unused.
 */
void SetThrowKindTexture(Actor *actor, ModelExtraData *obj) {
    PlayerKindPreset *preset = obj->preset;

    if (preset != NULL) {
        s32 texId = obj->link->recordTable[2]->firstPrimitive.textureId;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, texId);

        if (slot != NULL && slot->itemCount != 0) {
            slot->items->texIndex = (preset->energy + obj->firstTexIndex);
        }
    }
}

/* Stroke play (level mode 3): puts scene view 2 behind the frog sinking into
 * the hole - two units back along its approach - looking at it. */
static void StartHoleCompletionCamera(Actor *actor, ModelExtraData *obj) {
    Actor *other = obj->supportNode;
    Scene *scene = g_scene;
    Vec delta;
    SceneView *fx;

    if (other == NULL) {
        ScaleAddVec(&delta, &obj->wallNormal, 2.0f, &actor->pos);
    } else {
        ComputeNormalizedXZDelta(&delta, &other->pos, &actor->pos);
        ScaleAddVec(&delta, &delta, 2.0f, &actor->pos);
    }

    CopySceneSlotView(scene, 2, 0);
    fx = ActivateSceneView(scene, 2);
    SetSceneViewFollowTarget(fx, actor, 0.0f, 0.4f, 0.0f);
    SetVec3(&fx->camera.eye, delta.x, 0.8f + delta.y, delta.z);
    SetSceneCameraLookAt(&fx->camera, &fx->camera.eye, &actor->pos, &g_unitAxes[1]);
    fx->status = 4;
}

/**
 * @note Address: 0x800112CC
 * @note Size: 0x14C
 * @note Match: 100%
 *
 * The out-of-line copy of SnapToAttachPoints. Returns whether host's
 * attach points were available.
 */
s32 SnapActorToAttachPoints(Actor *host, Actor *actor) {
    return SnapToAttachPoints(host, actor);
}
