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
#include "game/FindGroundReachFraction.h"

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
