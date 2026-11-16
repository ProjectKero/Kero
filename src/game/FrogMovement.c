#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Planet.h"
#include "game/ActorCode.h"
#include "game/FrogMovement.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/GameState.h"
#include "game/ChampionLevel.h"
#include "game/ActorSnapshot.h"
#include "game/IndexedElementArray.h"
#include "game/Actor.h"
#include "game/GroundProbe.h"
#include "game/CourseMeshCollision.h"
#include "game/Scene.h"
#include "game/SweepCollision.h"
#include "game/GroundHeightProbes.h"
#include "game/fabsf.h"
#include "game/MovementKindParams.h"
#include "game/PsVec.h"
#include "game/ModelExtraData.h"
#include "game/ActorPool.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/SweepQuery.h"
#include "game/Mtx44.h"
#include "game/SoundPlayback.h"
#include "game/FrogEffects.h"
#include "game/UnitAxes.h"
#include "game/LocalizedText.h"
#include "game/ShapeSkinning.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/KeroVM.h"
#include "game/ProjectileSweep.h"
#include "game/ResolvedCourseHandle.h"
#include "game/TouchMammothEventChild.h"
#include "game/DispatchActorHit.h"
#include "game/SceneViewCameras.h"
#include "game/GetActorWorldBounds.h"
#include "game/Animation.h"
#include "game/MotionSweep.h"
#include "game/SceneCamera.h"
#include "game/PadRumble.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/KeroNatives.h"
#include "game/Fly.h"
#include "game/SaveSlotState.h"
#include "game/TrigPoly.h"
#include "game/FastSqrt.h"
#include "game/DrawItemList.h"
#include "game/MathConstants.h"
#include "game/AnimationNodeState.h"
#include "game/CourseMeshNode.h"
#include "game/ModelKeyLookup.h"
#include "game/PlaneOutcode.h"
#include "game/ShapeRecord.h"
#include "game/ShotMeter.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/ItemId.h"
#include "game/ModelAnim.h"
#include "game/FrogKind.h"

/* Offers the sweep's state to SimulateProjectileLanding; when it accepts, collects the
 * sweep's contacts and clears pathCursor. Returns whether it was accepted. */
static inline s32 TryCollectMotionSweep(MotionSweep *sweep) {
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
        sweep->pathCursor = 0;
        return 1;
    }
    return 0;
}

/* Puts `actor` on `host`'s first three attach points: at point 0, its
 * forward axis (rot[2]) from point 1 to point 2, and its other axes squared
 * up against host's rot[0]. Returns 0 and changes nothing when
 * GetAttachPointPositions reports no points. */
static inline s32 SnapToAttachPoints(Actor *host, Actor *actor) {
    u16 nodes[3] = {0, 1, 2};
    Vec out[3];

    if (GetAttachPointPositions(host, 3, nodes, out, 0) != 0) {
        actor->pos = out[0];
        ComputeNormalizedDelta(&actor->rot[2], &out[1], &out[2]);
        CrossVec(&actor->rot[2], &host->rot[0], &actor->rot[1]);
        NormalizeVec3(&actor->rot[1]);
        CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
        return 1;
    }
    return 0;
}

/* Fills the extra data's world-space probe offset the first time a state
 * needs it: the midpoint of the model's first record's bounds (min at +0,
 * max at +0x10), rotated by the actor's local-to-world matrix. */
static inline void EnsureProbeOffset(Actor *actor, ModelExtraData *obj) {
    if (!(obj->flags & MODEL_PROBE_OFFSET)) {
        ShapeRecord *shape;
        Mtx44 mtx;
        obj->flags |= MODEL_PROBE_OFFSET;
        shape = obj->link->recordTable[0];
        MidpointVec(&obj->probeOffset, &shape->min, &shape->max);
        BuildNodeLocalToWorldMtx(mtx, actor);
        RotatePoint(&obj->probeOffset, &obj->probeOffset, mtx);
    }
}

/* Steps the sweep's path cursor (eight points per call) and returns the
 * path point it lands on; `*atEnd` is set when the cursor is already past
 * the last point (the last point is returned). Stepping also: promotes bit
 * 4 of the flags to bit 1 once the point is at or below the actor's height,
 * points moveDir at the point when it is far enough away in the XZ plane,
 * and sets the velocity to reach the point from prevPos in `dt` seconds. */
static inline Vec *AdvanceTrackCursor(Actor *actor, ModelExtraData *obj, f32 dt, s32 *atEnd) {
    u16 cursor;
    s32 count;
    Vec *nodes;
    IndexedElementArray *desc;
    MotionSweep *track;
    Vec *node;

    track = obj->sweep;
    desc = track->path;
    count = desc->count;
    nodes = (Vec *) desc->data;
    cursor = track->pathCursor;
    *atEnd = 0;
    if ((s32) cursor >= count) {
        *atEnd = 1;
        node = &nodes[count - 1];
    } else {
        track->pathCursor = cursor + 8;
        node = &nodes[cursor];
        if (obj->flags & MODEL_RISING) {
            if (node->y <= actor->pos.y) {
                obj->flags = (obj->flags & ~MODEL_RISING) | MODEL_FALLING;
            }
        }
        {
            Vec delta;
            SubVecXZ(&delta, node, &obj->prevPos);
            if (NormalizeVec3(&delta) > 1e-07f) {
                obj->moveDir = delta;
            }
        }
        SubScaleVec(&obj->velocity, node, &obj->prevPos, 1.0f / dt);
    }
    return node;
}

/* AdvanceTrackCursor with the roles of its results swapped: returns whether
 * the cursor was already past the last point and stores the point in
 * `*nodeOut`. */
static inline s32 AdvanceTrackCursorAtVia(Actor *actor, ModelExtraData *obj, f32 dt, Vec **nodeOut, Vec *delta) {
    u16 cursor;
    s32 count;
    Vec *nodes;
    IndexedElementArray *desc;
    MotionSweep *track;
    Vec *node;
    s32 atEnd;

    track = obj->sweep;
    desc = track->path;
    count = desc->count;
    nodes = (Vec *) desc->data;
    cursor = track->pathCursor;
    atEnd = 0;
    if ((s32) cursor >= count) {
        atEnd = 1;
        node = &nodes[count - 1];
    } else {
        track->pathCursor = cursor + 8;
        node = &nodes[cursor];
        if (obj->flags & MODEL_RISING) {
            if (node->y <= actor->pos.y) {
                obj->flags = (obj->flags & ~MODEL_RISING) | MODEL_FALLING;
            }
        }
        SubVecXZ(delta, node, &obj->prevPos);
        if (NormalizeVec3(delta) > 1e-07f) {
            obj->moveDir = *delta;
        }
        SubScaleVec(&obj->velocity, node, &obj->prevPos, 1.0f / dt);
    }
    *nodeOut = node;
    return atEnd;
}

/* AdvanceTrackCursorAtVia with its own scratch vector. */
static inline s32 AdvanceTrackCursorAt(Actor *actor, ModelExtraData *obj, f32 dt, Vec **nodeOut) {
    Vec delta;

    return AdvanceTrackCursorAtVia(actor, obj, dt, nodeOut, &delta);
}

/* The direction of the track segment the cursor is on: from the previous
 * node to the node at the cursor (the first segment while the cursor is
 * still at the start). */
static inline void TrackSegmentDirection(ModelExtraData *obj, Vec *out) {
    MotionSweep *track = obj->sweep;
    Vec *nodes = (Vec *) track->path->data;
    u16 cursor = track->pathCursor;
    if (cursor == 0) {
        SubVec(out, &nodes[1], &nodes[0]);
    } else {
        SubVec(out, &nodes[cursor], &nodes[cursor - 1]);
    }
}

/* A ground plane: normal . p + d = 0. FindNearestNodeAndCacheResult returns one
 * (as a void *) for the ground under a point. */
typedef struct GroundPlane {
    Vec normal; /* 0x00 */
    f32 d;      /* 0x0C */
} GroundPlane;

/* Aims the frog's motion sweep from its position along moveDir at `angle`,
 * with the speed that carries it `radius` away; nonzero when the sweep found
 * a landing. */
static inline s32 LaunchSweepAlongMoveDir(Actor *actor, ModelExtraData *obj, f32 radius, f32 angle) {
    MotionSweep *marker = obj->sweep;

    marker->angle = angle;
    marker->speed = CalcProjectileSpeed(radius, angle, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
    return TryCollectMotionSweep(marker);
}

/* Hops the frog along moveDir at `angle`, a random distance in
 * [base, base + spread) away, and switches to MOVEMENT_POSE_LAUNCH when the
 * hop finds a landing. Returns whether it did. */
static inline s32 LaunchRandomHop(Actor *actor, ModelExtraData *obj, f32 angle, f32 spread, f32 base) {
    if (LaunchSweepAlongMoveDir(actor, obj, spread * MTRandomFloat() + base, angle)) {
        SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
        return 1;
    }
    return 0;
}

Plane *g_groundHitPlane;

f32 g_groundMoveDamping = 0.975f;

/* The pair of attach points {3, 4} that mark the track segment an actor follows. */
u16 g_trackSegmentPoints[2] = {3, 4};

/* The two skeleton points GetAttachPointPositions reports for
 * g_trackSegmentPoints, and `dir`, the normalized direction between them.
 * Once that direction is taken, the points are reused as scratch: `to` for
 * the target direction, `from` for the turn axis. */
typedef struct AttachPointSpan {
    Vec from;
    Vec to;
    Vec dir;
} AttachPointSpan;

/* Turns the actor's orientation basis (actor->rot) by the rotation that
 * takes the direction between its two track-segment attach points onto the
 * direction of the track segment the cursor (track + 0x7E) is on: from the
 * previous node to the cursor's node, the first segment while the cursor is
 * still at the start. Returns FALSE, turning nothing, when that segment is
 * degenerate. */
static inline BOOL AlignActorToTrackSegment(Actor *actor, ModelExtraData *obj) {
    MotionSweep *track = obj->sweep;
    Vec *nodes = (Vec *) track->path->data;
    AttachPointSpan span;
    Mtx44 rotMtx;
    u16 cursor;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    cursor = track->pathCursor;
    if (cursor == 0) {
        SubVec(&span.to, &nodes[1], &nodes[0]);
    } else {
        Vec *prev = &nodes[cursor - 1];

        SubVec(&span.to, &nodes[cursor], prev);
    }
    if (NormalizeVec3(&span.to) < 1e-07f) {
        return FALSE;
    }
    CrossVec(&span.dir, &span.to, &span.from);
    NormalizeVec3(&span.from);
    AxisAngleToMtx44(rotMtx, &span.from, ArcCosPoly(DotVec(&span.dir, &span.to)));
    TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    return TRUE;
}

/* The same turn, but toward the direction the actor has just moved: from
 * where the actor was at the start of this frame (prevPos) to where it is now.
 * Returns FALSE, turning nothing, when the actor has not moved. */
static inline BOOL AlignActorToMotion(Actor *actor, ModelExtraData *obj) {
    AttachPointSpan span;
    Mtx44 rotMtx;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    SubVec(&span.to, &actor->pos, &obj->prevPos);
    if (NormalizeVec3(&span.to) < 1e-07f) {
        return FALSE;
    }
    CrossVec(&span.dir, &span.to, &span.from);
    NormalizeVec3(&span.from);
    AxisAngleToMtx44(rotMtx, &span.from, ArcCosPoly(DotVec(&span.dir, &span.to)));
    TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    return TRUE;
}

/* The movement states keep the actor's orientation basis in actor->rot:
 * rot[1] is the ground normal (up), rot[2] the facing direction, and
 * rot[0] = rot[1] x rot[2] the side axis. These two helpers re-seat that
 * basis on a new ground normal. */

/* The normal comes from a ground node's plane: the side axis is node x
 * facing (falling back to node x old normal when that degenerates), and
 * facing is rebuilt as side x node. */
static inline void SeatActorOnGroundNode(Actor *actor, Vec *normal) {
    CrossVec(normal, &actor->rot[2], &actor->rot[0]);
    if (NormalizeVec3(&actor->rot[0]) < 1e-07f) {
        CrossVec(normal, &actor->rot[1], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    CrossVec(&actor->rot[0], normal, &actor->rot[2]);
    NormalizeVec3(&actor->rot[2]);
    actor->rot[1] = *normal;
}

/* The normal is copied from the cached ground record's own basis (its
 * rot[1]); the side axis is then rebuilt from the new normal (falling back
 * to normal x normal when that degenerates), and facing from side x normal. */
static inline void SeatActorOnCachedGround(Actor *actor, Actor *cached) {
    actor->rot[1] = cached->rot[1];
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    if (NormalizeVec3(&actor->rot[0]) < 1e-07f) {
        CrossVec(&actor->rot[1], &actor->rot[1], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
    NormalizeVec3(&actor->rot[2]);
}

/* Is there a liquid surface at `pos` above the course mesh's ground there
 * (so the frog would be in the liquid, not on the ground)? The surface below
 * `pos` is preferred, the one above is used otherwise; `*out` receives its
 * height. Returns 0 when neither qualifies. */
static inline s32 LiquidAboveGround(Vec *pos, f32 *out) {
    GroundProbe probe;
    f32 nearest;

    if (FindNearestNodeAndStoreResult(g_scene->courseMesh, pos, &nearest) == 0) {
        nearest = -FLT_MAX;
    }
    probe.pos = *pos;
    switch (FindLiquidSurface(&probe)) {
    case 1:
        if (probe.floorY > nearest) {
            *out = probe.floorY;
            return 1;
        }
        break;
    case 2:
        if (probe.ceilY > nearest) {
            *out = probe.ceilY;
            return 1;
        }
        break;
    case 3:
        if (probe.floorY > nearest) {
            *out = probe.floorY;
            return 1;
        }
        if (probe.ceilY > nearest) {
            *out = probe.ceilY;
            return 1;
        }
        break;
    }
    return 0;
}

/* The height of the liquid surface at `pos` (FindLiquidSurface): the one
 * below or the one above, and when both are found the one above unless it is
 * 0.6f or more above `pos`. With no liquid there it is `pos` itself. Uses
 * `probe` as scratch for the lookup. */
static inline f32 LiquidSurfaceAt(GroundProbe *probe, Vec *pos) {
    f32 bound;

    probe->pos = *pos;
    switch (FindLiquidSurface(probe)) {
    case 1:
        bound = probe->floorY;
        break;
    case 2:
        bound = probe->ceilY;
        break;
    case 3:
        if ((probe->ceilY - pos->y) < 0.6f) {
            bound = probe->ceilY;
        } else {
            bound = probe->floorY;
        }
        break;
    default:
        bound = pos->y;
        break;
    }
    return bound;
}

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

static void StartWallSplatCamera(Actor *actor, ModelExtraData *obj);
static void TiltTowardUpright(Actor *actor);
static void StandUpright(Actor *actor);

/* Meant to move the path cursor forward while the next node is closer to
 * `pos`. Bug: `cand` never advances, so every pass measures the first node
 * of the path; the second pass ties the first and stops the loop, and the
 * cursor never moves. SeekTrackCursorToActorHeight puts the cursor back on
 * the frog when it leaves the ground, so this has no visible effect. */
static inline void SeekNearestPathNode(MotionSweep *track, Vec *pos) {
    u16 cursor = track->pathCursor;
    u16 count = track->pathCount;
    Vec *cand = (Vec *) track->path->data;
    s32 idx;
    f32 best = FLT_MAX;

    for (idx = cursor; idx < count; idx++) {
        f32 distSq = SquareDistVec(cand, pos);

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
static inline void ApplyEnergyTexture(ModelExtraData *obj, PlayerKindPreset *owner) {
    DrawItemList *tex = GetTextureCacheSlot(g_renderState.texBindingCache, obj->link->recordTable[2]->firstPrimitive.textureId);

    if (tex != NULL && tex->itemCount != 0) {
        tex->items->texIndex = (owner->energy + obj->firstTexIndex);
    }
}

/* Whether the course launches the hop out of a liquid at the steeper angle (-60 degrees). */
static inline BOOL IsSteepHopOutCourse(void) {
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
 * -60 degrees, faster the faster it was sliding, and takes MOVEMENT_POSE_LAUNCH.
 * Returns whether the hop finds a landing. */
static inline BOOL HopOffGround(Actor *actor, ModelExtraData *obj) {
    f32 speed = ComputeDistance3D(&obj->moveVelocity.x) / 6.0f;

    if (speed > 1.0f) {
        speed = 1.0f;
    }
    JitterHeading(obj, 0.0f);
    return LaunchRandomHop(actor, obj, -DEG_TO_RAD(60.0f), 2.0f * speed, 1.0f);
}

/* Sweeps the probe box from the previous position to `pos` and lets the node
 * it hits react to the actor (DispatchActorHit, or TouchMammothEventChild for
 * an ACTOR_TYPE_MODEL node). Returns the node, or NULL when nothing was hit or an ACTOR_TYPE_ANIM_BLEND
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

/* Whether the actor is in MOVEMENT_POSE_GRABBED or MOVEMENT_POSE_CARRIED, the poses after which a movement state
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
 * it and takes MOVEMENT_POSE_WALL_SPLAT. */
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
 * put the actor in MOVEMENT_POSE_GRABBED or MOVEMENT_POSE_CARRIED) makes that node the support node, pushes the
 * actor back out of it and takes MOVEMENT_POSE_WALL_SPLAT. */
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

/* The wall splat's event and count: the course event (the scripts award a
 * small score and tire the frog unless a Frog Guard is up) and the player's
 * splat count (unless the round is ending), then the planet's splat sound at
 * the actor. */
static inline void AnnounceWallSplat(Actor *actor) {
    s32 markerIdx;

    if (!(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        StartCourseEvent(COURSE_EVENT_WALL_SPLAT, 0);
        AddPlayerSlotCounterDelta(PLAYER_COUNT_CRASHES, 1);
    }

    markerIdx = g_wallSplatSfxIds[GetCoursePlanetIndex()];
    if (markerIdx >= 0) {
        PlaySfxAtPositionB(markerIdx, &actor->pos, 100.0f);
    }
}

/* Rumbles the active player's pad for a wall splat and stops the sparkle trail. */
static inline void RumbleWallSplat(void) {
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
        Plane *fresh = FindNearestNodeAndCacheResult(g_scene->courseMesh, &actor->pos);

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
 * ground's surface, and either takes the frog into the liquid (EnterLiquid) or
 * seats the actor on the cached or nearest ground node. */
static inline void SettleOnGround(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 r = RefineActorGroundY(actor, obj, &actor->pos, obj->rootPos.z);

    if (r == REFINE_GROUND_NODE_FOUND) {
        obj->surface = g_scene->courseMesh->cachedKind;
    } else {
        obj->surface = 0;
    }
    if (r & 4) {
        EnterLiquid(actor, obj, dt);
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
 *
 * Switches the frog to movement pose `pose` (keeping the old one in
 * prevPose): resets animSpeed, clears the per-pose flags, sets
 * MODEL_POSE_SET so the new pose's handler runs its entry code, and starts
 * the pose's animation channel (zeroing rootDelta) where it has its own.
 * Poses also set their flags (MODEL_ANIM_HOLD, RISING, FALLING, LANDED) and
 * animation times; LAUNCH and LAUNCH_LOCKED play SFX_LANDING_BOUNCE, and
 * CARRIED and TUBE release a fly the frog was holding (ReleaseFly).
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
        newPhase = FROG_ANIM_STAND;
        break;
    case MOVEMENT_POSE_LAUNCH_LOCKED:
        PlaySfxAtPositionB(SFX_LANDING_BOUNCE, &actor->pos, 100.0f);
        newPhase = FROG_ANIM_JUMP;
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        break;
    case MOVEMENT_POSE_FLY_RISING:
        flags |= MODEL_RISING;
        break;
    case MOVEMENT_POSE_FLY_FALLING:
        flags |= MODEL_FALLING;
        break;
    case MOVEMENT_POSE_CARRIED:
    case MOVEMENT_POSE_TUBE: {
        Actor *node = sub->supportNode;
        if (node != NULL && node->type == ACTOR_TYPE_ANIM_BLEND &&
            node->subtype == ACTOR_CODE_FLY) {
            ReleaseFly(node);
        }
        break;
    }
    case MOVEMENT_POSE_LAND_PATH_END:
        SeekAnimChannel(actor, FROG_ANIM_JUMP, 0x443);
        flags |= MODEL_ANIM_HOLD | MODEL_LANDED;
        break;
    case MOVEMENT_POSE_LAND_PROBED:
        SeekAnimChannel(actor, FROG_ANIM_JUMP, 0x400);
        flags |= MODEL_ANIM_HOLD | MODEL_LANDED;
        break;
    case MOVEMENT_POSE_LAVA_BOUNCE:
        flags |= MODEL_RISING;
        if (sub->animIndex != FROG_ANIM_HOT) {
            newPhase = FROG_ANIM_HOT;
        }
        break;
    case MOVEMENT_POSE_LAUNCH:
        SeekAnimChannel(actor, FROG_ANIM_JUMP, 0x50C);
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        PlaySfxAtPositionB(SFX_LANDING_BOUNCE, &actor->pos, 100.0f);
        break;
    case MOVEMENT_POSE_SKID:
        sub->stateTime = 0.0f;
        /* fallthrough */
    case MOVEMENT_POSE_SLIP_300:
    case MOVEMENT_POSE_SLIDE_SLOPE:
    case MOVEMENT_POSE_HALFPIPE:
    case MOVEMENT_POSE_SLIP_700:
        newPhase = FROG_ANIM_ROLL_V;
        break;
    case MOVEMENT_POSE_DESCEND_PROBING:
        flags |= MODEL_ANIM_HOLD | MODEL_FALLING;
        break;
    case MOVEMENT_POSE_SPLASH_DOWN:
        flags |= MODEL_ANIM_HOLD;
        newPhase = FROG_ANIM_JUMP_SWIM;
        sub->stateTime = 0.0f;
        break;
    case MOVEMENT_POSE_LAVA_DROP:
        flags |= 1;
        break;
    case MOVEMENT_POSE_SWIM:
        flags |= MODEL_ANIM_HOLD;
        newPhase = FROG_ANIM_SWIM;
        break;
    case MOVEMENT_POSE_HOP_OUT:
        newPhase = FROG_ANIM_SWIM_UP;
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        break;
    case MOVEMENT_POSE_HOP_OUT_RISE:
        flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        SeekAnimChannel(actor, FROG_ANIM_SWIM_UP, 0x1F4);
        break;
    case MOVEMENT_POSE_LANDING_SEARCH:
        flags |= MODEL_ANIM_HOLD;
        break;
    case MOVEMENT_POSE_WALL_SPLAT:
        flags |= MODEL_ANIM_HOLD;
        newPhase = FROG_ANIM_CRASH;
        break;
    case MOVEMENT_POSE_PUTT:
        flags |= MODEL_CATAPULT_HIT;
        newPhase = FROG_ANIM_PUTT_JUMP;
        break;
    case MOVEMENT_POSE_CATAPULT_STRIKE:
        flags |= MODEL_CATAPULT_HIT;
        /* fallthrough */
    case MOVEMENT_POSE_CATAPULT_READY:
        flags |= MODEL_ANIM_HOLD;
        newPhase = FROG_ANIM_SHOT_JUMP;
        break;
    case MOVEMENT_POSE_ACTION_ANIM:
        flags |= MODEL_ANIM_HOLD;
        newPhase = FROG_ANIM_DIVE;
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
 *
 * Starts the frog's normal shot along `sweep`: the bounces it gets are the
 * preset's plus a random bit, the sweep's speed is scaled by the meter's
 * power and the path is simulated (SimulateSweepPath).
 */
void StartFrogShot(Actor *actor, MotionSweep *sweep, ShotMeter *meter) {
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
 *
 * Starts a putt (LEVEL_FLAG_PUTT) along `sweep`: as StartFrogShot, but the
 * frog gets only a random bit of bounces and the sweep then flies at a
 * tenth of its speed.
 */
void StartPutt(Actor *actor, MotionSweep *sweep, ShotMeter *meter) {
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
 *
 * Launches the frog from where it is at `speed` and `angle` along its
 * sweep's direction, as the gadgets that throw it do: the bounces it gets are
 * the preset's plus a random bit, the path is simulated and the frog takes
 * pose LAUNCH (LAUNCH_LOCKED when `flag` is set; every caller passes 0).
 * Super Spring is used up and LEVEL_FLAG_PUTT cleared.
 */
void LaunchFrog(Actor *actor, s32 flag, f32 speed, f32 angle) {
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
    g_levelData->flags &= ~LEVEL_FLAG_PUTT;
}
/**
 * @note Address: 0x80021FE8
 * @note Size: 0x120
 *
 * Starts the frog's weak shot (power under 0.25) as a random lob along
 * `sweep`, with no bounces: its direction turned up to 22.5 degrees either
 * way, an angle of 70 to 80 degrees and a speed that carries it 1.5 to 2.5
 * units (CalcProjectileSpeed).
 */
void StartRandomLob(Actor *actor, MotionSweep *sweep) {
    ModelExtraData *extra = actor->extraData;
    AlignedMtx44 rot;

    extra->bounceCount = 0;
    extra->bounceLimit = 0;
    extra->sweep = sweep;
    extra->prevPos = actor->pos;
    RotYToMtx44(rot.m, DEG_TO_RAD(45.0f * (MTRandomFloat() - 0.5f)));
    RotatePoint(&extra->moveDir, &sweep->anchor, rot.m);
    sweep->angle = -(DEG_TO_RAD(10.0f) * MTRandomFloat() + DEG_TO_RAD(70.0f));
    sweep->speed = CalcProjectileSpeed(1.5f + MTRandomFloat(), sweep->angle, extra->scale);
    SimulateSweepPath(sweep, 0);
}
/* Builds in `frame` the actor's basis re-seated on the ground under it: the
 * cached ground record's normal, or else the nearest ground node's. Returns
 * 2 for the cached record, 1 for a ground node and 0 when there is no
 * ground (`frame` is then partly unset). */
static inline s32 GroundFrameUnder(Actor *actor, ModelExtraData *extra, Vec *frame) {
    if (extra->contact == NULL) {
        Plane *node = FindNearestNodeAndCacheResult(g_scene->courseMesh, &actor->pos);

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
 *
 * Starts an actor on a jump toward `target`. The actor's basis is re-seated
 * on the ground it stands on (the cached ground record, or the nearest node
 * when there is none) and written back only if there is ground at all. The
 * launch angle and speed then follow from the rise over the flat distance,
 * the way a ballistic arc reaches that point: when the flat distance is
 * negligible the angle is the straight-up constant, and a speed below the
 * floor is raised to it. The actor then takes pose JUMP_TO_FLY.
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
            part->angle = -DEG_TO_RAD(89.0f);
            flat = TAN_1_DEG * vy;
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
 *
 * Launches the frog from where it is along `dir` at `speed`, as the gadgets
 * that fling it do (Tube, LaunchPad, DinoBird, Cloud): the sweep is aimed
 * flat along `dir` (AimSweepFromActor; `angle` is not used), and the bounces
 * it gets are the preset's plus a random bit, less one. When
 * SimulateProjectileLanding finds a landing it collects the contacts,
 * rewinds the track and the frog falls along it (FLY_FALLING): returns 1.
 * Otherwise returns 0.
 */
s32 LaunchFrogAlong(Actor *actor, Vec *dir, f32 speed, f32 angle) {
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
/* The active stocked item, or -1 while the level flags hold it back (0x08000000). */
static inline s32 GetActiveItem(u32 levelFlags) {
    return (levelFlags & LEVEL_FLAG_ITEM_HIDDEN) ? -1 : g_levelData->activeItem;
}

/**
 * @note Address: 0x80021620
 * @note Size: 0x3F8
 *
 * Tries to bounce the frog off the ground it just landed on; `surface` is
 * its surface state. Returns 1 when it bounces, 0 otherwise.
 *
 * First any energy the frog picked up is dropped (back to FROG_ENERGY_NORMAL,
 * the texture swapped as in ApplyEnergyTexture). No bounce under
 * LEVEL_FLAG_FORCE_ADVANCE, with De-Bouncer active, or once bounceCount
 * reaches bounceLimit. SURFACE_ROUGH, the slide and slope surfaces and
 * SURFACE_NO_BOUNCE_900 never bounce (SURFACE_SLIPPERY_300/700 do with Rock);
 * SURFACE_ROUGH_800 and SURFACE_SNOW bounce only the first time; SURFACE_OUT_OF_BOUNDS loses
 * the shot (LEVEL_FLAG_SHOT_LOST); SURFACE_BOUNCE_COUNTS_TWICE counts two.
 *
 * A bounce restarts the sweep from the frog with its speed scaled by 0.9
 * (level flag 1), 0.8 (Super Spring) or 0.5. It is rejected when the new
 * arc's end, or any non-liquid contact on it, is no further away in XZ than
 * the frog kind's minBounceDist. An accepted bounce plays SFX_LANDING_BOUNCE
 * (Wadsworth has his own).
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
        case SURFACE_OUT_OF_BOUNDS:
            g_levelData->flags |= LEVEL_FLAG_SHOT_LOST;
            return 0;
        case SURFACE_SNOW:
        case SURFACE_ROUGH_800:
            if (obj->bounceCount == 1) {
                break;
            }
            /* fallthrough */
        case SURFACE_ROUGH:
            return 0;
        case SURFACE_SLIPPERY_700:
        case SURFACE_SLIPPERY_300:
            if (GetActiveItem(g_levelData->flags) == ITEM_ROCK) {
                break;
            }
            /* fallthrough */
        case SURFACE_SLIDE_SLOPE:
        case SURFACE_HALFPIPE:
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
                    if (!(track->contacts[i].node->flags & ACTOR_FLAG_LIQUID)) {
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
 *
 * MOVEMENT_POSE_LAUNCH_LOCKED (never entered): the sibling of
 * UpdateStrikeTrajectoryMovementState without the entry sound. From animation
 * time 0xD8 it puts the track cursor level with the frog on the first frame,
 * walks the track one step, turns the heading onto the motion, is in flight
 * (FLY_RISING) from 0x14D on, and FindGroundHeightWithCourseMesh decides: a
 * downward-leaning face splats it (WALL_SPLAT), any other ground lifts it to
 * that height. Before 0xD8 it moves along its basis and creeps the cursor
 * forward while the next node is closer. Both end in the wall probe.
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
            s32 result = FindGroundHeightWithCourseMesh(actor, extra, &height, NULL);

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
 *
 * The frog's take-off (MOVEMENT_POSE_LAUNCH: after a launch by a gadget or
 * a landing bounce). Until animation time 0x50C the take-off animation's
 * root motion moves it and it creeps along its track (StepAlongPath). From
 * then on it follows the track: on the first frame the cursor is put at the
 * node level with the frog (SeekTrackCursorToActorHeight), each frame it
 * steps along and turns onto the segment, and from 0x580 it is in flight
 * (FLY_RISING). FindGroundHeightWithCourseMesh under it keeps it above the
 * ground; a downward-leaning face splats it (WALL_SPLAT). Walls are probed
 * last (ProbeForWall).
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
            result = FindGroundHeightWithCourseMesh(actor, obj, &height, NULL);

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

/* Aims the frog's hop off lava: from the actor along moveDir at 60 degrees
 * up, with the speed that carries it 2 + `distance` units (the
 * callers pass a random fraction). */
static inline void AimLavaBounceHop(MotionSweep *marker, f32 distance, ModelExtraData *obj, Actor *actor) {
    marker->speed = CalcProjectileSpeed(2.0f + distance, -DEG_TO_RAD(60.0f), obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
}

/* The shot is lost: the lava bounce run ends, the lost-shot flag is set, the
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
 *
 * The frog hops along its track after bouncing off lava
 * (MOVEMENT_POSE_LAVA_BOUNCE). While it is over lava and not above the
 * surface it follows the track; at the track's end it bounces again (as in
 * UpdateSplashDownMovementState: the fifth lava bounce ends the shot), else
 * walls are probed (ProbeForWall). Anywhere else it is an ordinary flight
 * (UpdateFlightMovementState).
 */
void UpdateLavaBounceMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec delta;
    u8 st[0x40];
    GroundProbe probe;
    GroundProbe floorProbe;
    GroundProbe landingProbe;
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(actor, dt);

    probe.pos = actor->pos;
    band = FindLiquidSurface(&probe);
    if (band != 0 && (probe.liquidNode->flags & ACTOR_FLAG_LAVA)) {
        bound = LiquidSurfaceAt(&floorProbe, &actor->pos);

        if (bound >= actor->pos.y) {
            s32 atEnd;
            Vec *node;

            atEnd = AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);
            actor->pos = *node;

            if (atEnd) {
                /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, MOVEMENT_POSE_LAND_PROBED);
                 * earlier ones play the bounce sounds, start the smoke puffs and
                 * steer along the stick. Without a stick direction (and always after
                 * the fifth) the bounce turns a random amount; then the frog hops off
                 * the surface (pose BOUNCE). */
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
                    StartSmokePuffs(&actor->pos, actor, 9999.9f);

                    if (GetStickWorldDirection(&stickDir) != 0) {
                        obj->moveDir = stickDir;
                        goto steered;
                    }
                }
                RotYToMtx44(rotMtx, DEG_TO_RAD(90.0f) * (MTRandomFloat() - 0.5f));
                RotatePoint(&obj->moveDir, &obj->moveDir, rotMtx);
steered:

                bound = LiquidSurfaceAt(&landingProbe, &actor->pos);
                if (actor->pos.y < bound) {
                    actor->pos.y = bound;
                }

                angle = MTRandomFloat();
                marker = obj->sweep;
                marker->angle = -DEG_TO_RAD(60.0f);
                AimLavaBounceHop(marker, angle, obj, actor);

                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_LAVA_BOUNCE);
                    StartCourseEvent(COURSE_EVENT_LAVA_BOUNCE, 0);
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

    UpdateFlightMovementState(actor, obj, dt);
}
/**
 * @note Address: 0x8001FA6C
 * @note Size: 0x6C8
 *
 * The frog flies off after a putt (MOVEMENT_POSE_PUTT): as
 * UpdateLockedLaunchTrajectoryMovementState, with an entry sound
 * (SFX_LANDING_BOUNCE, Wadsworth's own for him) and flight (FLY_RISING) from
 * animation time 0xE9 on.
 */
void UpdatePuttTrajectoryMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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
            s32 result = FindGroundHeightWithCourseMesh(actor, extra, &height, NULL);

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

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 *
 * Movement state of a frog jumping to a fly (MOVEMENT_POSE_JUMP_TO_FLY, set by StartJumpToFly
 * once the fly has held the frog for a second; supportNode is the fly). Runs
 * on animIndex (+0xBC):
 * - FROG_ANIM_STAND: the crouch. Plays the anim until poseParam reaches crouchDuration (0.7f), then
 *   switches to FROG_ANIM_FLY_JUMP (FROG_ANIM_JUMP when the sweep finds no landing), sets the sweep's landing and the
 *   jump is under way.
 * - FROG_ANIM_RUN_JUMP or FROG_ANIM_FLY_JUMP (the jump): until animTime (+0xB8) reaches 0xE9 the jump plays on
 *   as in default below. After that the frog follows its sweep path,
 *   testing what it passes (FindNodeHitBySweep/DispatchActorHit); reaching
 *   the fly, or dropping below where it started with a fly still targeted,
 *   eats it: SFX_EAT_FLY, EatFly, one more fly in the save slot's +0x8E count
 *   (Bottle Cap #19, "Fly", at 50), and the frog falls on (MOVEMENT_POSE_FLY_RISING, then
 *   MOVEMENT_POSE_FLY_FALLING). Missing it, it searches the path ahead for something to
 *   land on (TestPointVsActor/TestVerticalProbeVsActor) and re-levels.
 * - default: advances the anim and, from animTime 0xD8, moves the frog
 *   8 path points a frame along the sweep, turning it to face its motion.
 *
 * Leaving MOVEMENT_POSE_JUMP_TO_FLY without having eaten the fly releases it (ReleaseFly).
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
    case FROG_ANIM_STAND:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        obj->poseParam = obj->poseParam + dt;
        if (obj->poseParam >= obj->crouchDuration) {
            MotionSweep *marker;

            SwitchAnimChannel(actor, FROG_ANIM_FLY_JUMP);
            obj->flags &= ~(MODEL_LANDED | MODEL_FALLING);

            marker = obj->sweep;
            {
                obj->moveDir = marker->anchor;

                if (SimulateProjectileLanding(marker, &marker->landing, 0) == 0) {
                    SwitchAnimChannel(actor, FROG_ANIM_JUMP);
                } else {
                    CollectSweepHits(marker);
                }
            }
            marker->pathCursor = 0;
            obj->flags |= MODEL_ANIM_HOLD | MODEL_RISING;
        }
        break;

    case FROG_ANIM_RUN_JUMP:
    case FROG_ANIM_FLY_JUMP:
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
                    obj->animIndex = FROG_ANIM_RUN_JUMP;
                }
            } else {
                hitNode = FindSolidNodeAlongPathAhead(actor, obj, 0x18);

                if (hitNode != NULL) {
                    if (hitNode != obj->supportNode && (hitNode->flags & ACTOR_FLAG_STEPPABLE)) {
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
                            StandUpright(actor);
                            SetMovementPose(actor, MOVEMENT_POSE_LAND_PROBED);
                        }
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

/**
 * @note Address: 0x8001E15C
 * @note Size: 0xDC4
 *
 * The frog's flight along its shot track (FLY_RISING, then FLY_FALLING once
 * the cursor passes the apex). At the track's end it lands (LAND_PATH_END).
 * Otherwise FindGroundHeight decides: solid ground lands it (LAND_PATH_END),
 * a liquid splashes it down (SPLASH_DOWN; LAVA_DROP for lava while it plays
 * FROG_ANIM_HOT). With nothing under it, a wall the sweep hits splats it
 * (WALL_SPLAT, pushed back out of the wall). Else it looks 0x18 track points
 * ahead (FindSolidNodeAlongPathAhead, ProbePathGroundAhead): ground there
 * lands it where the probe found it (LAND_PROBED), a liquid ahead sends it
 * down its track probing (DESCEND_PROBING), and past the track's end a face
 * steeper than 75 degrees splats it (WALL_SPLAT), unless the face is a
 * hole's cup wall (SURFACE_CUP_WALL), where it keeps flying into the cup.
 */
void UpdateFlightMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 atEnd;
    Vec *node;
    Vec trajectoryPos;
    Vec start;
    Vec delta;

    obj->supportNode = obj->contact = obj->groundNode = NULL;
    atEnd = AdvanceTrackCursorAtVia(actor, obj, dt, &node, &delta);

    trajectoryPos = *node;

    if (atEnd) {
        actor->pos = trajectoryPos;
        StandUpright(actor);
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
        case GROUND_HEIGHT_COURSE_MESH:
        case GROUND_HEIGHT_FLOOR:
        case GROUND_HEIGHT_STEPPABLE_NODE:
            SetMovementPose(actor, MOVEMENT_POSE_LAND_PATH_END); return;
        case GROUND_HEIGHT_LAVA:
            if (obj->animIndex == FROG_ANIM_HOT) {
                SetMovementPose(actor, MOVEMENT_POSE_LAVA_DROP);
                return;
            }
            /* fallthrough */
        case GROUND_HEIGHT_LIQUID:
            SetMovementPose(actor, MOVEMENT_POSE_SPLASH_DOWN); return;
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
                        case PATH_GROUND_LIQUID:
                            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                            break;
                        }
                        return;
                    }

                    if (ACTOR_IS_PROBED_SOLID(((Actor *) hitNode)->flags)) {
                        switch (ProbePathGroundAhead(actor, obj, 0x18, &trajectoryPos, 0)) {
                        case PATH_GROUND_SOLID:
                            SetMovementPose(actor, MOVEMENT_POSE_LAND_PROBED);
                            break;
                        case PATH_GROUND_LIQUID:
                            SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                            break;
                        }
                    }
                    return;
                }
            }

            switch (ProbePathGroundAhead(actor, obj, 0x18, &trajectoryPos, 0)) {
            case PATH_GROUND_LIQUID:
            descend_probing:
                SetMovementPose(actor, MOVEMENT_POSE_DESCEND_PROBING);
                return;
            case PATH_GROUND_PAST_PATH_END: {
                CourseMeshNode *list;
                Plane *found;
                CourseMesh *courseMesh;
                f32 best;

                Vec *probe = &trajectoryPos;

                if (LiquidAboveGround(probe, &best) && best < actor->pos.y) {
                    goto descend_probing;
                }

                courseMesh = g_scene->courseMesh;
                found = NULL;
                list = CollectLeavesInBox(courseMesh, &actor->pos, &trajectoryPos);
                if (list != NULL) {
                    found = FindNearestFaceInLeaves(courseMesh, list, &trajectoryPos, NULL);
                }

                if (found != NULL) {
                    if ((courseMesh->cachedKind & SURFACE_TYPE_MASK) == SURFACE_CUP_WALL) {
                        return;
                    }
                    if (found->normal.y < COS_75_DEG) {
                        obj->wallNormal = found->normal;
                        obj->supportNode = NULL;
                        SetMovementPose(actor, MOVEMENT_POSE_WALL_SPLAT);
                        return;
                    }
                }
            }
            /* fallthrough */
            case PATH_GROUND_SOLID: {
                StandUprightInPose(actor, MOVEMENT_POSE_LAND_PROBED);
                break;
            }
            case PATH_GROUND_NO_HIT:
                break;
            }
        }
        }
    }
}
/* Drops the frog's movement input: no acceleration, no walk request. */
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

/* dst = a x b, CrossVec's sequence.
 * Artificial: a copy of CrossVec that declares `az` first, kept for register
 * allocation (AlignActorToGroundNormal's last cross product). */
static inline void CrossVecAzFirst(register Vec *a, register Vec *b, register Vec *dst) {
#ifdef __MWERKS__ // clang-format off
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
#else // clang-format on
    CrossVec(a, b, dst);
#endif
}

/* Finds the ground under the actor and, when it is a solid track, turns the actor's basis onto the
 * ground's normal; otherwise seats it on the ground by height. */
static inline void AlignActorToGroundNormal(ModelExtraData *extra, Actor *actor, Vec *normal) {
    Actor *hitTrack;

    extra->flags &= ~MODEL_CATAPULT_HIT;
    hitTrack = FindGroundUnderActor(actor, extra, &actor->pos, normal);

    if (hitTrack != NULL && (hitTrack->flags & ACTOR_FLAG_TABLE_ENTRY)) {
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

/* Plays the landing sound for the surface the actor landed on. */
static inline void PlayLandingSfx(Actor *actor, u16 surface) {
    s32 sel = surface & SURFACE_TYPE_MASK;
    s32 code = 0;

    switch (sel) {
    case SURFACE_BOUNCE_COUNTS_TWICE:
        code = 1;
        break;
    case SURFACE_OUT_OF_BOUNDS:
        if (GetCoursePlanetIndex() == PLANET_LAVATRON) {
            code = -1;
        } else {
            code = 2;
        }
        break;
    case SURFACE_SNOW:
    case SURFACE_ROUGH_800:
    case SURFACE_ROUGH:
        PlaySfxAtPositionB(SFX_LAND_ROUGH_GROUND, &actor->pos, 100.0f);
        /* fallthrough */
    case SURFACE_SLIPPERY_700:
    case SURFACE_NO_BOUNCE_900:
    case SURFACE_SLIPPERY_300:
    case SURFACE_SLIDE_SLOPE:
    case SURFACE_HALFPIPE:
        code = -1;
        break;
    }

    if (code == 0 && (s32) g_levelData->courseIndex == COURSE_TECHTRON_2) {
        PlaySfxAtPositionB(SFX_TECHTRON_LAND_COURSE_11, &actor->pos, 100.0f);
    } else if (code >= 0) {
        s32 table = g_landingSurfaceSfxIds[code][GetCoursePlanetIndex()];
        if (table >= 0) {
            PlaySfxAtPositionB(table, &actor->pos, 100.0f);
        }
    }
}

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 *
 * The frog has landed (LAND_PROBED, LAND_PATH_END). On entry it ends a lava
 * bounce run that has not used up its bounces. Until animation time 0x4A7 it
 * keeps following its track (taking a steppable node within 0.25 of its top
 * as its contact, splatting on a wall), stays on the ground under it, seats
 * itself from 0x443 on, and on course mesh ground starts sliding on the slide
 * surfaces and plays the touch-down sound once (Wadsworth has his own). From
 * 0x4A7 it aligns to the ground and picks what comes next: LAVA_SINK after
 * more than four lava bounces, else another bounce (TryLandingBounce, pose
 * LAUNCH, dust on the first), else a slide or skid by surface, else
 * ChooseGroundPose. Rough ground raises dust.
 */
void UpdateLandingMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec probePos;
    Vec spos;
    Vec normal; /* FindGroundUnderActor's surface normal */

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

        if (FindGroundHeight(actor, extra, 0) == GROUND_HEIGHT_COURSE_MESH) {
            s32 sel;

            extra->surface = g_scene->courseMesh->cachedKind;
            sel = extra->surface & SURFACE_TYPE_MASK;
            if (sel == SURFACE_SLIPPERY_300 || sel == SURFACE_SLIPPERY_700 || sel == SURFACE_HALFPIPE) {
                /* keep half the stored velocity's component along the facing (the s32 casts keep the ?: an int: enum operands compile differently) */
                MoveAlongFacingInPose(actor, extra, DotVec(&actor->rot[2], &extra->velocity) / 2.0f,
                                      (sel == SURFACE_SLIPPERY_300) ? (s32) MOVEMENT_POSE_SLIP_300 : ((sel == SURFACE_SLIPPERY_700) ? (s32) MOVEMENT_POSE_SLIP_700 : (s32) MOVEMENT_POSE_HALFPIPE));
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

            PlayLandingSfx(actor, extra->surface);

            if (hitEvent != 0) {
                SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
                if (extra->bounceCount == 1) {
                    StartDustCloud(actor, 0.2f);
                }
            } else {
                u16 surfaceState = extra->surface;
                s32 surface = surfaceState & 0xFF00;

                if (surface == SURFACE_SLIDE_SLOPE) {
                    ProjectToPlaneVec(&extra->moveVelocity, &extra->velocity, &g_scene->courseMesh->cachedPlane.normal);
                    ClearMoveInput(extra);
                    SetMovementPose(actor, MOVEMENT_POSE_SLIDE_SLOPE);
                } else if (surface == SURFACE_SLIPPERY_300 || surface == SURFACE_SLIPPERY_700 || surface == SURFACE_HALFPIPE || SURFACE_GRIP(surfaceState) < 0) {
                    /* keep half the stored velocity's component along the facing */
                    f32 along = DotVec(&actor->rot[2], &extra->velocity);

                    MoveAlongFacingInPose(actor, extra, along / 2.0f, surface == SURFACE_SLIPPERY_300 ? MOVEMENT_POSE_SLIP_300 : surface == SURFACE_SLIPPERY_700 ? MOVEMENT_POSE_SLIP_700 : surface == SURFACE_HALFPIPE ? MOVEMENT_POSE_HALFPIPE : MOVEMENT_POSE_SKID);
                } else {
                    ChooseGroundPose(actor, extra);
                }

                if (surface == SURFACE_ROUGH || surface == SURFACE_ROUGH_800) {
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

/* Whether `face` exists and is at least 45 degrees steep. */
#define IS_STEEP_FACE(face) ((face) != NULL && (face)->normal.y <= COS_45_DEG)

/* Launches `actor` off the nearest steep face within half a unit of it, as
 * LaunchRandomHop does with no angle. Returns 1 once launched. */
static inline s32 LaunchOffNearbyLedge(Actor *actor, ModelExtraData *obj, CourseMesh *courseMesh, Vec *boxMin, Vec *boxMax) {
    CourseMeshNode *boxList = CollectLeavesInBox(courseMesh, boxMin, boxMax);
    if (boxList != NULL) {
        f32 ledgeDist;
        Plane *ledge = FindNearestFaceInLeaves(courseMesh, boxList, &actor->pos, &ledgeDist);
        if (ledge != NULL) {
            if (IS_STEEP_FACE(ledge) && ledgeDist < 0.5f) {
                obj->moveDir.x = ledge->normal.x;
                obj->moveDir.y = 0.0f;
                obj->moveDir.z = ledge->normal.z;
                NormalizeVec3(&obj->moveDir);

                if (LaunchSweepAlongMoveDir(actor, obj, 0.5f * MTRandomFloat() + 0.5f, 0.0f)) {
                    SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 *
 * The frog skids to a stop (MOVEMENT_POSE_SKID). Its slide velocity carries
 * it on, damped by the surface's grip (harder on rough ground), and the
 * course mesh face under the point ahead sets its height and surface. Reaching
 * ground on a node ends the skid (ChooseGroundPose). A face steeper than 80
 * degrees (except a cup wall, SURFACE_CUP_WALL) or a drop of more than half a unit hops it
 * off the edge (LaunchOffNearbyLedge, else LaunchRandomHop, else
 * ChooseGroundPose). A liquid under it takes it in (EnterLiquid). Otherwise
 * it leans onto the face, is pulled downhill on slopes past about 26.6
 * degrees, switches to the slide poses on slide surfaces, and stops
 * (ChooseGroundPose) once it is nearly still or on full-grip ground. Walls
 * push it back, solid nodes put it at rest (RESTING), and the skid sound loop
 * starts the first time.
 */
void UpdateSkidMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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
    case SURFACE_ROUGH:
    case SURFACE_ROUGH_800:
    case SURFACE_SNOW:
        scale = 0.2f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.8f;
        break;
    default:
        scale = 0.1f * ((-SURFACE_GRIP(extra->surface)) / 128.0f) + 0.9f;
        break;
    }
    ScaleVec(&extra->moveVelocity, &extra->moveVelocity, scale);

    found = FindNearestNodeAndCacheResult(g_scene->courseMesh, &spProbe);
    ClearMoveInput(extra);

    if (found != NULL) {
        if (((extra->surface & SURFACE_TYPE_MASK) != SURFACE_CUP_WALL) && (found->normal.y < COS_80_DEG)) {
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
                extra->surface = g_scene->courseMesh->cachedKind;
            } else {
                extra->surface = 0;
            }

            if (extra->groundNode != NULL) {
                actor->pos = spProbe;
                ChooseGroundPose(actor, extra);
                goto collision_tail;
            }

            if ((actor->pos.y - spProbe.y) > 0.5f) {
ledge_search:
                {
                    CourseMesh *courseMesh = g_scene->courseMesh;

                    AddVec(&boxMin, &actor->pos, &actor->extentMin);
                    AddVec(&boxMax, &actor->pos, &actor->extentMax);

                    if (LaunchOffNearbyLedge(actor, extra, courseMesh, &boxMin, &boxMax)) {
                        return;
                    }

                    JitterHeading(extra, 0.0f);

                    if (!LaunchRandomHop(actor, extra, -DEG_TO_RAD(60.0f), 0.5f, 0.5f)) {
                        ChooseGroundPose(actor, extra);
                    }
                    return;
                }
            }

            actor->pos = spProbe;

            if ((band & 4) && EnterLiquid(actor, extra, dt) > 0) {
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

                if (sel == SURFACE_ROUGH || sel == SURFACE_ROUGH_800 || sel == SURFACE_SNOW) {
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
        extra->surface = SURFACE_OUT_OF_BOUNDS;
    }

    {
        s32 sel = extra->surface & SURFACE_TYPE_MASK;
        switch (sel) {
        case SURFACE_HALFPIPE:
            SetMovementPose(actor, MOVEMENT_POSE_HALFPIPE);
            break;
        case SURFACE_SLIPPERY_300:
            SetMovementPose(actor, MOVEMENT_POSE_SLIP_300);
            break;
        case SURFACE_SLIPPERY_700:
            SetMovementPose(actor, MOVEMENT_POSE_SLIP_700);
            break;
        default: {
            f32 dirSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
            f32 velSq = DotVec(&extra->moveAccel, &extra->moveAccel);

            if ((velSq < 1e-07f && dirSq < 0.001f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
                ChooseGroundPose(actor, extra);
            }
            if (IsDustCloudActive() != 0) {
                s32 sel2 = extra->surface & SURFACE_TYPE_MASK;
                if ((sel2 != SURFACE_ROUGH && sel2 != SURFACE_ROUGH_800) || dirSq < 0.1f) {
                    StopDustCloud();
                }
            }
            break;
        }
        }
    }

collision_tail:
    /* Shared collision-dispatch tail, the same as
     * UpdateLavaBounceMovementState's own copy. */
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
 *
 * Moves an actor along its facing by the forward distance its animation's root
 * bone covered this frame (`rootDelta.y` scaled by `poseParam`) and settles it on
 * the ground: the point is probed (FindLiquidSurface) and its height eased a
 * quarter of the way onto the floor under it (or the ceiling over it, or the
 * nearer of the two when both are found). On a surface steeper than
 * 15 degrees the actor is also pushed down the slope by `dt` (a random way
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
    hit = FindLiquidSurface(&probe);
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
    if (hit != 0 && normal.y <= COS_15_DEG) {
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

/* LiquidSurfaceAt with its own scratch probe. */
static inline f32 LiquidSurfaceUnder(Vec *pos) {
    GroundProbe probe;

    return LiquidSurfaceAt(&probe, pos);
}

/* Spawns a spark on the floor under the middle of the actor's first shape
 * record, pushed halfway to its far end. */
static inline void SpawnRippleAhead(Actor *actor, ModelExtraData *obj) {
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

    mid.y = LiquidSurfaceUnder(&mid);
    SpawnRipple(&mid.x);
}

/**
 * @note Address: 0x8001B718
 * @note Size: 0xCA0
 *
 * The frog has splashed into a liquid (MOVEMENT_POSE_SPLASH_DOWN). On entry
 * it faces its motion, looks for ground within splashDownReach to hop out
 * onto (MODEL_GROUND_AHEAD), and the first time sprays (StartSplash)
 * and plays the splash sound. Each frame its root motion moves it; moving
 * past the liquid's surface (LiquidSurfaceAt) when the liquid is lava and the
 * frog is not lava-proof and Insta-Ice is not active is a lava bounce: the
 * fifth ends the shot (LoseShot), earlier ones smoke and may be steered with
 * the stick, and the frog hops off as a BOUNCE. Late in the animation its
 * height eases onto the surface, and with ground ahead it starts the hop out
 * (HOP_OUT_RISE). When the animation ends it swims (SWIM) or hops out
 * (HOP_OUT).
 */
void UpdateSplashDownMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    GroundProbe hitProbe;
    GroundProbe probe;
    GroundProbe bandProbe;
    GroundProbe landingProbe;

    if (extra->flags & MODEL_ANIM_DONE) {
        extra->flags = (extra->flags & ~(MODEL_CATAPULT_HIT | MODEL_UNUSED_200 | MODEL_GROUND_TOUCHED)) | MODEL_MARKER4_DONE;
        g_levelData->flags &= ~LEVEL_FLAG_LAVA_BOUNCE;
        StopSmokePuffs();
        if (extra->flags & MODEL_GROUND_AHEAD) {
            SetMovementPose(actor, MOVEMENT_POSE_HOP_OUT);
            UpdateHopOutMovementState(actor, extra, dt);
            return;
        }
        SetMovementPose(actor, MOVEMENT_POSE_SWIM);
        UpdateSwimMovementState(actor, extra, dt);
        return;
    }

    if (extra->flags & MODEL_POSE_SET) {
        extra->flags &= ~(MODEL_POSE_SET | MODEL_GROUND_TOUCHED);
        NormalizeVec3Into(&actor->rot[2], &extra->moveDir);

        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        actor->rot[1] = g_unitAxes[1];

        if (FindGroundReachFraction(actor, extra, &extra->poseParam, g_frogKindMovementParams[extra->modelKind].splashDownReach) != 0 ||
            FindSteppableNodeAhead(actor, g_frogKindMovementParams[extra->modelKind].splashDownReach) != 0) {
            extra->flags |= MODEL_GROUND_AHEAD;
        }

        extra->rippleFrames = ((MTRandomSmall() & 3) + 3);
        if (!(extra->flags & MODEL_GROUND_TOUCHED)) {
            extra->flags |= MODEL_GROUND_TOUCHED;
            StartSplash(actor);
            PlaySfxAtPositionB(SFX_SPLASH, &actor->pos, 100.0f);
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
            bound = LiquidSurfaceAt(&probe, &pos);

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
                        band2 = FindLiquidSurface(&hitProbe);

                        if (band2 != 0 && (hitProbe.liquidNode->flags & ACTOR_FLAG_LAVA)) {
                            /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, MOVEMENT_POSE_LAND_PROBED);
                             * earlier ones play the bounce sounds, start the smoke puffs and
                             * steer along the stick. Without a stick direction (and always after
                             * the fifth) the bounce turns a random amount; then the frog hops off
                             * the surface (pose BOUNCE).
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
                                StartSmokePuffs(&actor->pos, actor, 9999.9f);

                                if (GetStickWorldDirection(&stickDir) != 0) {
                                    extra->moveDir = stickDir;
                                    goto steered;
                                }
                            }
                            RotYToMtx44(rotMtx, DEG_TO_RAD(90.0f) * (MTRandomFloat() - 0.5f));
                            RotatePoint(&extra->moveDir, &extra->moveDir, rotMtx);
steered:

                            bound = LiquidSurfaceAt(&landingProbe, &actor->pos);
                            if (actor->pos.y < bound) {
                                actor->pos.y = bound;
                            }

                            angle = MTRandomFloat();
                            marker = extra->sweep;
                            marker->angle = -DEG_TO_RAD(60.0f);
                            AimLavaBounceHop(marker, angle, extra, actor);

                            {
                                if (TryCollectMotionSweep(marker)) {
                                    SetMovementPose(actor, MOVEMENT_POSE_LAVA_BOUNCE);
                                    StartCourseEvent(COURSE_EVENT_LAVA_BOUNCE, 0);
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
                band3 = FindLiquidSurface(&bandProbe);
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

                if (extra->rippleFrames != 0) {
                    extra->rippleFrames -= 1;
                    SpawnRippleAhead(actor, extra);
                }

                if (stepped == 0) {
                    TiltTowardUpright(actor);
                }
            }

            if (extra->animTime >= 0x3E7U) {
                if (extra->flags & MODEL_GROUND_AHEAD) {
                    SetMovementPose(actor, MOVEMENT_POSE_HOP_OUT_RISE);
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
 *
 * The frog drops onto lava (MOVEMENT_POSE_LAVA_DROP): it falls by its
 * velocity, facing its motion, until the lava's surface (LiquidSurfaceAt) is
 * above its bottom, then bounces off as in UpdateSplashDownMovementState (the
 * fifth lava bounce ends the shot).
 */
void UpdateLavaDropMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {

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

        bound = LiquidSurfaceAt(&probe, &actor->pos);

        if (bound > actor->pos.y + actor->extentMin.y) {
            /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, MOVEMENT_POSE_LAND_PROBED);
             * earlier ones play the bounce sounds, start the smoke puffs and
             * steer along the stick. Without a stick direction (and always after
             * the fifth) the bounce turns a random amount; then the frog hops off
             * the surface (pose BOUNCE). */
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
                StartSmokePuffs(&actor->pos, actor, 9999.9f);

                if (GetStickWorldDirection(&stickDir) != 0) {
                    obj->moveDir = stickDir;
                    goto steered;
                }
            }
            RotYToMtx44(rotMtx, DEG_TO_RAD(90.0f) * (MTRandomFloat() - 0.5f));
            RotatePoint(&obj->moveDir, &obj->moveDir, rotMtx);
steered:

            bound = LiquidSurfaceAt(&landingProbe, &actor->pos);
            if (actor->pos.y < bound) {
                actor->pos.y = bound;
            }

            angle = MTRandomFloat();
            marker = obj->sweep;
            marker->angle = -DEG_TO_RAD(60.0f);
            AimLavaBounceHop(marker, angle, obj, actor);

            {
                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_LAVA_BOUNCE);
                    StartCourseEvent(COURSE_EVENT_LAVA_BOUNCE, 0);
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
 *
 * The frog swims (MOVEMENT_POSE_SWIM). Each time the stroke animation ends it
 * hops out when there is ground ahead, else starts the next stroke and plays
 * the swim sound (Dipsy, who "swims laps", has her own). On entering the
 * pose it looks for ground within swimReach (hopping out at once when that
 * ground is under half the reach away) and sets the stroke speed (0.8 on
 * Techtron 4, else 1.5). Its root motion carries it through the liquid, and
 * at swimRippleFrame and swimRippleFrame2 the stroke throws up spray
 * (SpawnRippleAhead) for a few frames.
 */
void UpdateSwimMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 stepped;

    if (obj->flags & MODEL_ANIM_DONE) {
        if (obj->flags & MODEL_GROUND_AHEAD) {
            SetMovementPose(actor, MOVEMENT_POSE_HOP_OUT);
            UpdateHopOutMovementState(actor, obj, dt);
            return;
        }
        SetMovementPose(actor, MOVEMENT_POSE_SWIM);
        PlaySfxAtPositionB((obj->modelKind == 4) + SFX_FROG_SWIM, &actor->pos, 100.0f);
    }

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~MODEL_POSE_SET;

        if (FindGroundReachFraction(actor, obj, &obj->poseParam, g_frogKindMovementParams[obj->modelKind].swimReach) != 0) {
            obj->flags |= MODEL_GROUND_AHEAD;
            if (obj->poseParam < 0.5f) {
                SetMovementPose(actor, MOVEMENT_POSE_HOP_OUT);
                UpdateHopOutMovementState(actor, obj, dt);
                return;
            }
        } else if (FindSteppableNodeAhead(actor, g_frogKindMovementParams[obj->modelKind].swimReach) != 0) {
            obj->flags |= MODEL_GROUND_AHEAD;
            SetMovementPose(actor, MOVEMENT_POSE_HOP_OUT);
            UpdateHopOutMovementState(actor, obj, dt);
            return;
        }

        obj->swimStage = 0;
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
        u8 stage = obj->swimStage;

        switch (stage) {
        case 0:
            if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].swimRippleFrame) {
                obj->swimStage = stage + 1;
                obj->rippleFrames = ((MTRandomSmall() & 7) + 4);
            }
            break;
        case 1:
            if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].swimRippleFrame2) {
                obj->swimStage = stage + 1;
                obj->rippleFrames += (MTRandomSmall() & 7) + 4;
            }
            break;
        }
    }

    if (obj->rippleFrames != 0) {
        obj->rippleFrames -= 1;
        SpawnRippleAhead(actor, obj);
    }

    if (stepped == 0) {
        TiltTowardUpright(actor);
    }

    ProbeForWall(actor, obj);
}

/**
 * @note Address: 0x800191D4
 * @note Size: 0x15E4
 *
 * The frog hops out of a liquid onto the ground ahead (HOP_OUT,
 * HOP_OUT_RISE). FROG_ANIM_SWIM_UP is the climb: spray from hopOutRippleFrame, and at
 * hopOutLaunchFrame the hop is launched 1.5 times swimReach away (at -60
 * degrees on IsSteepHopOutCourse courses, -45 elsewhere) and FROG_ANIM_RUN_JUMP
 * follows its track; when the hop finds no landing it switches to
 * FROG_ANIM_JUMP instead. Before that the root motion moves it.
 * FROG_ANIM_RUN_JUMP follows the track: dropping
 * back under the liquid's surface takes it in again (EnterLiquid); at the
 * track's end it seats itself and slides, skids or picks its ground pose by
 * surface; on the way a steppable node it reaches the top of seats it and a
 * wall splats it.
 */
void UpdateHopOutMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec pos;
    f32 along;
    f32 candidate;

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_POSE_SET | MODEL_MARKER4_DONE | MODEL_ABOVE_GROUND);
        obj->bounceLimit = 0;
        obj->swimStage = 0;
    }

    switch (obj->animIndex) {
    case FROG_ANIM_SWIM_UP: {
        AdvanceAnimTimerAndEvaluate(actor, dt);

        {
            u8 stage = obj->swimStage;

            if (stage == 0) {
                if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].hopOutRippleFrame) {
                    obj->swimStage = stage + 1;
                    obj->rippleFrames = 3;
                }
            }
        }

        if (obj->rippleFrames != 0) {
            obj->rippleFrames -= 1;
            SpawnRippleAhead(actor, obj);
        }

        if (obj->animTime >= g_frogKindMovementParams[obj->modelKind].hopOutLaunchFrame) {
            f32 dur;

            if (obj->flags & MODEL_GROUND_AHEAD) {
                obj->flags &= ~MODEL_GROUND_AHEAD;
            }
            obj->flags |= MODEL_ANIM_HOLD;

            dur = IsSteepHopOutCourse() ? -DEG_TO_RAD(60.0f) : -DEG_TO_RAD(45.0f);

            {
                f32 launchRadius = 1.5f * g_frogKindMovementParams[obj->modelKind].swimReach;

                if (!LaunchSweepAlongMoveDir(actor, obj, launchRadius, dur)) {
                    SwitchAnimChannel(actor, FROG_ANIM_JUMP);
                } else {
                    SeekAnimChannel(actor, FROG_ANIM_RUN_JUMP, 0x64);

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
            if (LiquidAboveGround(&actor->pos, &candidate) && actor->pos.y > candidate) {
                obj->flags |= MODEL_ABOVE_GROUND;
            }
        }

        ProbeForWall(actor, obj);
        return;
    }

    case FROG_ANIM_RUN_JUMP: {
        Vec *node;
        s32 atEnd;

        node = AdvanceTrackCursor(actor, obj, dt, &atEnd);

        pos = *node;
        actor->pos = pos;

        if (!(obj->flags & MODEL_ABOVE_GROUND)) {
            if (LiquidAboveGround(&actor->pos, &candidate) && actor->pos.y > candidate) {
                obj->flags |= MODEL_ABOVE_GROUND;
            }
        } else {
            if (LiquidAboveGround(&actor->pos, &candidate) && actor->pos.y < candidate) {
                EnterLiquid(actor, obj, dt);
                return;
            }
        }

        if (atEnd) {
            if (SeatOnGround(actor, obj) == 1) {
                obj->surface = g_scene->courseMesh->cachedKind;
            }

            {
                s32 hi = obj->surface & SURFACE_TYPE_MASK;
                if (hi == SURFACE_SLIDE_SLOPE) {
                    Vec *groundNormal = &g_scene->courseMesh->cachedPlane.normal;

                    /* slide the stored velocity along the ground plane */
                    ProjectToPlaneVec(&obj->moveVelocity, &obj->velocity, groundNormal);
                    ClearMoveInput(obj);
                    SetMovementPose(actor, MOVEMENT_POSE_SLIDE_SLOPE);
                    return;
                } else if (hi == SURFACE_SLIPPERY_300 || hi == SURFACE_SLIPPERY_700 || hi == SURFACE_HALFPIPE || SURFACE_GRIP(obj->surface) < 0) {
                    /* keep half the stored velocity's component along the facing */
                    along = DotVec(&actor->rot[2], &obj->velocity) / 2.0f;
                    MoveAlongFacingInPose(actor, obj, along, hi == SURFACE_SLIPPERY_300 ? MOVEMENT_POSE_SLIP_300 : hi == SURFACE_SLIPPERY_700 ? MOVEMENT_POSE_SLIP_700 : hi == SURFACE_HALFPIPE ? MOVEMENT_POSE_HALFPIPE : MOVEMENT_POSE_SKID);
                    return;
                } else {
                    ChooseGroundPose(actor, obj);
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
                            ChooseGroundPose(actor, obj);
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
 *
 * The frog comes to rest (RESTING, LAVA_SINK). On entry it hits an
 * ACTOR_TYPE_ANIM_BLEND contact (DispatchActorHit) and applies the energy it
 * picked up: Frocket leaves it dizzy, Scrappy always goes back to normal,
 * and any other change plays the eat sound and swaps the frog's texture
 * (ApplyEnergyTexture). It stays on the ground under it; with none it falls
 * off along a zero-speed sweep (FLY_FALLING). After a second it is RESTED.
 */
void UpdateRestingMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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
                ApplyEnergyTexture(extra, owner);
            }
        } else if (slot->nextEnergy != slot->preset.energy) {
            PlayerKindPreset *owner;

            slot->preset.energy = slot->nextEnergy;
            PlaySfxAtPositionB((slot->nextEnergy <= FROG_ENERGY_NORMAL ? (s32) SFX_FROG_EAT_LOW_COLOR : (s32) SFX_FROG_EAT_HIGH_COLOR), &actor->pos, 100.0f);
            owner = extra->preset;
            if (owner != NULL) {
                ApplyEnergyTexture(extra, owner);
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
 * contact is cleared, the actor stands upright and takes MOVEMENT_POSE_LAND_PROBED. */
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
 *
 * The movement state that walks the trajectory towards its last node while
 * looking for a surface to land on. Each frame it steps the track cursor
 * (the shared helper), moves the actor onto the node and sweeps the probe box
 * (FindNodeHitBySweep); a hit on a steppable node splats it (WALL_SPLAT).
 * Without a hit it looks ahead along the next eight track nodes for a node
 * whose box contains the point (TestPointVsActor). Finding one, it
 * checks the vertical probe on the node the cursor will reach next: when
 * that lands, the node becomes the contact and the actor's basis is turned
 * onto the world up axis (LAND_PROBED); otherwise any node that is neither
 * kind 0xC nor kind 4 splats it (WALL_SPLAT). With no node found at
 * all, a cursor that has run off the end falls back to ChooseGroundPose.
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
                Vec *candidate;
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
        ChooseGroundPose(actor, obj);
    }
}
/**
 * @note Address: 0x80018320
 * @note Size: 0x52C
 *
 * The frog goes into the liquid it is under (FindLiquidSurface's surface
 * above it). It faces away from prevPos, upright; when it has not moved it
 * keeps its facing (turned around after a WALL_SPLAT that touched ground).
 * Lava, when the frog is not lava-proof and Insta-Ice is not active, is a
 * lava bounce as in UpdateSplashDownMovementState: returns 2. Otherwise it
 * starts to swim (SWIM, UpdateSwimMovementState): returns 1. Returns 0 when
 * there is no liquid over it.
 */
s32 EnterLiquid(Actor *actor, ModelExtraData *obj, f32 dt) {
    s32 flags;
    f32 markerAngle;
    GroundProbe probe;

    probe.pos = actor->pos;
    flags = FindLiquidSurface(&probe);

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

        if ((probe.liquidNode->flags & ACTOR_FLAG_LAVA) && !(obj->preset->abilityFlags & ABILITY_FLAG_LAVA_PROOF)) {
            if (GetActiveItem(g_levelData->flags) != ITEM_INSTA_ICE) {
                /* A lava bounce. The fifth one ends the run (SFX_RIBBETOPIA_NO_GROUND_LAND, MOVEMENT_POSE_LAND_PROBED);
                 * earlier ones play the bounce sounds, start the smoke puffs and
                 * steer along the stick. Without a stick direction (and always after
                 * the fifth) the bounce turns a random amount; then the frog hops off
                 * the surface (pose BOUNCE). */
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
                    StartSmokePuffs(&actor->pos, actor, 9999.9f);

                    if (GetStickWorldDirection(&aim) != 0) {
                        obj->moveDir = aim;
                        goto steered;
                    }
                }
                RotYToMtx44(mtx, DEG_TO_RAD(90.0f) * (MTRandomFloat() - 0.5f));
                RotatePoint(&obj->moveDir, &obj->moveDir, mtx);
steered:
                bound = LiquidSurfaceAt(&landingProbe, &actor->pos);
                if (actor->pos.y < bound) {
                    actor->pos.y = bound;
                }

                dur = MTRandomFloat();
                marker = obj->sweep;
                markerAngle = -DEG_TO_RAD(60.0f);
                marker->angle = markerAngle;
                AimLavaBounceHop(marker, dur, obj, actor);

                if (TryCollectMotionSweep(marker)) {
                    SetMovementPose(actor, MOVEMENT_POSE_LAVA_BOUNCE);
                    StartCourseEvent(COURSE_EVENT_LAVA_BOUNCE, 0);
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

        SetMovementPose(actor, MOVEMENT_POSE_SWIM);
        UpdateSwimMovementState(actor, obj, dt);
        return 1;
    }
    return 0;
}
/**
 * @note Address: 0x80016ADC
 * @note Size: 0x1844
 *
 * The frog splats against a wall or steep face and drops
 * (MOVEMENT_POSE_WALL_SPLAT): the splat is announced (AnnounceWallSplat: the
 * course event, the splat count and the planet's sound). On its first frame
 * (flag 0x800) it zeroes the slide and walk velocities, sets gravity, and in
 * course mode 3 starts the splat camera. Once the animation has ended
 * (0x80000000) it copies the active view's camera into LEVEL_VIEW_AIM (mode 3),
 * seats the actor on the ground and ends: with no ground, or ground marked
 * 0x8000, it plays SFX_RIBBETOPIA_NO_GROUND_LAND once and takes MOVEMENT_POSE_RESTING, otherwise it abandons
 * ground movement.
 *
 * While none of flags 0x1A are set it follows the sweep path: the next path
 * point is pushed out of the floor while the path runs, and at its end the
 * splat is announced (sound, count, rumble). With a support node the probe
 * box is swept to the point, and a hit announces the splat and pushes the
 * point back out of the support node. MOVEMENT_POSE_GRABBED and MOVEMENT_POSE_CARRIED end the state after a
 * sweep.
 *
 * Below frame 0x425 it moves along the root motion and sweeps the probe box.
 * Later, until it has landed, it peels off the wall and drops: a slow (speed
 * 1) falling path nudged horizontally back the way it came (the state abandons
 * ground movement when the fall finds no landing). It follows that path with
 * the same sweep and push-out, and at the end of the path settles on the
 * ground. Finally, until it has landed, FindGroundHeight
 * decides whether it rests on the ground (flag 2).
 */
void UpdateWallSplatMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_CATAPULT_HIT | MODEL_POSE_SET | MODEL_GROUND_TOUCHED | MODEL_ABOVE_GROUND | MODEL_LANDED);
        ClearMoveInputToGravity(obj);
        obj->moveVelocity.x = 0.0f;
        obj->moveVelocity.y = 0.0f;
        obj->moveVelocity.z = 0.0f;

        if (*(s8 *) g_levelData == 3) {
            StartWallSplatCamera(actor, obj);
        }
    }

    if (obj->flags & MODEL_ANIM_DONE) {

        if (*(s8 *) g_levelData == 3) {
            SceneView *src = g_scene->activeView;
            SceneView *dst = ActivateSceneView(g_scene, LEVEL_VIEW_AIM);

            dst->camera.eye = src->camera.eye;
            dst->camera.right = src->camera.right;
            dst->camera.up = src->camera.up;
            dst->camera.forward = src->camera.forward;
        }

        switch (SeatOnGround(actor, obj)) {
        case 1:
            obj->surface = g_scene->courseMesh->cachedKind;
            if (obj->surface != SURFACE_OUT_OF_BOUNDS) {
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
        ChooseGroundPose(actor, obj);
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
            CourseMesh *courseMesh = g_scene->courseMesh;
            CourseMeshNode *list = CollectLeavesInBox(courseMesh, &actor->pos, &nodePos);
            if (list != NULL) {
                f32 planeY;
                Plane *plane = FindNearestFaceInLeaves(courseMesh, list, &nodePos, &planeY);

                if (plane != NULL && planeY < 0.0f) {
                    ScaleAddVec(&nodePos, &plane->normal, -planeY, &nodePos);
                }
            }
        } else if (obj->supportNode == NULL) {
            obj->flags |= MODEL_GROUND_TOUCHED;
            AnnounceWallSplat(actor);
            RumbleWallSplat();
            SweepProbeAt(actor, obj, &nodePos);
            if (IsStoppedPose(obj)) {
                actor->pos = nodePos;
                return;
            }
        }

        if (obj->supportNode != NULL) {
            if (SweepProbeAt(actor, obj, &nodePos) != NULL) {
                AnnounceWallSplat(actor);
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
                RumbleWallSplat();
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

                    if (fabsf(tangent->y) > COS_20_DEG) {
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
                    ChooseGroundPose(actor, obj);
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
        Actor *hitOut;
        s32 kind = FindGroundHeight(actor, obj, &hitOut);
        switch (kind) {
        case GROUND_HEIGHT_COURSE_MESH:
            if (g_scene->courseMesh->cachedPlane.normal.y >= COS_75_DEG) {
                obj->flags |= MODEL_LANDED;
                return;
            }
            break;
        case GROUND_HEIGHT_STEPPABLE_NODE:
            obj->contact = hitOut;
            /* fallthrough */
        case GROUND_HEIGHT_FLOOR:
        case GROUND_HEIGHT_LIQUID:
        case GROUND_HEIGHT_LAVA:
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
 *
 * The movement state that follows the trajectory while the frame counter
 * (obj->animTime) is past 0x1D2, a sibling of UpdateLaunchTrajectoryMovementState.
 * Past the threshold: on the first frame (flag 0x800) it re-seeks the track
 * cursor to the nearest node at or below the actor's height and plays the
 * entry sound for the current course mode; then it walks the track one step
 * with the shared cursor helper, turns the heading onto the segment it landed
 * on, and past 0x258 is in flight (FLY_RISING). Before the threshold it blends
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
    if (*cosine < COS_2_DEG) {
        CrossVec(&actor->rot[2], total, velocity);
        NormalizeVec3(velocity);
        AxisAngleToMtx44(turn->m, velocity, ArcCosPoly(*cosine));
        TransformAndNormalizeVectors(turn->m, actor->rot, actor->rot, 3);
    }
}

/**
 * @note Address: 0x80015C70
 * @note Size: 0x7F8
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
 * With no such ground it is launched along its aim off the belt (a random
 * speed, its arc simulated, pose LAUNCH) and, if that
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
                        if (cosine < COS_2_DEG) {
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
    if (!LaunchRandomHop(actor, obj, -DEG_TO_RAD(60.0f), 1.0f, 2.0f)) {
        ChooseGroundPose(actor, obj);
        if (obj->sfxEmitter != NULL) {
            ReleaseActor(actor->poolBackLink, obj->sfxEmitter);
            obj->sfxEmitter = NULL;
        }
    }
}
/**
 * @note Address: 0x800151E8
 * @note Size: 0xA88
 *
 * The frog slips along SURFACE_SLIPPERY_300 or SURFACE_SLIPPERY_700
 * (SLIP_300, SLIP_700), the same ground follow as
 * UpdateSlopeSlideMovementState: the velocity advances and is damped by the
 * surface's grip, the course mesh face under the next position sets its height,
 * and the frog leans onto it and is pulled downhill on slopes past about 26.6
 * degrees; a liquid over it makes it swim (SWIM); with no face it is
 * SURFACE_OUT_OF_BOUNDS. Leaving its slide surface ends the slide: off 0x300 it
 * hops (LaunchRandomHop), off 0x700 it slides on as HALFPIPE onto
 * that surface or hops off (HopOffGround); when the hop finds no landing,
 * ChooseGroundPose. Otherwise it stops (ChooseGroundPose) once nearly still or
 * on full-grip ground. Walls are probed last, except on Techtron 4 right after
 * a WALL_SPLAT.
 */
void UpdateSlipMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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

    found = FindNearestNodeAndCacheResult(g_scene->courseMesh, &pos);
    ClearMoveInput(extra);

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(actor, extra, &pos, extra->rootPos.z);

        if (band == REFINE_GROUND_NODE_FOUND) {
            extra->surface = g_scene->courseMesh->cachedKind;
        } else {
            extra->surface = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindLiquidSurface(&probe) & 2) {
                actor->pos = pos;
                SubVecXZ(&pos, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&pos) >= 1e-07f) {
                    actor->rot[2] = pos;
                    actor->rot[1] = g_unitAxes[1];
                    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                    NormalizeVec3(&actor->rot[0]);
                }
                SetMovementPose(actor, MOVEMENT_POSE_SWIM);
                UpdateSwimMovementState(actor, extra, dt);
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
        extra->surface = SURFACE_OUT_OF_BOUNDS;
    }

    extra->velocity = extra->moveVelocity;

    kind = extra->pose;
    surface = extra->surface & SURFACE_TYPE_MASK;
    if (kind == MOVEMENT_POSE_SLIP_300 && surface != SURFACE_SLIPPERY_300) {
        JitterHeading(extra, 0.0f);
        if (!LaunchRandomHop(actor, extra, -DEG_TO_RAD(60.0f), 0.5f, 1.0f)) {
            ChooseGroundPose(actor, extra);
        }
    } else if (kind == MOVEMENT_POSE_SLIP_700 && surface != SURFACE_SLIPPERY_700) {
        if (surface == SURFACE_HALFPIPE) {
            SetMovementPose(actor, MOVEMENT_POSE_HALFPIPE);
        } else {
            if (!HopOffGround(actor, extra)) {
                ChooseGroundPose(actor, extra);
            }
        }
    } else {
        f32 speedSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
        f32 accelSq = DotVec(&extra->moveAccel, &extra->moveAccel);

        if ((accelSq < 1e-07f && speedSq < 0.01f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
            ChooseGroundPose(actor, extra);
        }
    }

    if ((s32) g_levelData->courseIndex != COURSE_TECHTRON_4 || extra->prevPose != MOVEMENT_POSE_WALL_SPLAT) {
        ProbeForWall(actor, extra);
    }
}
/**
 * @note Address: 0x80014928
 * @note Size: 0x8C0
 *
 * The frog slides down a slope (MOVEMENT_POSE_SLIDE_SLOPE, on
 * SURFACE_SLIDE_SLOPE), as UpdateSkidMovementState: the velocity advances by
 * the slope's pull and is damped by the surface's grip, and the course mesh face
 * under the next position sets its height. A liquid over it makes it swim
 * (SWIM); otherwise it leans onto the face and the pull becomes gravity less
 * its part along the normal. With no face it is SURFACE_OUT_OF_BOUNDS. Leaving the
 * slope surface hops it off (LaunchRandomHop, with up to 30 degrees of
 * jitter), else ChooseGroundPose; on the slope it stops (ChooseGroundPose)
 * once nearly still or on full-grip ground. Walls are probed last.
 */
void UpdateSlopeSlideMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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

    found = FindNearestNodeAndCacheResult(g_scene->courseMesh, &pos);
    ClearMoveInput(extra);

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(actor, extra, &pos, extra->rootPos.z);

        if (band == REFINE_GROUND_NODE_FOUND) {
            extra->surface = g_scene->courseMesh->cachedKind;
        } else {
            extra->surface = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindLiquidSurface(&probe) & 2) {
                actor->pos = pos;
                SubVecXZ(&pos, &actor->pos, &extra->prevPos);
                if (NormalizeVec3(&pos) >= 1e-07f) {
                    actor->rot[2] = pos;
                    actor->rot[1] = g_unitAxes[1];
                    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                    NormalizeVec3(&actor->rot[0]);
                }
                SetMovementPose(actor, MOVEMENT_POSE_SWIM);
                UpdateSwimMovementState(actor, extra, dt);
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
        extra->surface = SURFACE_OUT_OF_BOUNDS;
    }

    extra->velocity = extra->moveVelocity;

    if ((extra->surface & SURFACE_TYPE_MASK) != SURFACE_SLIDE_SLOPE) {
        JitterHeading(extra, DEG_TO_RAD(30.0f));
        if (!LaunchRandomHop(actor, extra, -DEG_TO_RAD(60.0f), 0.5f, 1.0f)) {
            ChooseGroundPose(actor, extra);
        }
    } else {
        f32 velSq = DotVec(&extra->moveVelocity, &extra->moveVelocity);
        f32 accelSq = DotVec(&extra->moveAccel, &extra->moveAccel);

        if ((accelSq < 1e-07f && velSq < 0.001f) || SURFACE_GRIP(extra->surface) == SURFACE_GRIP_MAX) {
            ChooseGroundPose(actor, extra);
        }
    }

    ProbeForWall(actor, extra);
}
/**
 * @note Address: 0x80013E44
 * @note Size: 0xAE4
 *
 * The frog rides the halfpipe slide on the Ice planet's mountain (HALFPIPE), the slide that
 * collides with the course: on entry the camera follows it. Each frame it
 * moves by its velocity, pushed out of the course mesh walls (PushSphereOutOfCourseMesh
 * at its probe height, then its collision radius) and out of the collision
 * actors' faces (AccumulateSweepAgainstFaceRecordList), and the course mesh face
 * under it sets its height. Climbing onto a face, it leans onto it and the
 * pull becomes gravity along the face (halved when it points up) with the
 * velocity damped (g_groundMoveDamping) next frame; otherwise it falls under
 * gravity. The face pushes are added to the pull. With no face it is
 * SURFACE_OUT_OF_BOUNDS. Off the 0x400 surface, after climbing a face, it hops
 * off (HopOffGround, else ChooseGroundPose); on it, it stops
 * (ChooseGroundPose) once nearly still or on full-grip ground. Walls are
 * probed last.
 */
void UpdateHalfpipeMovementState(Actor *actor, ModelExtraData *obj, f32 dt) {
    Vec velAccum;
    f32 scale;

    if (obj->flags & MODEL_POSE_SET) {
        obj->flags &= ~(MODEL_CATAPULT_HIT | MODEL_POSE_SET | MODEL_GROUND_TOUCHED);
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

        if (PushSphereOutOfCourseMesh(g_scene->courseMesh, &posAccum, &velAccum, &push, obj->probeOffset.y) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= obj->probeOffset.y;
        }

        if (PushSphereOutOfCourseMesh(g_scene->courseMesh, &posAccum, &velAccum, &push, obj->collisionRadius) != 0) {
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
            Plane *hit = FindNearestNodeAndCacheResult(g_scene->courseMesh, &posAccum);

            obj->flags &= ~MODEL_GROUND_DAMPED;
            ClearMoveInput(obj);

            if (hit != NULL) {
                actor->pos = posAccum;

                posAccum.y = -(hit->d + ((hit->normal.x * posAccum.x) + (hit->normal.z * posAccum.z))) / hit->normal.y;

                if (RefineActorGroundY(actor, obj, &posAccum, obj->rootPos.z) == REFINE_GROUND_NODE_FOUND) {
                    obj->surface = g_scene->courseMesh->cachedKind;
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
                obj->surface = SURFACE_OUT_OF_BOUNDS;
            }
        }

        obj->velocity = obj->moveVelocity;

        if ((obj->surface & SURFACE_TYPE_MASK) != SURFACE_HALFPIPE) {
            if (obj->flags & MODEL_GROUND_DAMPED) {
                if (!HopOffGround(actor, obj)) {
                    ChooseGroundPose(actor, obj);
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
                ChooseGroundPose(actor, obj);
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

/* Snaps the actor onto the item icon's attach points unless the icon is
 * disabled. */
static inline void SnapToItemIcon(Actor *actor) {
    Actor *partner = GetItemIcon();

    if (!(partner->flags & ACTOR_FLAG_DISABLED)) {
        SnapToAttachPoints(actor, partner);
    }
}

/* DispatchFrogMovementState, MOVEMENT_POSE_IDLE / MOVEMENT_POSE_RESTED. */
static inline void UpdateIdleMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    AdvanceAnimTimerAndEvaluate(actor, dt);
    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
}

/* DispatchFrogMovementState, MOVEMENT_POSE_CATAPULT_READY. */
static inline void UpdateCatapultReadyMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    extra->lavaBounces = 0;
    RefineActorGroundY(actor, extra, &actor->pos, extra->rootPos.z);
}

/* DispatchFrogMovementState, MOVEMENT_POSE_DESCEND_PROBING: steps along the
 * track, turns toward the motion and probes the ground ahead. */
static inline void UpdateDescendProbingMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec *node;
    s32 atEnd;
    Vec pos;
    Actor *hitOut;
    PathGroundKind kind;

    node = AdvanceTrackCursor(actor, extra, dt, &atEnd);

    pos = *node;
    actor->pos = pos;

    AlignActorToMotion(actor, extra);

    kind = ProbePathGroundAhead(actor, extra, 4, &pos, &hitOut);
    switch (kind) {
    case PATH_GROUND_LIQUID:
        if (!(extra->preset->abilityFlags & ABILITY_FLAG_LAVA_PROOF) && GetActiveItem(g_levelData->flags) != ITEM_INSTA_ICE && hitOut != NULL && (hitOut->flags & ACTOR_FLAG_LAVA)) {
            SetMovementPose(actor, MOVEMENT_POSE_LAVA_DROP);
            goto turn;
        }
        /* fallthrough */
    case PATH_GROUND_PAST_PATH_END:
        SetMovementPose(actor, MOVEMENT_POSE_SPLASH_DOWN);
    turn:
        NormalizeVec3Into(&actor->rot[2], &extra->moveDir);
        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        actor->rot[1] = g_unitAxes[1];
        break;
    }
}

/* DispatchFrogMovementState, MOVEMENT_POSE_PATH_REPLAY. */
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

/* DispatchFrogMovementState, MOVEMENT_POSE_ACTION_ANIM. */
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

/* Adds `dist` to the player's distance tallies (the swim tally too while
 * swimming). */
static inline void AddDistanceMoved(ModelExtraData *extra, f32 dist) {
    if (dist > kFloatEpsilon) {
        AddPlayerSlotFloatDelta(PLAYER_DISTANCE_MOVED, dist);
        if (extra->pose == MOVEMENT_POSE_SWIM) {
            AddPlayerSlotFloatDelta(PLAYER_DISTANCE_SWUM, dist);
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
 *
 * The frog's movement state machine (MODEL_MODE_MOVER), run each frame:
 * switches on `extra->pose` to the pose's handler, one helper per pose.
 *
 * A frog being rewound (MODEL_REWOUND) is instead restored from its snapshot
 * ring (AllocSnapshotRingSlot, or g_levelData->fallbackSnapshot when the ring
 * is empty) and snapped to the item icon.
 *
 * After the pose's update: on a course with a course event, each whole second
 * spent swimming (SPLASH_DOWN, SWIM), on a conveyor or in a tube fires that
 * course event (COURSE_EVENT_SWIM_SECOND, CONVEYOR_SECOND,
 * TUBE_POSE_SECOND). From GRABBED on, the distance moved is tallied. For the
 * active player's frog it snaps to the item icon, counts frames out of bounds
 * on courses 0x14 to 0x17, loses the shot when it falls 5 units below the
 * course (LEVEL_FLAG_SHOT_LOST, the camera set to SCENE_VIEW_CHASE_TARGET) and pushes a
 * rewind snapshot. The skid/conveyor sound loop is released once the frog
 * leaves those poses.
 */
void DispatchFrogMovementState(Actor *actor, ModelExtraData *extra, f32 dt) {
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
    case MOVEMENT_POSE_LAVA_BOUNCE:
        UpdateLavaBounceMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_PUTT:
        UpdatePuttTrajectoryMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_FLY_RISING:
    case MOVEMENT_POSE_FLY_FALLING:
        UpdateFlightMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_LAND_PROBED:
    case MOVEMENT_POSE_LAND_PATH_END:
        UpdateLandingMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_RESTING:
    case MOVEMENT_POSE_LAVA_SINK:
        UpdateRestingMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_JUMP_TO_FLY:
        UpdateJumpToFlyMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SKID:
        UpdateSkidMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_DESCEND_PROBING:
        UpdateDescendProbingMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_SPLASH_DOWN:
        UpdateSplashDownMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_LAVA_DROP:
        UpdateLavaDropMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_SWIM:
        UpdateSwimMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_HOP_OUT:
    case MOVEMENT_POSE_HOP_OUT_RISE:
        UpdateHopOutMovementState(actor, extra, dt);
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
    case MOVEMENT_POSE_SLIP_300:
    case MOVEMENT_POSE_SLIP_700:
        UpdateSlipMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_GRABBED:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case MOVEMENT_POSE_SLIDE_SLOPE:
        UpdateSlopeSlideMovementState(actor, extra, dt);
        break;
    case MOVEMENT_POSE_HALFPIPE:
        UpdateHalfpipeMovementState(actor, extra, dt);
        break;

    case MOVEMENT_POSE_ACTION_ANIM:
        UpdateActionAnimMovementState(actor, extra, dt);
        break;
    }

    if (g_resolvedCourseHandle.courseEventId != 0) {
        u8 state = extra->pose;
        if (state == MOVEMENT_POSE_SPLASH_DOWN || state == MOVEMENT_POSE_SWIM || state == MOVEMENT_POSE_CONVEYOR || state == MOVEMENT_POSE_TUBE) {
            f32 accum = extra->stateTime + dt;

            SplitFloatToFloat(&whole, accum);
            if (whole > extra->stateTime) {
                s32 idx;

                if (extra->pose == MOVEMENT_POSE_CONVEYOR) {
                    idx = COURSE_EVENT_CONVEYOR_SECOND;
                } else {
                    idx = COURSE_EVENT_SWIM_SECOND;
                    if (extra->pose == MOVEMENT_POSE_TUBE) {
                        idx = COURSE_EVENT_TUBE_POSE_SECOND;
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
                if (actor->pos.y < g_scene->courseMesh->node.min.y - 5.0f) {
                    nudge = 1;
                }
                break;
            }

            if (nudge) {
                SceneView *am = g_scene->activeView;

                g_levelData->flags |= LEVEL_FLAG_SCRIPT_CAMERA | LEVEL_FLAG_SHOT_LOST;
                if (am->status != SCENE_VIEW_CHASE_TARGET) {
                    am->status = SCENE_VIEW_CHASE_TARGET;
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

    if (dot < COS_5_DEG) {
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
 *
 * Finds the actor's ground height at `pos` and eases `pos->y` onto it, for
 * the movement states that follow the ground (skid, slides, wall splat, hop
 * out, resting).
 *
 * If `obj->contact` (a cached collision-node pointer) is set, runs
 * TestVerticalProbeVsActor against `pos`; on a hit, blends
 * `pos->y` (Y) toward the probe's own found height by `weight` whenever
 * the gap exceeds `0.5f` in either direction, and returns 8. On
 * a miss, it clears `obj->contact` and falls through into the same re-search
 * block used when no cached node exists at all.
 *
 * The re-search block calls FindNearestNodeAndStoreResult against
 * `g_scene->courseMesh`'s own collision tree, defaulting the found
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
    Actor *node = obj->contact;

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

        found = FindNearestNodeAndStoreResult(g_scene->courseMesh, pos, &outDist);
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
 *
 * The ground lookup of the trajectory movement states. If the state (`obj`)
 * still tracks a node (obj+8) and it holds, uses it: `outNormal` is the
 * actor's second basis row, pos->y the probe height plus obj+0x9C, and the
 * node is returned. Otherwise forgets it and takes the course mesh's nearest
 * surface (marking the course mesh "no ground" with 0x8000 when there is none),
 * then tries the single-node ground probe of each entry under obj+0x110
 * (count at +0x94, nodes from +0xA8, 0x14 bytes apart): a floor surface wins
 * when it is closer to `pos` than the current best, a ceiling one when it is
 * within the state's reach (obj+0xF0) or closer too. The winner's normal goes
 * to `outNormal`. Stores the course mesh's mark in obj+0x114 (0 when a node won),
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
    if (FindNearestNodeAndStoreResult(g_scene->courseMesh, pos, &best) == 0) {
        g_scene->courseMesh->cachedKind = 0x8000;
        best = -FLT_MAX;
    }
    for (i = 0; i < sweep->contactCount; i++) {
        probe.node = sweep->contacts[i].node;
        probe.pos = *pos;
        switch (ProbeNodeGroundHeight(&probe)) {
        case GROUND_PROBE_FLOOR:
            distance = pos->y - probe.floorY;
            if (distance < fabsf(best - pos->y)) {
                best = probe.floorY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        case GROUND_PROBE_CEILING:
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
        obj->surface = g_scene->courseMesh->cachedKind;
    }
    if (best > -FLT_MAX) {
        pos->y = best + obj->rootPos.z;
    }
    return found;
}

/**
 * @note Address: 0x800128F8
 * @note Size: 0x2DC
 *
 * Picks the frog's pose once ground movement (a landing, skid, slide or a
 * gadget letting go) is over. Ends a lava bounce run and the script camera.
 * After a lost shot it is RESTING. On a node it is CONVEYOR on a conveyor
 * belt's node and RESTING on any other (nothing on a non-conveyor animation
 * node); with a contact it is RESTING. Otherwise the surface decides: the
 * slide surfaces start their slide (RESTING when already in it), keeping
 * half the velocity along the facing; SURFACE_OUT_OF_BOUNDS plays the hazard
 * sound once (LEVEL_FLAG_SHOT_LOST) and rests; on anything else it rests
 * when the ground is within about 26.6 degrees of level, else skids down it
 * under gravity (SKID).
 */
void ChooseGroundPose(Actor *actor, ModelExtraData *obj) {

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
            case SURFACE_HALFPIPE:
                idx = MOVEMENT_POSE_HALFPIPE;
                break;
            case SURFACE_SLIPPERY_700:
                idx = MOVEMENT_POSE_SLIP_700;
                break;
            case SURFACE_SLIPPERY_300:
                idx = MOVEMENT_POSE_SLIP_300;
                break;
            case SURFACE_OUT_OF_BOUNDS:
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
 *
 * Looks `steps` points ahead along the frog's track (obj->sweep) for ground.
 * Past the track's end `*pos` is the last point and the result is
 * PATH_GROUND_PAST_PATH_END; with no contacts on the track it is
 * PATH_GROUND_NO_HIT.
 *
 * Otherwise `*pos` is the point `steps` ahead, and each of the sweep's
 * contact nodes is probed there, at the frog's probe offset
 * (EnsureProbeOffset), with ProbeNodeGroundHeight. A floor or ceiling hit moves `*pos` onto the
 * hit height less `obj->collisionRadius` and returns PATH_GROUND_SOLID or
 * PATH_GROUND_LIQUID from the hit node's flags; anything else continues the loop; falling off the end
 * returns PATH_GROUND_NO_HIT.
 */
PathGroundKind ProbePathGroundAhead(Actor *actor, ModelExtraData *obj, s32 steps, Vec *pos, Actor **hitOut) {
    MotionSweep *track = obj->sweep;
    u16 cursor = track->pathCursor;
    u16 count = track->pathCount;
    s32 nextIdx = cursor + steps;

    if (nextIdx >= (s32) count) {
        IndexedElementArray *ctx = track->path;
        *pos = *(Vec *) GetIndexedElement(ctx, (count - 1));
        return PATH_GROUND_PAST_PATH_END;
    }

    if (track->contactCount > 0) {
        {
            IndexedElementArray *ctx = track->path;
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
                case GROUND_PROBE_FLOOR: {
                    if (hitOut != NULL) {
                        *hitOut = probe.node;
                    }

                    pos->x = probe.pos.x;
                    pos->y = probe.floorY - obj->collisionRadius;
                    pos->z = probe.pos.z;

                    if (!(vec.y - probe.floorY <= obj->collisionRadius)) {
                        continue;
                    }

                    return (probe.node->flags & ACTOR_FLAG_LIQUID) ? (s32) PATH_GROUND_LIQUID : (s32) PATH_GROUND_SOLID;
                }
                case GROUND_PROBE_CEILING: {
                    if (hitOut != NULL) {
                        *hitOut = probe.node;
                    }

                    pos->x = probe.pos.x;
                    pos->y = probe.ceilY - obj->collisionRadius;
                    pos->z = probe.pos.z;

                    if (probe.node->flags & ACTOR_FLAG_LIQUID) {
                        if (probe.ceilY - vec.y <= 0.75f) {
                            return PATH_GROUND_LIQUID;
                        }
                    } else {
                        if (probe.ceilY - vec.y <= 0.5f) {
                            return PATH_GROUND_SOLID;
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

    return PATH_GROUND_NO_HIT;
}

/**
 * @note Address: 0x8001211C
 * @note Size: 0x560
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
 *
 * How far along the actor's facing (rot[2]) the ground stays under it, as a
 * fraction of `reach`: the distance runs from its movement kind's distance
 * limit to that limit plus `reach`. Probes the point at the far end, then
 * bisects (four halvings, or three quarter steps when the far end is blocked
 * by a liquid) toward the edge of the ground, a nearest course mesh surface or
 * an overhead surface deciding which side each probe falls on. Stores the
 * fraction in `dst` (0 when it comes out negative) and returns whether a
 * bisection ran.
 */
s32 FindGroundReachFraction(Actor *actor, ModelExtraData *extra, f32 *dst, f32 reach) {
    f32 distance;
    f32 step;
    f32 nearest;
    CourseMesh *root;
    f32 span;
    f32 limit;
    s32 i;
    s32 result; /* FindSurfacesAboveAndBelow's bits, then the return value */
    f32 fraction;
    GroundProbe probe;

    limit = g_frogKindMovementParams[extra->modelKind].minBounceDist;
    ScaleAddVec(&probe.pos, &actor->rot[2], span = reach + limit, &actor->pos);
    root = g_scene->courseMesh;
    if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0) {
        nearest = -FLT_MAX;
    }
    result = FindSurfacesAboveAndBelow(&probe);
    if (result & 4) {
        if (probe.liquidY < nearest) {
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
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0 || !(nearest < probe.liquidY)) {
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
            if (FindLiquidSurface(&probe) != 0) {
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
 *
 * What the frog is touching down on, as a GroundHeightKind: the highest of
 * the course mesh face under it, the steppable nodes along its sweep
 * (CollectActorsAlongSweep, TestVerticalProbeVsActor) and the probed floor,
 * ceiling and liquid surfaces (FindSurfacesAboveAndBelow). The kind is only
 * returned when the frog's height is within [best, best + 0.25) of that
 * surface; otherwise GROUND_HEIGHT_NONE (-1).
 */
s32 FindGroundHeight(Actor *actor, ModelExtraData *obj, Actor **hitOut) {
    Actor *self = actor;
    GroundProbe probe;
    Actor *node[1];
    s32 bits;
    s32 code = -1;
    CourseMesh *courseMesh;
    CourseMeshNode *candidate;
    f32 best;

    probe.pos = self->pos;
    best = -FLT_MAX;
    courseMesh = g_scene->courseMesh;

    candidate = CollectLeavesInBox(courseMesh, &obj->prevPos, &self->pos);
    if (candidate != NULL) {
        Plane *hit = FindNearestFaceInLeaves(courseMesh, candidate, &self->pos, NULL);
        if (hit != NULL && hit->normal.y < 0.0f) {
            code = 5;
        } else {
            /* FindSegmentFaceHitInLeaf (game/CourseMeshCollision.c) writes the
             * segment hit point here; only its Y is used. */
            Vec tmp;
            if (SegmentHitsLeafFaces(courseMesh, candidate, &obj->prevPos, &self->pos, &tmp) != 0) {
                best = tmp.y;
                code = 0;
            } else if (FindClosestGroundPlane(courseMesh, candidate, &self->pos, &best) != 0) {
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
        if (best < probe.liquidY) {
            best = probe.liquidY;
            if (probe.liquidNode->flags & ACTOR_FLAG_LAVA) {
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
 *
 * Ground lookup for `actor` that also reports a hit on the course mesh's own
 * surface (code 5) and stays inside the state `obj`'s reach: the course mesh gives
 * the starting height (or -1 when it holds nothing there), and the surface
 * face under `actor` is recorded in g_groundHitPlane when it is within
 * obj->collisionRadius and it is steeper than 85 degrees. Steppable nodes near `actor` (code 3), then the
 * ground probe's floor and ceiling (code 1) and liquid (code 2) surfaces
 * replace it when higher and below the reach in obj+0xF0. Fails (-1) unless
 * the best height is at or above `actor`'s own and within 0.25f of it;
 * otherwise stores the height in `heightOut`, the node it came from in
 * `hitOut` (if not NULL) and returns the code.
 */
s32 FindGroundHeightWithCourseMesh(Actor *actor, ModelExtraData *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    CourseMesh *root;
    CourseMeshNode *leaves;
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
    root = g_scene->courseMesh;
    leaves = CollectLeavesInBox(root, &obj->prevPos, &probe.pos);
    if (leaves != NULL) {
        surface = FindNearestFaceInLeaves(root, leaves, &probe.pos, &dist);
        if (surface != NULL && fabsf(dist) < obj->collisionRadius && surface->normal.y < COS_85_DEG) {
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
    if ((bits & 4) && probe.liquidY < obj->prevPos.y && best < probe.liquidY) {
        best = probe.liquidY;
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
 *
 * Sibling of FindGroundHeightForActor that probes from `actor`'s own position and takes
 * the floor, ceiling and liquid surfaces of the ground probe when they lie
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
    if (FindNearestNodeAndStoreResult(g_scene->courseMesh, &probe.pos, &best) == 0) {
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
    if ((bits & 4) && probe.liquidY < obj->prevPos.y && best < probe.liquidY) {
        best = probe.liquidY;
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
 *
 * Sibling of FindGroundHeight: the height of the ground under `pos` for `actor`
 * (`obj` holds its reach: +0x80 for the node search, +0xF0 as the highest a
 * steppable surface may be). Starts from the course mesh's nearest surface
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
    if (FindNearestNodeAndStoreResult(g_scene->courseMesh, &probe.pos, &best) == 0) {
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
 *
 * Points the texture of the first primitive of `obj`'s model record 2 at
 * the model's texture for its preset's throw kind (the model's first
 * texture plus the kind), when it has a preset. `actor` is unused.
 */
void SetFrogEnergyTexture(Actor *actor, ModelExtraData *obj) {
    PlayerKindPreset *preset = obj->preset;

    if (preset != NULL) {
        s32 texId = obj->link->recordTable[2]->firstPrimitive.textureId;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, texId);

        if (slot != NULL && slot->itemCount != 0) {
            slot->items->texIndex = (preset->energy + obj->firstTexIndex);
        }
    }
}

/* Stroke play (level mode 3): puts LEVEL_VIEW_CHASE two units out from the wall
 * the frog splatted on (along the wall's normal, or away from the node it
 * hit), looking at the frog. */
static void StartWallSplatCamera(Actor *actor, ModelExtraData *obj) {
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

    CopySceneSlotView(scene, LEVEL_VIEW_CHASE, LEVEL_VIEW_AIM);
    fx = ActivateSceneView(scene, LEVEL_VIEW_CHASE);
    SetSceneViewFollowTarget(fx, actor, 0.0f, 0.4f, 0.0f);
    SetVec3(&fx->camera.eye, delta.x, 0.8f + delta.y, delta.z);
    SetSceneCameraLookAt(&fx->camera, &fx->camera.eye, &actor->pos, &g_unitAxes[1]);
    fx->status = SCENE_VIEW_CHASE_TARGET;
}

/**
 * @note Address: 0x800112CC
 * @note Size: 0x14C
 *
 * The out-of-line copy of SnapToAttachPoints. Returns whether host's
 * attach points were available.
 */
s32 SnapActorToAttachPoints(Actor *host, Actor *actor) {
    return SnapToAttachPoints(host, actor);
}
