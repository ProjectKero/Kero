#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fabsf.h"
#include "game/fn_800AFC50.h"
#include "game/fn_80012BD4.h"

extern const f32 lbl_8029CAE0; /* -FLT_MAX, "no candidate yet" sentinel */
extern const f32 lbl_8029CAE4;

/**
 * @note Address: 0x80012BD4
 * @note Size: 0x230
 * @note Match: 98.7% (fuzzy)
 *
 * The ground lookup of the corridor movement states. If the state (`obj`)
 * still tracks a node (obj+8) and it holds, uses it: `outNormal` is the
 * actor's second basis row, pos[1] the probe height plus obj+0x9C, and the
 * node is returned. Otherwise forgets it and takes the octree's nearest
 * surface (marking the octree "no ground" with 0x8000 when there is none),
 * then tries the single-node ground probe of each entry under obj+0x110
 * (count at +0x94, nodes from +0xA8, 0x14 bytes apart): a floor surface wins
 * when it is closer to `pos` than the current best, a ceiling one when it is
 * within the state's reach (obj+0xF0) or closer too. The winner's normal goes
 * to `outNormal`. Stores the octree's mark in obj+0x114 (0 when a node won),
 * moves pos[1] to the best height plus obj+0x9C and returns the winning
 * node. Real struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: register numbering and the switch's compare order (retail
 * tests for 1 first, this compile for 2), plus retail's absolute value is a
 * paired-single ps_abs where fabsf here compiles to an fabs.
 */
void *fn_80012BD4(Actor *actor, void *obj, f32 *pos, Vec *outNormal) {
    u8 *state = (u8 *) obj;
    CollisionNode *tracked = *(CollisionNode **) (state + 8);
    u8 *entries = *(u8 **) (state + 0x110);
    CollisionNode *found;
    f32 out[3];
    f32 best;
    GroundProbe probe;
    u8 *entry;
    s32 i;
    f32 distance;

    if (tracked != NULL) {
        if (TestVerticalProbeVsCollisionNode(tracked, actor, pos, out, lbl_8029CAE4) != 0) {
            *outNormal = actor->rot[1];
            pos[1] = out[1] + *(f32 *) (state + 0x9C);
            return tracked;
        }
        *(CollisionNode **) (state + 8) = NULL;
    }
    found = NULL;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, pos, &best) == 0) {
        *(u16 *) ((u8 *) g_scene->field0x1C + 0x370) = 0x8000;
        best = lbl_8029CAE0;
    }
    entry = entries;
    for (i = 0; i < *(s32 *) (entries + 0x94); i++) {
        probe.node = *(CollisionNode **) (entry + 0xA8);
        probe.pos = *(Vec *) pos;
        switch (fn_800AFC50(&probe)) {
        case 1:
            distance = pos[1] - probe.floorY;
            if (distance < fabsf(best - pos[1])) {
                best = probe.floorY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        case 2:
            if (probe.ceilY <= *(f32 *) (state + 0xF0) || probe.ceilY - pos[1] < fabsf(best - pos[1])) {
                best = probe.ceilY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        }
        entry += 0x14;
    }
    if (found != NULL) {
        *(u16 *) (state + 0x114) = 0;
    } else {
        *(u16 *) (state + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
    }
    if (best > lbl_8029CAE0) {
        pos[1] = best + *(f32 *) (state + 0x9C);
    }
    return found;
}
