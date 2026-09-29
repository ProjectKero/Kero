#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_800B0384.h"
#include "game/fn_800B6FE0.h"
#include "game/fn_80011624.h"

extern const f32 lbl_8029CAE0; /* -FLT_MAX, "no candidate yet" sentinel */
extern const f32 lbl_8029CAE4;
extern const f32 lbl_8029CAE8; /* 0.5f */

/**
 * @note Address: 0x80011624
 * @note Size: 0x188
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_80011BA8: the height of the ground under `pos` for `actor`
 * (`obj` holds its reach: +0x80 for the node search, +0xF0 as the highest a
 * steppable surface may be). Starts from the octree's nearest surface
 * (-1 when there is none), then takes the highest steppable node below that
 * reach, then the floor and the ceiling of the ground probe when they are
 * within half a unit of the current height. Stores the height back in
 * pos[1], gives the node the result came from to `hitOut` (if not NULL) and
 * returns the kind of surface found.
 */
s32 fn_80011624(void *actor, void *obj, f32 *pos, CollisionNode **hitOut) {
    s32 code;
    CollisionNode *node;
    CollisionNode *hit;
    GroundProbe probe;
    f32 best;
    f32 out[3];
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = *(Vec *) pos;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &best) == 0) {
        code = -1;
        best = lbl_8029CAE0;
    }
    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));
    for (; node != NULL; node = node->resultNext) {
        if ((node->flags & COLLISION_NODE_FLAG_STEPPABLE) &&
            TestVerticalProbeVsCollisionNode(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0 &&
            best < out[1] && out[1] < *(f32 *) ((u8 *) obj + 0xF0)) {
            best = out[1];
            hit = node;
            code = 3;
        }
    }
    bits = fn_800B0384(&probe);
    if ((bits & 1) && best < probe.floorY && pos[1] - probe.floorY < lbl_8029CAE8) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && best < probe.ceilY && probe.ceilY - pos[1] < lbl_8029CAE8) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    pos[1] = best;
    return code;
}
