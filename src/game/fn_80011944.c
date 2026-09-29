#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fabsf.h"
#include "game/fn_800B0384.h"
#include "game/fn_800B6FE0.h"
#include "game/fn_80011944.h"

extern const f32 lbl_8029CAE0; /* -FLT_MAX, "no candidate yet" sentinel */
extern const f32 lbl_8029CAE4;
extern const f32 lbl_8029CAEC;
extern const f32 lbl_8029CAF0;

/**
 * @note Address: 0x80011944
 * @note Size: 0x264
 * @note Match: 95.9% (fuzzy)
 *
 * Ground lookup for `actor` that also reports a hit on the octree's own
 * surface (code 5) and stays inside the state `obj`'s reach: the octree gives
 * the starting height (or -1 when it holds nothing there), and the surface
 * hit under `actor` is recorded in lbl_8029C088 when it is within obj+0x80
 * and below lbl_8029CAEC. Steppable nodes near `actor` (code 3), then the
 * ground probe's floor and ceiling (code 1) and platform (code 2) surfaces
 * replace it when higher and below the reach in obj+0xF0. Fails (-1) unless
 * the best height is at or above `actor`'s own and within lbl_8029CAF0 of it;
 * otherwise stores the height in `heightOut`, the node it came from in
 * `hitOut` (if not NULL) and returns the code.
 *
 * NonMatching: register allocation - retail keeps the query point's address
 * in a saved register and re-adds obj+0xEC at each use, where this compile
 * holds obj+0xEC in one; and retail's absolute value is a paired-single
 * ps_abs where fabsf compiles to an fabs.
 */
s32 fn_80011944(void *actor, void *obj, f32 *heightOut, CollisionNode **hitOut) {
    s32 code;
    OctreeNode *leaves;
    OctreeRoot *root;
    CollisionNode *node;
    CollisionNode *hit;
    Vec *surface;
    GroundProbe probe;
    Vec hitPos;
    f32 best;
    f32 dist;
    f32 out[3];
    s32 bits;

    probe.pos = ((Actor *) actor)->pos;
    hit = NULL;
    code = 0;
    root = g_scene->field0x1C;
    leaves = fn_800CA24C(root, (Vec *) ((u8 *) obj + 0xEC), &probe.pos);
    if (leaves != NULL) {
        surface = fn_800C98EC(root, leaves, &probe.pos, &dist);
        if (surface != NULL && fabsf(dist) < *(f32 *) ((u8 *) obj + 0x80) && surface->y < lbl_8029CAEC) {
            lbl_8029C088 = surface;
            code = 5;
        }
        if (fn_800CAEE0(root, leaves, (Vec *) ((u8 *) obj + 0xEC), &probe.pos, &hitPos) != 0) {
            best = hitPos.y;
        } else {
            fn_800CB750(root, leaves, &probe.pos, &best);
        }
    } else {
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
    if (((Actor *) actor)->pos.y <= best && lbl_8029CAF0 + ((Actor *) actor)->pos.y > best) {
        if (hitOut != NULL) {
            *hitOut = hit;
        }
        *heightOut = best;
        return code;
    }
    return -1;
}
