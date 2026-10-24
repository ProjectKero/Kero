#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>

#include "game/PsVec.h"
#include "game/ProjectileSweep.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipeline.h"
#include "game/TevSlotOption.h"
#include "game/Vec3Math.h"
#include "game/HsvConversion.h"
#include "game/AlignedVec4.h"
#include "game/UnitAxes.h"
#include "game/SweepCollision.h"
#include "game/Actor.h"
#include "game/SweepContact.h"
#include "game/Scene.h"
#include "game/SweepQuery.h"
#include "game/AlignedMtx44.h"
#include "game/ClassifyAabbCorners.h"
#include "game/ModelNodeDraw.h"
#include "game/MtxRowConcat.h"
#include "game/NarrowSortedRange.h"
#include "game/SegmentHitsPolygon.h"
#include "game/ShapeRecord.h"
#include "game/TransformPoints.h"
#include "game/fabsf.h"
#include "game/CameraMatrices.h"
#include "game/GameState.h"
#include "game/IndexedElementArray.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/OctreeCollision.h"
#include "game/RotatePoint.h"
#include "game/TrigPoly.h"
#include "game/FastSqrt.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/ActorPool.h"
#include "game/MathConstants.h"
#include "game/MotionSweep.h"
#include "game/OctreeNode.h"
#include "game/PlaneOutcode.h"
#include "game/RenderPipelineState.h"

SweepQuery g_sweepQuery;
Vec g_polygonScratch[64];

/* Appends the contacts of the sweep with the nodes of `list` that its path
 * passes to the sweep's contact list. */
static inline void CollectSweepContacts(MotionSweep *sweep, Actor *list, Vec *points) {
    int apexStep = sweep->apexStep;
    int count = sweep->pathCount;
    Actor *node;

    if (CollectAabbNodesAlongClippedSegment(&g_sweepQuery, list, &points[0].x, &(points + count)[-1].x)) {
        BuildSweepQueryToLocal(&g_sweepQuery, 0.0f, 1.0f);
        for (node = g_sweepQuery.hits; node != NULL; node = node->listNext) {
            s32 added = CollectNodeSweepContacts(&g_sweepQuery, node, points, count, apexStep, &sweep->contacts[sweep->contactCount]);

            if (added > 0) {
                sweep->contactCount += added;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
            }
        }
    }
}

/* The index of the last of the `count` points of `path` that does not run
 * beyond distance `z` along the query's path axis (the last when `z` is past
 * the end of the query, the first when it is before the start). The index is
 * guessed from `z`'s share of the length of the query and walked into
 * place. */
static inline s32 PathIndexBefore(SweepQuery *query, Vec *path, s32 count, f32 z) {
    Vec rel;
    Vec *walk;
    f32 along;
    s32 i;

    if (0.0f > z) {
        return 0;
    }
    if (z > query->frameMax.z) {
        return count - 1;
    }
    i = ((count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    along = DotVec((Vec *) query->axes[2], &rel);
    if (along < z) {
        while (TRUE) {
            i++;
            walk++;
            if (i >= count) {
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) < z)) {
                break;
            }
        }
        i--;
    } else if (along > z) {
        while (TRUE) {
            i--;
            walk--;
            if (i < 0) {
                i = 0;
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) > z)) {
                break;
            }
        }
    }
    return i;
}

/* The same for the first point that reaches `z`. */
static inline s32 PathIndexAfter(SweepQuery *query, Vec *path, s32 count, f32 z) {
    Vec rel;
    Vec *walk;
    f32 along;
    s32 i;

    if (z > query->frameMax.z) {
        return count - 1;
    }
    if (z < 0.0f) {
        return 0;
    }
    i = ((count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    along = DotVec((Vec *) query->axes[2], &rel);
    if (along < z) {
        do {
            i++;
            walk++;
            if (i >= count) {
                return count - 1;
            }
            SubVec(&rel, walk, path);
        } while (DotVec((Vec *) query->axes[2], &rel) < z);
    } else if (along > z) {
        while (TRUE) {
            i--;
            walk--;
            if (i < 0) {
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) > z)) {
                break;
            }
        }
        i++;
    }
    return i;
}

/* Whether `segment` (in the mesh's frame) crosses a face of the collision face
 * mesh `mesh`; the first face it crosses leaves the point in `segment->hit`. */
static inline BOOL SegmentHitsFaceMesh(Segment *segment, ShapeFaceMesh *mesh) {
    Vec *vertices = mesh->vertices;
    Vec *normal = vertices + mesh->vertexCount;
    u16 *face = (u16 *) (normal + mesh->normalCount);
    s32 faceIndex;
    s32 i;

    for (faceIndex = 0; faceIndex < mesh->faceCount; faceIndex++) {
        s32 count = face[0];

        for (i = 0; i < count; i++) {
            g_polygonScratch[i] = vertices[face[1 + i]];
        }
        face += face[0] + 1;
        if (SegmentHitsPolygon(segment, count, g_polygonScratch, normal) != 0) {
            break;
        }
        normal++;
    }
    return faceIndex < mesh->faceCount;
}

/* Whether the leg of a path from `start` to `end` (in the world), moved into
 * the mesh's frame by `toMesh`, crosses a face of the collision face mesh
 * `mesh`; the point it crosses at, in the mesh's frame, is left in `hit`. */
static inline BOOL LegHitsFaceMesh(Vec *start, Vec *end, Mtx44Ptr toMesh, ShapeFaceMesh *mesh, Vec *hit) {
    Segment segment;
    Vec legEnd;

    TransformPoint(&segment.origin, start, toMesh);
    TransformPoint(&legEnd, end, toMesh);
    SubVec(&segment.delta, &legEnd, &segment.origin);
    if (SegmentHitsFaceMesh(&segment, mesh)) {
        *hit = segment.hit;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x80041A14
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * The inverse of CalcProjectileRange: the launch speed that carries a
 * projectile `range` at `angle`, `sqrt(g * range * divisor / sin(2 * -angle))`.
 * Returns 1.0f for (near-)horizontal or vertical angles, where no speed
 * works.
 */
f32 CalcProjectileSpeed(f32 range, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);
    if (fabsf(sinValue * cosValue) < 1e-07f) {
        return 1.0f;
    }
    {
        f32 numerator = 9.81f * range;
        f32 twoSin = 2.0f * sinValue;

        return FastSqrt((numerator * divisor) / (twoSin * cosValue));
    }
}

/**
 * @note Address: 0x80041998
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * The classic projectile range formula `R = v^2 * sin(2*theta) / g`
 * (here expressed as `2*v^2*sin(-theta)*cos(-theta) / (g*divisor)`,
 * algebraically identical since `2*sin(x)*cos(x) = sin(2x)`).
 * `speed`/`angle` are the launch parameters; `9.81f` is Earth
 * gravity (9.81 m/s^2); `divisor` is a power/drag scale distinct from
 * gravity.
 */
f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);

    return (cosValue * (sinValue * (2.0f * (speed * speed)))) / (9.81f * divisor);
}

/**
 * @note Address: 0x80041610
 * @note Size: 0x388
 * @note Match: 100%
 *
 * The arc starts at the sweep's origin with the heading tipped up by `angle`
 * (about the horizontal axis across it) at `speed`. Each step moves it by
 * its velocity, bends the velocity by gravity and the sideways acceleration,
 * and records the point. The first step the velocity points down marks the
 * apex. A step whose segment meets the world (CollectLeavesInBox) and ends at or
 * below the ground there (FindClosestGroundPlane) is a hit: its index is stored, and
 * once the apex has passed the march ends, otherwise it goes on from the
 * step's start. A step below the world's floor ends it with a negative
 * count.
 */
s32 FindProjectileGroundHits(MotionSweep *sweep, void *unused, u16 *hitSteps) {
    Vec vel;
    Vec accel;
    Vec pos;
    Vec next;
    Vec axis;
    Vec side;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    OctreeNode *leaf;
    s32 stored;
    s32 step;
    s32 hits;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    pos = sweep->origin;
    NormalizeVec3Into(&vel, &sweep->anchor);
    side.x = sweep->anchor.z;
    side.y = 0.0f;
    side.z = -sweep->anchor.x;
    NormalizeVec3(&side);
    ScaleVec(&side, &side, sweep->sideAccel);
    CrossVec(&g_unitAxes[1], &vel, &axis);
    AxisAngleToMtx44(mtx.m, &axis, sweep->angle);
    RotatePoint(&vel, &vel, mtx.m);
    ScaleVec(&vel, &vel, sweep->speed);
    accel.x = side.x;
    accel.y = -9.81f * sweep->gravityScale;
    accel.z = side.z;
    world = g_scene->octree;
    floorHeight = FindLowestNodeBottom();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    minFall = -40.0f;
    stored = hits = 0;
    sweep->touchedNodes = NULL;
    step = 0;
    zero = 0.0f;
    sweep->contactCount = 0;
    sweep->landed = 0;
    sweep->pathCount = 0;
    while (TRUE) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = pos;
            }
        }
        ScaleAddVec(&next, &vel, 0.033333335f, &pos);
        ScaleAddVec(&vel, &accel, 0.033333335f, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        leaf = CollectLeavesInBox(world, &pos, &next);
        if (leaf != NULL && FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight) {
            hits++;
            sweep->landed = 1;
            hitSteps[stored++] = step;
            if (sweep->apexStep >= 0) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return hits;
            }
        } else {
            if (next.y < world->node.min.y) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return -hits;
            }
            pos = next;
        }
        step++;
    }
}

/**
 * @note Address: 0x80040FEC
 * @note Size: 0x624
 * @note Match: 99.33% (fuzzy) 5 (objcmp) 5 (rawdiff)
 *
 * Launches the arc as FindProjectileGroundHits does (heading tipped up by
 * `angle`, `speed`, gravity and the sideways acceleration), plus the extra
 * acceleration when asked, and marches it in steps of 1/120 s. A step whose
 * segment ends at or below the ground of a leaf it meets is a landing: when
 * the path is kept, the earlier points of the path (up to four back) must
 * not already have crossed the ground plane there (SegmentHitsPlane; a
 * missing point ends that check), else
 * the segment is tested against the leaf's faces (SegmentHitsLeafFaces) for the
 * exact point. A step below the world's floor lands too, at the point
 * between the step's ends that is level with the ground under its start
 * (LerpVec3 by the two heights above and below it).
 *
 * NonMatching: one copy. Retail copies `plane` into a register of its own
 * (`mr r25, r28`) before it tests sweep->path, passes that copy to
 * SegmentHitsPlane, and reads sweep->path afresh for each GetIndexedElement.
 * This keeps a copy of the path instead. With `d` and `path` declared at the
 * top between `plane` and `leaf`, every register matches retail's
 * (block-scoped, the leaf and the delta pointer swapped r24/r26). What is
 * known about retail's copy: a same-typed copy of `plane`, whatever its
 * position or qualifiers, is removed by the optimizer's first copy
 * propagation, which runs before loop depths are known; so is an inline
 * helper's parameter. Only a copy whose right side is not a bare variable
 * survives, e.g. a round trip through `u32`, and that one needs its
 * conversion temporary numbered before `world`, which no declaration gives.
 * `&world->cachedPlane` in the loop is not a common subexpression
 * (a register local plus a constant never is), so it is recomputed.
 */
s32 SimulateProjectileLanding(MotionSweep *sweep, Vec *landing, BOOL useExtraAccel) {
    Vec vel;
    Vec accel;
    Vec cur;
    Vec next;
    Vec prev;
    Vec axis;
    Vec side;
    Vec hitPoint;
    Vec delta;
    f32 dist;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    Plane *plane;
    Vec *d;
    IndexedElementArray *path;
    OctreeNode *leaf;
    s32 step;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    cur = sweep->origin;
    prev = sweep->origin;
    NormalizeVec3Into(&vel, &sweep->anchor);
    side.x = sweep->anchor.z;
    side.y = 0.0f;
    side.z = -sweep->anchor.x;
    NormalizeVec3(&side);
    ScaleVec(&side, &side, sweep->sideAccel);
    CrossVec(&g_unitAxes[1], &vel, &axis);
    AxisAngleToMtx44(mtx.m, &axis, sweep->angle);
    RotatePoint(&vel, &vel, mtx.m);
    ScaleVec(&vel, &vel, sweep->speed);
    accel.x = side.x;
    accel.y = -9.81f * sweep->gravityScale;
    accel.z = side.z;
    if (useExtraAccel) {
        s32 mode;

        if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
            mode = -1;
        } else {
            mode = g_levelData->activeItem;
        }
        if (mode != 0x10) {
            ScaleAddVec(&accel, &sweep->extraAccel, sweep->gravityScale * sweep->unk14, &accel);
        }
    }
    world = g_scene->octree;
    floorHeight = FindLowestNodeBottom();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    plane = &world->cachedPlane;
    minFall = -40.0f;
    step = 0;
    sweep->touchedNodes = NULL;
    zero = 0.0f;
    sweep->contactCount = 0;
    sweep->landed = 0;
    sweep->pathCount = 0;
    for (;; step++, prev = cur, cur = next) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = cur;
            }
        }
        ScaleAddVec(&next, &vel, 0.008333334f, &cur);
        ScaleAddVec(&vel, &accel, 0.008333334f, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        if (!(next.y < world->node.min.y)) {
            leaf = CollectLeavesInBox(world, &prev, &next);
            if (leaf == NULL) {
                continue;
            }
            if (!(FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight)) {
                goto faces;
            }
            if (sweep->path != NULL) {
                s32 j;
                s8 crossed = 0;

                path = sweep->path;
                d = &delta;

                for (j = 0; j < step && j < 4; j++) {
                    Vec *point = GetIndexedElement(path, step - j);

                    if (point == NULL) {
                        break;
                    }
                    SubVec(d, &next, point);
                    if (SegmentHitsPlane(plane, point, d, NULL)) {
                        crossed = 1;
                        break;
                    }
                }
                if (!crossed) {
                    goto faces;
                }
            }
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
        }
        if (FindNearestNodeAndStoreResult(world, &cur, &dist)) {
            f32 above = fabsf(dist - cur.y);
            f32 below = fabsf(floorHeight - next.y);

            LerpVec3(landing, &cur, &next, above / (above + below));
        } else {
            *landing = cur;
        }
        if (sweep->path != NULL) {
            Vec *slot;

            if (step + 1 < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step + 1);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = *landing;
            }
        }
        if (sweep->path != NULL) {
            sweep->pathCount = sweep->path->count;
        }
        return 1;
    faces:
        if (SegmentHitsLeafFaces(world, leaf, &cur, &next, &hitPoint)) {
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
            *landing = hitPoint;
            if (sweep->path != NULL) {
                Vec *slot;

                if (step + 1 < (s32) sweep->path->count) {
                    slot = GetIndexedElement(sweep->path, step + 1);
                } else {
                    slot = PushIndexedElement(sweep->path);
                }
                if (slot != NULL) {
                    *slot = *landing;
                }
            }
            if (sweep->path != NULL) {
                sweep->pathCount = sweep->path->count;
            }
            return 1;
        }
    }
}

/**
 * @note Address: 0x80040A14
 * @note Size: 0x5D8
 * @note Match: 100%
 *
 * Whether `node` touches the part of the swept path that lies beside it. The
 * node's box corners are taken into the query's frame (the node's
 * local-to-world matrix times the query's toLocal); their extent along the
 * path (axes[2]) picks the first and last of the `count` path points to
 * look at, found by guessing an index from the extent's share of the path's
 * length and walking along until the points' distances along the path
 * straddle it. The points between give the path's extent across and above
 * the node, and the distances along the path of the two end points replace
 * the node's. That box is the one handed to the node's own test: the point
 * test for shape kind 2, the box-corner tests (after turning its corners
 * back to the world with toWorld) for the others.
 */
s32 NodeTouchesSweepPath(SweepQuery *query, Actor *node, Vec *path, s32 count) {
    Vec corners[8];
    AlignedMtx44 mtx;
    Vec box[2];
    Vec zRel;
    Vec rel;
    s32 i;
    s64 first;
    s32 last;
    Vec *point;
    Vec *walk;
    Vec *corner;

    BuildNodeLocalToWorldMtx(mtx.m, node);
    ConcatMtx44(mtx.m, mtx.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, mtx.m);
    box[0].y = box[0].x = 3.4028235e+38f;
    box[0].z = corners[0].z;
    box[1].y = box[1].x = -3.4028235e+38f;
    box[1].z = corners[0].z;
    corner = &corners[1];
    for (i = 0; i < 7; i++, corner++) {
        if (box[0].z > corner->z) {
            box[0].z = corner->z;
        }
        if (box[1].z < corner->z) {
            box[1].z = corner->z;
        }
    }

    first = PathIndexBefore(query, path, count, box[0].z);
    last = PathIndexAfter(query, path, count, box[1].z);

    point = path + first;
    walk = point;
    for (i = first; i <= last; i++, walk++) {
        f32 across;

        SubVec(&rel, walk, path);
        across = query->axes[2][2] * rel.x - query->axes[2][0] * rel.z;
        if (box[0].x > across) {
            box[0].x = across;
        }
        if (box[1].x < across) {
            box[1].x = across;
        }
        if (box[0].y > rel.y) {
            box[0].y = rel.y;
        }
        if (box[1].y < rel.y) {
            box[1].y = rel.y;
        }
    }
    SubVec(&zRel, point, path);
    box[0].z = DotVec((Vec *) query->axes[2], &zRel);
    point = path + last;
    SubVec(&zRel, point, path);
    box[1].z = DotVec((Vec *) query->axes[2], &zRel);

    if ((node->flags & 3) != 2) {
        query->frameCorners[0].x = box[0].x;
        query->frameCorners[0].y = box[1].y;
        query->frameCorners[0].z = box[1].z;
        query->frameCorners[1].x = box[1].x;
        query->frameCorners[1].y = box[1].y;
        query->frameCorners[1].z = box[1].z;
        query->frameCorners[2].x = box[1].x;
        query->frameCorners[2].y = box[1].y;
        query->frameCorners[2].z = box[0].z;
        query->frameCorners[3].x = box[0].x;
        query->frameCorners[3].y = box[1].y;
        query->frameCorners[3].z = box[0].z;
        query->frameCorners[4].x = box[0].x;
        query->frameCorners[4].y = box[0].y;
        query->frameCorners[4].z = box[1].z;
        query->frameCorners[5].x = box[1].x;
        query->frameCorners[5].y = box[0].y;
        query->frameCorners[5].z = box[1].z;
        query->frameCorners[6].x = box[1].x;
        query->frameCorners[6].y = box[0].y;
        query->frameCorners[6].z = box[0].z;
        query->frameCorners[7].x = box[0].x;
        query->frameCorners[7].y = box[0].y;
        query->frameCorners[7].z = box[0].z;
        TransformPoints(query->toWorld, query->frameCorners, query->frameCorners, 8);
    }

    switch (node->flags & 3) {
    case 0:
    case 1:
        return TestAabbAgainstFrustum(node, query->frameCorners);
    case 3:
        return TestSphereVsOrientedBoxNode(node, query->frameCorners);
    case 2:
        return TestPointWithinScaledRadiusOfAabb(node, box, query->toLocal);
    default:
        return 0;
    }
}

/**
 * @note Address: 0x80040644
 * @note Size: 0x3D0
 * @note Match: 100%
 *
 * Builds g_sweepQuery for the part of `path` from `first`: its frame has the
 * horizontal direction from the first point to the last as axes[2], up as
 * axes[1] and the cross of the two as axes[0]; `frameMin`/`frameMax` get the
 * extent of the points in it (zero to the path's horizontal length along
 * axes[2], and across and up from the first point), and the box and origin
 * the first point, grown to hold every other. A path with no horizontal
 * length is left alone. CollectSweepQueryNodes then finds the nodes in the box; each one
 * that NodeTouchesSweepPath says the path touches is moved onto `sweep->touchedNodes`
 * and marked.
 *
 * Passing `count - first` straight to NodeTouchesSweepPath (not updating
 * `count`) gives retail's registers for the node walk.
 */
s32 CollectSweepPathNodes(MotionSweep *sweep, Vec *path, s32 first, s32 count) {
    Vec *dir = (Vec *) g_sweepQuery.axes[2];
    Vec *start = path + first;
    Vec *point;
    Vec rel;
    f32 length;
    s32 i;
    Actor *node;

    length = ComputeNormalizedXZDelta(dir, start, &(path + count)[-1]);
    if (length < 1e-07f) {
        return 0;
    }
    *(Vec *) g_sweepQuery.axes[1] = g_unitAxes[1];
    CrossVec((Vec *) g_sweepQuery.axes[1], dir, (Vec *) g_sweepQuery.axes[0]);
    g_sweepQuery.frameMax.y = g_sweepQuery.frameMax.x = g_sweepQuery.frameMin.z = g_sweepQuery.frameMin.y = g_sweepQuery.frameMin.x = 0.0f;
    g_sweepQuery.frameMax.z = length;
    g_sweepQuery.origin = g_sweepQuery.boxMin = g_sweepQuery.boxMax = *start;
    g_sweepQuery.hasToLocal = 0;

    for (i = first + 1, point = path + i; i < count; i++, point++) {
        f32 across;

        SubVec(&rel, point, start);
        across = g_sweepQuery.axes[2][2] * rel.x - dir->x * rel.z;
        if (g_sweepQuery.frameMax.x < across) {
            g_sweepQuery.frameMax.x = across;
        } else if (g_sweepQuery.frameMin.x > across) {
            g_sweepQuery.frameMin.x = across;
        }
        if (g_sweepQuery.frameMax.y < rel.y) {
            g_sweepQuery.frameMax.y = rel.y;
        } else if (g_sweepQuery.frameMin.y > rel.y) {
            g_sweepQuery.frameMin.y = rel.y;
        }
        if (g_sweepQuery.boxMin.x > point->x) {
            g_sweepQuery.boxMin.x = point->x;
        }
        if (g_sweepQuery.boxMin.y > point->y) {
            g_sweepQuery.boxMin.y = point->y;
        }
        if (g_sweepQuery.boxMin.z > point->z) {
            g_sweepQuery.boxMin.z = point->z;
        }
        if (g_sweepQuery.boxMax.x < point->x) {
            g_sweepQuery.boxMax.x = point->x;
        }
        if (g_sweepQuery.boxMax.y < point->y) {
            g_sweepQuery.boxMax.y = point->y;
        }
        if (g_sweepQuery.boxMax.z < point->z) {
            g_sweepQuery.boxMax.z = point->z;
        }
    }

    if (CollectSweepQueryNodes(&g_sweepQuery)) {
        BuildSweepQueryToLocal(&g_sweepQuery, 0.0f, 1.0f);

        node = g_sweepQuery.hits;
        while (node != NULL) {
            if (NodeTouchesSweepPath(&g_sweepQuery, node, start, count - first)) {
                Actor *next = node->listNext;

                node->listNext = sweep->touchedNodes;
                sweep->touchedNodes = node;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
                node = next;
            } else {
                node = node->listNext;
            }
        }
        return 1;
    }
    return 0;
}

/* |v|^2, PSVECSquareMag's sequence */
static inline f32 SquareMagVec(register Vec *v) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 z;

    asm {
        psq_l   xy, 0(v), 0, 0
        psq_l   z, 8(v), 1, 0
        ps_mul  xy, xy, xy
        ps_madd z, z, z, xy
        ps_sum0 xy, z, xy, xy
    }
    return xy;
#else // clang-format on
    return C_VECSquareMag(v);
#endif
}

/**
 * @note Address: 0x800403BC
 * @note Size: 0x288
 * @note Match: 100%
 *
 * Intersects the segment with the polygon's plane: it must head into the
 * front (a segment that is parallel, or leaves the front, misses) and reach
 * the plane before its end. The point it reaches is stored in `segment->hit`.
 * That point is then rejected if all the vertices lie on one side of it along
 * some axis, and otherwise checked against every edge: it must not be on the
 * outer side of any edge that is long enough to have one.
 * The edge's squared length uses PSVECSquareMag's sequence (one load per
 * half), not DotVec, which is why it gets its own helper.
 */
s32 SegmentHitsPolygon(Segment *segment, s32 count, Vec *vertices, Vec *normal) {
    f32 facing;
    f32 t;
    s32 sides;
    s32 i;
    Vec *v;
    Vec *prev;
    Vec *last;

    facing = DotVec(&segment->delta, normal);
    if (fabsf(facing) < 1e-07f) {
        return 0;
    }
    if (facing > 0.0f) {
        return 0;
    }
    t = -(-DotVec(normal, vertices) + DotVec(&segment->origin, normal)) / facing;
    if (t <= 0.0f || t >= 1.0f) {
        return 0;
    }
    ScaleAddVec(&segment->hit, &segment->delta, t, &segment->origin);

    sides = 0x3F;
    v = vertices;
    for (i = 0; i < count; i++, v++) {
        f32 d;

        d = v->x - segment->hit.x;
        if (fabsf(d) < 1e-07f) {
            sides &= ~3;
        } else if (d < 0.0f) {
            sides &= ~1;
        } else {
            sides &= ~2;
        }
        d = v->y - segment->hit.y;
        if (fabsf(d) < 1e-07f) {
            sides &= ~0xC;
        } else if (d < 0.0f) {
            sides &= ~4;
        } else {
            sides &= ~8;
        }
        d = v->z - segment->hit.z;
        if (fabsf(d) < 1e-07f) {
            sides &= ~0x30;
        } else if (d < 0.0f) {
            sides &= ~0x10;
        } else {
            sides &= ~0x20;
        }
    }
    if (sides != 0) {
        return 0;
    }

    last = vertices + (count - 1);
    for (i = 0; i < count; i++, vertices++) {
        Vec edge;
        Vec toHit;
        Vec cross;

        prev = last;
        last = vertices;
        SubVec(&edge, vertices, prev);
        SubVec(&toHit, &segment->hit, prev);
        CrossVec(&edge, &toHit, &cross);
        if (!(SquareMagVec(&cross) < 1e-07f)) {
            if (DotVec(&cross, normal) < -1e-07f) {
                return 0;
            }
        }
    }
    return 1;
}

/**
 * @note Address: 0x800401F4
 * @note Size: 0x1C8
 * @note Match: 100%
 *
 * Narrows the range [*lo, *hi] of `elements` (sorted by key) to the part
 * whose keys reach between `a` and `b` (a <= b). When the first key is below
 * `a`, the range is cut down to start at the last element not above `a`
 * and end at the first one above `b`; when it is entirely below `a` it is
 * cut from the far end instead. When the first key is above `b` the same is
 * done downwards. Returns whether the range is still non-empty; with the
 * first key between `a` and `b` nothing changes and it returns 1.
 */
BOOL NarrowSortedRange(KeyedElement *elements, s32 *lo, s32 *hi, f32 a, f32 b) {
    s32 first = *lo;
    s32 last = *hi;
    f32 key = elements[first].key;
    s32 i;
    s32 j;

    if (key < a) {
        if (elements[last].key > a) {
            for (i = first + 1; i < last; i++) {
                if (elements[i].key > a) {
                    break;
                }
            }
            first = i - 1;
            for (j = i; j < last; j++) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j < last) {
                last = j;
            }
        } else {
            for (i = last - 1; i > first; i--) {
                if (elements[i].key > a) {
                    break;
                }
            }
            last = i + 1;
            for (j = i; j > first; j--) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j > first) {
                first = j;
            }
        }
    } else if (key > b) {
        for (i = first + 1; i < last; i++) {
            if (elements[i].key < b) {
                break;
            }
        }
        first = i - 1;
        for (j = i; j < last; j++) {
            if (elements[j].key < a) {
                break;
            }
        }
        if (j < last) {
            last = j;
        }
    } else {
        return TRUE;
    }
    *lo = first;
    *hi = last;
    return first < last;
}

/**
 * @note Address: 0x8003F13C
 * @note Size: 0x10B8
 * @note Match: 99.01% (fuzzy) 249 (objcmp) 249 (rawdiff)
 *
 * The contacts of the sweep along the `count` points of `path` with `node`, a
 * collision face mesh, written to `out` (one per leg that crosses it, at
 * most two); returns how many. Only the part of the path beside the node is
 * looked at: its box corners in the query's frame give the first and last
 * points along the path, and the corners' heights narrow that further
 * (NarrowSortedRange; the first corner's height is left out of that, as it is
 * in retail). With the whole stretch before the arc's apex it
 * tests the chord from the first point to the apex and then the one from the
 * apex to the last; otherwise the chord from the first to the last, and when
 * that misses each leg in turn until one crosses. A contact records the
 * leg's first point index, the node and the point on the node, in the world.
 *
 * NonMatching: register allocation differs (the path, output and shape
 * pointers sit one register lower than in retail).
 *
 * Not equivalent: retail recomputes &shape->faceMesh (addi rN, shape, 0x30)
 * for the second LegHitsFaceMesh of the apex pair, where ours reuses the
 * first call's, so ours is one instruction short there. Giving the pair
 * (or the loop) its own faceMesh local, or dropping the loop's, does not
 * reproduce it.
 */
s32 CollectNodeSweepContacts(SweepQuery *query, Actor *node, Vec *path, int count, int apexStep, SweepContact *out) {
    Vec corners[8];
    AlignedMtx44 mtx;
    AlignedMtx44 nodeToWorld;
    Vec hit;
    ShapeRecord *shape;
    f32 zRange[2]; /* the corners' lowest and highest z */
    f32 lowest;
    f32 highest;
    s32 first;
    s32 last;
    s32 found;
    s32 i;

    BuildNodeLocalToWorldMtx(nodeToWorld.m, node);
    ConcatMtx44(mtx.m, nodeToWorld.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, mtx.m);
    zRange[0] = corners[0].z;
    zRange[1] = zRange[0];
    lowest = 3.4028235e+38f;
    highest = -3.4028235e+38f;
    for (i = 1; i < 8; i++) {
        if (zRange[0] > corners[i].z) {
            zRange[0] = corners[i].z;
        }
        if (zRange[1] < corners[i].z) {
            zRange[1] = corners[i].z;
        }
    }
    first = PathIndexBefore(query, path, count, zRange[0]);
    last = PathIndexAfter(query, path, count, zRange[1]);
    if (first == last) {
        return 0;
    }
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, nodeToWorld.m);
    for (i = 1; i < 8; i++) {
        if (lowest > corners[i].y) {
            lowest = corners[i].y;
        }
        if (highest < corners[i].y) {
            highest = corners[i].y;
        }
    }
    if (NarrowSortedRange((KeyedElement *) path, &first, &last, lowest, highest) == 0) {
        return 0;
    }
    /* Inline copy of GetActorShape: calling it changes this function's code. */
    shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
    BuildNodeWorldToLocalMtx(mtx.m, node);
    if (first < apexStep && apexStep > last) {
        found = 0;
        if (LegHitsFaceMesh(&path[first], &path[apexStep], mtx.m, &shape->faceMesh, &hit)) {
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found = 1;
            out->key = first;
            out->node = node;
            out++;
        }
        if (LegHitsFaceMesh(&path[apexStep], &path[last], mtx.m, &shape->faceMesh, &hit)) {
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found++;
            out->key = first;
            out->node = node;
        }
        return found;
    }
    if (LegHitsFaceMesh(&path[first], &path[last], mtx.m, &shape->faceMesh, &hit)) {
        TransformPoint(&out->position, &hit, nodeToWorld.m);
        out->key = first;
        out->node = node;
        return 1;
    }
    for (i = first; i < last; i++) {
        ShapeFaceMesh *faceMesh = &shape->faceMesh;
        if (LegHitsFaceMesh(&path[i], &path[i + 1], mtx.m, faceMesh, &hit)) {
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            out->key = i;
            out->node = node;
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8003F12C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * qsort comparator for the contacts of a motion sweep (CollectSweepHits): orders
 * them by their first field.
 */
int CompareSweepContacts(const void *a, const void *b) {
    return ((const SweepContact *) a)->key - ((const SweepContact *) b)->key;
}

/**
 * @note Address: 0x8003ED64
 * @note Size: 0x3C8
 * @note Match: 100%
 *
 * Collects what the sweep along `sweep->path` hits. Clears the contact mark
 * (0x80000) on every live pool node of type above 2, has CollectSweepPathNodes find
 * the nodes it touches, then for each of the scene's two collision-node lists
 * (field0x18, then field0x14) finds the nodes the path's segment (first to
 * last point) passes, builds the query's world-to-frame matrix on first use
 * (the transpose of its axes, moved by -origin), and appends what
 * CollectNodeSweepContacts reports for each node to the contact list, marking the node.
 * The contacts are then sorted. Returns 0 (at once when there is no path).
 */
s32 CollectSweepHits(MotionSweep *sweep) {
    u8 *pool;
    Actor *node;
    s32 i;
    Vec *points;

    sweep->touchedNodes = NULL;
    sweep->contactCount = 0;
    if (sweep->path == NULL) {
        return 0;
    }
    pool = (u8 *) g_scene->actorPool;
    node = (Actor *) pool;
    /* `node` walks from the pool header, 0x10 bytes before slots[i], so
     * +0x26/+0x20 are slots[i].type/.flags (the typed walk changes the
     * addressing). */
    for (i = 0; i < ((ActorPool *) pool)->highWater; i++) {
        if (*(u8 *) ((u8 *) node + 0x26) > 2) {
            *(u32 *) ((u8 *) node + 0x20) &= ~SWEEP_NODE_FLAG_CONTACT;
        }
        node = (Actor *) ((u8 *) node + 0x80);
    }
    points = GetIndexedElementData(sweep->path);
    CollectSweepPathNodes(sweep, points, 0, sweep->pathCount);
    CollectSweepContacts(sweep, g_scene->field0x18, points);
    CollectSweepContacts(sweep, g_scene->field0x14, points);
    if (sweep->contactCount > 1) {
        qsort(sweep->contacts, sweep->contactCount, sizeof(SweepContact), CompareSweepContacts);
    }
    return 0;
}

/* This TU's own literal-pool copies of shared constant VALUES (each already
 * has an identically-VALUED sibling declared elsewhere under a different
 * name/address - e.g. kFloatOne in game/Mtx44Identity.c - but retail keeps a
 * SEPARATE per-translation-unit .sdata2 slot per real MWCC literal-pooling
 * behavior, confirmed by reading the raw bytes at each of these addresses
 * directly out of the retail DOL). */

/* Real 3x3 identity matrix (confirmed via raw retail .data bytes: rows
 * (1,0,0)/(0,1,0)/(0,0,1), 1 trailing 0.0f pad float to round out the real
 * 0x28-byte object) - this function only ever reads row[1] (the Y axis) out
 * of it, for the cross(YAxis, delta) perpendicular calc below. */

/* Not yet decompiled elsewhere (real address 0x80141740, size 0x150) - real
 * 2-pointer-argument shape confirmed via direct disasm at its own entry
 * (dereferences params4[0]/[1]/[2]/[3], all 4 slots, not just 1): looks like
 * a gradient/HSV-style color sampler (params4 = {t, 1.0f, 1.0f, 0.0f} at
 * every call site here, only the first slot varies per vertex). */

/**
 * @note Address: 0x8003E8FC
 * @note Size: 0x468
 * @note Match: 99.63% (fuzzy) 17 (objcmp) 17 (rawdiff) equivalent
 *
 * Draws the rainbow shot-aiming preview ribbon through the points of
 * `sweep->path`, called each frame by the three level-state updates while
 * the shot is being aimed. `flag` is unused.
 *
 * With an unlit, unculled additive-blend render state it draws one
 * triangle strip of two vertices per point, walking the points from the
 * newest back to the first. Each point's color is HsvToRgb of
 * {hue, 1, 1, 0} quantized to bytes through GQR 2, with an alpha of
 * 255 * fade; the hue starts at `sweep->ribbonHue` and drops by 0.005 per
 * point (wrapping below 0), and the fade climbs from 0.25 by 0.25 / count.
 * The ribbon's sideways direction is the normalized cross product of the Y
 * axis with the step back to the older point; point 0, drawn last, reuses
 * point 1's direction (and with a single point it is never set, as in
 * retail). The two vertices sit 0.125 to either side.
 *
 * NonMatching: float register numbering.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 2, which only psq_l/psq_st can do.
 */
void DrawChampionAimRibbon(MotionSweep *sweep, s32 flag) {
    IndexedElementArray *rec = sweep->path;

    if (rec != NULL) {
        s32 count = rec->count;

        if (count > 0) {
            Vec *points = (Vec *) rec->data;
            Vec *cur = points + count - 1;
            Mtx44 mtx;
            f32 rgb[4];
            AlignedVec4 params;
            Vec pos;
            Vec perp;
            u8 finalColor[4];
            u8 rgba[4];
            f32 fadeStep;
            f32 fadeFrac;
            s32 i;
            register f32 quantScale;
            register f32 alphaScale;
            register f32 tStep;
            register f32 zero;

            Mtx44Identity(mtx);
            SetChannelMtx(0, mtx);
            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 0U);
            BindTexture(NO_TEXTURE);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_TYPE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
            SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
            SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3);
            SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3);
            SetChannelParams(0, 0xF, 0, 0, 0, 1);
            SetChannelParams(2, 0xF, 0, 0, 0, 1);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
            SetTexCoordGenCount(0);
            SetTevOrder(0, 0xFF, 0xFF, 4);
            FlushChannelState();

            params.v[2] = 1.0f;
            params.v[1] = 1.0f;
            params.v[0] = sweep->ribbonHue;
            params.v[3] = 0.0f;
            fadeFrac = 0.25f;
            fadeStep = 0.25f / count;
            alphaScale = 255.0f;
            tStep = 0.005f;
            zero = 0.0f;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, count * 2);

            {
                register const f32 *scalep = g_colorQuantizeScale255;

                /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
                asm {
                    psq_l quantScale, 0(scalep), 0, 0
                }
#endif // clang-format on
            }

            for (i = count; i > 0; i--, cur--) {
                HsvToRgb(rgb, params.v);
                {
                    register f32 ba;
                    register f32 *src = rgb;
                    register f32 rg;
                    register u8 *dst = rgba;

                    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l rg, 0(src), 0, 0
                        psq_l ba, 8(src), 0, 0
                        ps_mul rg, rg, quantScale
                        ps_mul ba, ba, quantScale
                        psq_st rg, 0(dst), 0, 2
                        psq_st ba, 2(dst), 0, 2
                    }
#endif // clang-format on
                }
                *(u32 *) finalColor = *(u32 *) rgba;
                finalColor[3] = (u8) (s32) (alphaScale * fadeFrac);

                if (i > 1) {
                    SubVec(&pos, cur - 1, cur);
                    CrossVec(&g_unitAxes[1], &pos, &perp);
                    NormalizeVec3(&perp);
                }

                ScaleAddVec(&pos, &perp, -0.125f, cur);
                GXPosition3f32(pos.x, pos.y, pos.z);
                GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);
                ScaleAddVec(&pos, &perp, 0.125f, cur);
                GXPosition3f32(pos.x, pos.y, pos.z);
                GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);

                params.v[0] -= tStep;
                if (params.v[0] < zero) {
                    params.v[0] += 1.0f;
                }
                fadeFrac += fadeStep;
            }
            GXEnd();

            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2U);
        }
    }
}
