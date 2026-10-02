#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/CollectNodeSweepContacts.h"
#include "game/DolphinRuntimeState.h"
#include "game/MtxRowConcat.h"
#include "game/NarrowSortedRange.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SegmentHitsPolygon.h"
#include "game/SharedConstants.h"
#include "game/ShapeRecord.h"
#include "game/SweepContact.h"
#include "game/SweepQuery.h"
#include "game/TransformPoint.h"

/* The index of the last of the `count` points of `path` that does not run
 * beyond distance `z` along the query's path axis (the last when `z` is past
 * the end of the query, the first when it is before the start). The index is
 * guessed from `z`'s share of the length of the query and walked into
 * place. */
static inline s32 PathIndexBefore(SweepQuery *query, Vec *path, s32 count, f32 z) {
    Vec rel;
    Vec *walk;
    s32 i;

    if (lbl_8029D27C > z) {
        return 0;
    }
    if (z > query->frameMax.z) {
        return count - 1;
    }
    i = (s32) (((f32) count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    if (DotVec((Vec *) query->axes[2], &rel) < z) {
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
    } else if (DotVec((Vec *) query->axes[2], &rel) > z) {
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
    s32 i;

    if (z > query->frameMax.z) {
        return count - 1;
    }
    if (z < lbl_8029D27C) {
        return 0;
    }
    i = (s32) (((f32) count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    if (DotVec((Vec *) query->axes[2], &rel) < z) {
        while (TRUE) {
            i++;
            walk++;
            if (i >= count) {
                i = count - 1;
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) < z)) {
                break;
            }
        }
    } else if (DotVec((Vec *) query->axes[2], &rel) > z) {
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
        face += count + 1;
        if (SegmentHitsPolygon(segment, count, g_polygonScratch, normal) != 0) {
            return TRUE;
        }
        normal++;
    }
    return FALSE;
}

/**
 * @note Address: 0x8003F13C
 * @note Size: 0x10B8
 * @note Match: 87.49% (fuzzy)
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
 * NonMatching: written with the PsVec helpers; the paired-single sequences
 * and register use differ.
 */
s32 CollectNodeSweepContacts(SweepQuery *query, Actor *node, Vec *path, u16 count, s16 apexStep, SweepContact *out) {
    Vec corners[8];
    AlignedMtx44 nodeToWorld;
    AlignedMtx44 nodeToQuery;
    AlignedMtx44 toNode;
    Segment segment;
    Vec hit;
    ShapeRecord *shape;
    f32 low;
    f32 high;
    f32 lowest;
    f32 highest;
    s32 first;
    s32 last;
    s32 found;
    s32 i;

    BuildNodeLocalToWorldMtx(nodeToWorld.m, node);
    ConcatMtx44(nodeToQuery.m, nodeToWorld.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, nodeToQuery.m);
    low = corners[0].z;
    high = low;
    lowest = kSweepFltMax;
    highest = kSweepNegFltMax;
    for (i = 1; i < 8; i++) {
        if (low > corners[i].z) {
            low = corners[i].z;
        }
        if (high < corners[i].z) {
            high = corners[i].z;
        }
    }
    first = PathIndexBefore(query, path, count, low);
    last = PathIndexAfter(query, path, count, high);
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
    shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
    BuildNodeWorldToLocalMtx(toNode.m, node);
    if (first < apexStep && apexStep > last) {
        found = 0;
        TransformPoint(&segment.origin, &path[first], toNode.m);
        TransformPoint(&segment.delta, &path[apexStep], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found = 1;
            out->key = first;
            out->node = node;
            out++;
        }
        TransformPoint(&segment.origin, &path[apexStep], toNode.m);
        TransformPoint(&segment.delta, &path[last], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found++;
            out->key = first;
            out->node = node;
        }
        return found;
    }
    TransformPoint(&segment.origin, &path[first], toNode.m);
    TransformPoint(&segment.delta, &path[last], toNode.m);
    SubVec(&segment.delta, &segment.delta, &segment.origin);
    if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
        hit = segment.hit;
        TransformPoint(&out->position, &hit, nodeToWorld.m);
        out->key = first;
        out->node = node;
        return 1;
    }
    for (i = first; i < last; i++) {
        TransformPoint(&segment.origin, &path[i], toNode.m);
        TransformPoint(&segment.delta, &path[i + 1], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            out->key = i;
            out->node = node;
            return 1;
        }
    }
    return 0;
}
