#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/CollisionNode.h"
#include "game/MtxRowConcat.h"
#include "game/NodeTouchesSweepPath.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/SweepQuery.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/TransformPoints.h"

/**
 * @note Address: 0x80040A14
 * @note Size: 0x5D8
 * @note Match: 92.71% (fuzzy)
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
 *
 * NonMatching: register numbering (retail's saved registers run query, node,
 * path, count from r28; this has count in r28).
 */
s32 NodeTouchesSweepPath(SweepQuery *query, CollisionNode *node, Vec *path, s32 count) {
    Vec corners[8];
    AlignedMtx44 mtx;
    Vec box[2];
    Vec zRel;
    Vec rel;
    Vec startRel;
    Vec endRel;
    s32 i;
    s32 first;
    s32 last;
    Vec *walk;
    Vec *point;
    f32 z;

    BuildNodeLocalToWorldMtx(mtx.m, node);
    ConcatMtx44(mtx.m, mtx.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, mtx.m);
    box[0].x = kSweepFltMax;
    box[0].y = kSweepFltMax;
    box[0].z = corners[0].z;
    box[1].x = kSweepNegFltMax;
    box[1].y = kSweepNegFltMax;
    box[1].z = corners[0].z;
    walk = &corners[1];
    for (i = 0; i < 7; i++, walk++) {
        if (box[0].z > walk->z) {
            box[0].z = walk->z;
        }
        if (box[1].z < walk->z) {
            box[1].z = walk->z;
        }
    }

    z = box[0].z;
    if (lbl_8029D27C > z) {
        first = 0;
    } else if (z > query->frameMax.z) {
        first = count - 1;
    } else {
        first = (s32) (((f32) count * z) / query->frameMax.z);
        walk = path + first;
        SubVec(&startRel, walk, path);
        if (DotVec((Vec *) query->axes[2], &startRel) < z) {
            while (TRUE) {
                first++;
                walk++;
                if (first >= count) {
                    break;
                }
                SubVec(&startRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &startRel) < z)) {
                    break;
                }
            }
            first--;
        } else if (DotVec((Vec *) query->axes[2], &startRel) > z) {
            while (TRUE) {
                first--;
                walk--;
                if (first < 0) {
                    first = 0;
                    break;
                }
                SubVec(&startRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &startRel) > z)) {
                    break;
                }
            }
        }
    }

    z = box[1].z;
    if (z > query->frameMax.z) {
        last = count - 1;
    } else if (z < lbl_8029D27C) {
        last = 0;
    } else {
        last = (s32) (((f32) count * z) / query->frameMax.z);
        walk = path + last;
        SubVec(&endRel, walk, path);
        if (DotVec((Vec *) query->axes[2], &endRel) < z) {
            while (TRUE) {
                last++;
                walk++;
                if (last >= count) {
                    last = count - 1;
                    break;
                }
                SubVec(&endRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &endRel) < z)) {
                    break;
                }
            }
        } else if (DotVec((Vec *) query->axes[2], &endRel) > z) {
            while (TRUE) {
                last--;
                walk--;
                if (last < 0) {
                    break;
                }
                SubVec(&endRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &endRel) > z)) {
                    break;
                }
            }
            last++;
        }
    }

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
        Vec *out = query->frameCorners;

        out[0].x = box[0].x;
        out[0].y = box[1].y;
        out[0].z = box[1].z;
        out[1].x = box[1].x;
        out[1].y = box[1].y;
        out[1].z = box[1].z;
        out[2].x = box[1].x;
        out[2].y = box[1].y;
        out[2].z = box[0].z;
        out[3].x = box[0].x;
        out[3].y = box[1].y;
        out[3].z = box[0].z;
        out[4].x = box[0].x;
        out[4].y = box[0].y;
        out[4].z = box[1].z;
        out[5].x = box[1].x;
        out[5].y = box[0].y;
        out[5].z = box[1].z;
        out[6].x = box[1].x;
        out[6].y = box[0].y;
        out[6].z = box[0].z;
        out[7].x = box[0].x;
        out[7].y = box[0].y;
        out[7].z = box[0].z;
        TransformPoints(query->toWorld, out, out, 8);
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
