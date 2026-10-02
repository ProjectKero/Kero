#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/TestVerticalProbeVsActor.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/fn_800B6FE0.h"
#include "game/FindGroundHeightFromActorPos.h"


/**
 * @note Address: 0x800117AC
 * @note Size: 0x198
 * @note Match: 100% (fuzzy)
 *
 * Sibling of FindGroundHeightForActor that probes from `actor`'s own position and takes
 * the floor, ceiling and platform surfaces of the ground probe when they lie
 * below the reach in `obj` (+0xF0) and above the best height so far. Stores
 * the height found in `heightOut`, gives the node it came from to `hitOut`
 * (if not NULL) and returns the kind of surface found.
 */
s32 FindGroundHeightFromActorPos(void *actor, void *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    Actor *node;
    Actor *hit;
    GroundProbe probe;
    f32 best;
    f32 out[3];
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = ((Actor *) actor)->pos;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &best) == 0) {
        code = -1;
        best = lbl_8029CAE0;
    }
    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));
    for (; node != NULL; node = node->resultNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0 &&
            best < out[1] && out[1] < *(f32 *) ((u8 *) obj + 0xF0)) {
            best = out[1];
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
    if ((bits & 2) && probe.ceilY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.ceilY) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if ((bits & 4) && probe.platformY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.platformY) {
        best = probe.platformY;
        code = 2;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    *heightOut = best;
    return code;
}
