#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/FindFirstGroundHit.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/GroundProbe.h"
#include "game/MovementKindParams.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/BuildAabbCorners.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/CollectSweepQueryNodes.h"
#include "game/EnsureProbeOffset.h"
#include "game/FindGroundReachFraction.h"
#include "game/FindSteppableNodeAhead.h"
#include "game/SweepQuery.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/TransformPoints.h"

/**
 * @note Address: 0x80011DD0
 * @note Size: 0x34C
 * @note Match: 96.08% (fuzzy)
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
s32 FindGroundReachFraction(Actor *actor, RenderSlotExtraData *extra, f32 *dst, f32 reach) {
    GroundProbe probe;
    f32 nearest;
    f32 limit;
    f32 span;
    f32 fraction;
    f32 step;
    f32 distance;
    OctreeRoot *root;
    s32 bits;
    s32 found;
    s32 i;

    limit = lbl_80168EE0[extra->modelKind].unk08;
    span = reach + limit;
    ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], span, &actor->pos);
    root = g_scene->field0x1C;
    if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0) {
        nearest = lbl_8029CAE0;
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if (bits & 4) {
        if (probe.platformY < nearest) {
            step = lbl_8029CAE8;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step * lbl_8029CAE8;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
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
            found = 1;
        } else if ((bits & 2) && probe.ceilY - probe.pos.y <= lbl_8029CAF4) {
            step = lbl_8029CAE8;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step * lbl_8029CAE8;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
                if (FindSurfacesAboveAndBelow(&probe) & 2) {
                    fraction -= step;
                } else {
                    fraction += step;
                }
            }
            found = 1;
        } else {
            found = 0;
            fraction = lbl_8029CAF8;
            for (i = 0; i < 3; i++) {
                distance = fraction * span;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
                if (!(FindSurfacesAboveAndBelow(&probe) & 4)) {
                    found = 1;
                    break;
                }
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0 || !(nearest < probe.platformY)) {
                    fraction -= lbl_8029CAF0;
                } else {
                    break;
                }
            }
            if (found) {
                distance = span * fraction - limit;
                if (distance <= lbl_8029CAD4) {
                    fraction = lbl_8029CAD4;
                } else {
                    fraction = distance / reach;
                }
            }
        }
    } else {
        step = lbl_8029CAE8;
        fraction = step;
        for (i = 0; i < 4; i++) {
            step = step * lbl_8029CAE8;
            distance = fraction * reach + limit;
            ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
            if (FindFirstGroundHit(&probe) != 0) {
                fraction += step;
            } else {
                fraction -= step;
            }
        }
        found = 1;
    }
    *dst = fraction;
    return found;
}

/**
 * @note Address: 0x8001211C
 * @note Size: 0x560
 * @note Match: 97.53% (fuzzy)
 *
 * Looks for a steppable collision node ahead of `actor`: the box of its extents
 * grown `reach` along its facing (rot[2]) is made the frame of a SweepQuery
 * (CollectSweepQueryNodes finds the nodes around a wider, 4 times larger box
 * grown half as far again) and each node found that touches the box is tested
 * by what it is (a box or a capsule against the corners, a sphere by the
 * distance to the box). The last steppable (flag 0x100) one is kept as the
 * extra data's supportNode, which starts out cleared. Returns whether there
 * is one.
 *
 * NonMatching: EnsureProbeOffset's three uses of the extra data's +0x104 share
 * one hoisted address here where retail forms it separately (4 instructions
 * more), and the registers that follow are numbered differently.
 */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach) {
    RenderSlotExtraData *extra = actor->extraData;
    SweepQuery query;
    AlignedMtx44 mtx;
    Vec corners[8];
    Vec scaledMin;
    Vec scaledMax;
    f32 grow;
    Actor *node;
    s32 hit;
    s32 i;

    EnsureProbeOffset(actor, (u8 *) extra);
    AddVec(&query.origin, &extra->probeOffset, &actor->pos);
    grow = kProbeForwardScale * reach;
    *(Vec *) query.axes[0] = actor->rot[0];
    *(Vec *) query.axes[1] = actor->rot[1];
    *(Vec *) query.axes[2] = actor->rot[2];
    query.frameMin = actor->extentMin;
    query.frameMax.x = actor->extentMax.x;
    query.frameMax.y = actor->extentMax.y;
    query.frameMax.z = actor->extentMax.z + grow;
    BuildNodeLocalToWorldMtx(mtx.m, actor);
    ScaleVec(&scaledMin, &actor->extentMin, kProbeBoxScale);
    ScaleVec(&scaledMax, &actor->extentMax, kProbeBoxScale);
    scaledMax.z = actor->extentMax.z + grow;
    BuildAabbCorners(corners, &scaledMin.x, &scaledMax.x, mtx.m);
    query.boxMin.x = lbl_8029CB04;
    query.boxMin.y = lbl_8029CB04;
    query.boxMin.z = lbl_8029CB04;
    query.boxMax.x = lbl_8029CAE0;
    query.boxMax.y = lbl_8029CAE0;
    query.boxMax.z = lbl_8029CAE0;
    for (i = 0; i < 8; i++) {
        if (query.boxMin.x > corners[i].x) {
            query.boxMin.x = corners[i].x;
        }
        if (query.boxMin.y > corners[i].y) {
            query.boxMin.y = corners[i].y;
        }
        if (query.boxMin.z > corners[i].z) {
            query.boxMin.z = corners[i].z;
        }
        if (query.boxMax.x < corners[i].x) {
            query.boxMax.x = corners[i].x;
        }
        if (query.boxMax.y < corners[i].y) {
            query.boxMax.y = corners[i].y;
        }
        if (query.boxMax.z < corners[i].z) {
            query.boxMax.z = corners[i].z;
        }
    }
    query.hasToLocal = 0;
    if (CollectSweepQueryNodes(&query)) {
        ((RenderSlotExtraData *) actor->extraData)->supportNode = NULL;
        query.frameMax.z = actor->extentMax.z + reach;
        BuildSweepQueryCorners(&query);
        TransformPoints(query.toWorld, query.frameCorners, query.frameCorners, 8);
        for (node = query.hits; node != NULL; node = node->resultNext) {
            switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
            case 0:
            case 1:
                hit = TestAabbAgainstFrustum(node, query.frameCorners);
                break;
            case 3:
                hit = TestSphereVsOrientedBoxNode(node, query.frameCorners);
                break;
            case 2:
                BuildSweepQueryToLocal(&query, lbl_8029CAD4, lbl_8029CAE4);
                hit = TestPointWithinScaledRadiusOfAabb(node, &query.frameMin, query.toLocal);
                break;
            }
            if (hit != 0 && (node->flags & ACTOR_FLAG_STEPPABLE)) {
                ((RenderSlotExtraData *) actor->extraData)->supportNode = node;
            }
        }
        if (((RenderSlotExtraData *) actor->extraData)->supportNode != NULL) {
            return 1;
        }
    }
    return 0;
}
