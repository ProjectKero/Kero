#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/FindNearestSteppableNodeY.h"
#include "game/GameState.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/fabsf.h"
#include "game/fn_800B0384.h"
#include "game/fn_80010C58.h"

extern const f32 lbl_8029CA84; /* 0.0f */
extern const f32 lbl_8029CA88; /* 1.0f */
extern const f32 lbl_8029CA9C; /* -FLT_MAX */
extern const f32 lbl_8029CAA0; /* FLT_MAX */

/**
 * @note Address: 0x80010C58
 * @note Size: 0x328
 * @note Match: 99.78% (fuzzy)
 *
 * Settles `pos->y` (the actor's own position, or where it wants to go) onto
 * the ground under it. It looks for the ground height under `pos` in the
 * scene's octree and for a steppable node under the actor; a candidate
 * counts when it is within 1.0 of the current height, and the steppable
 * one wins unless the octree ground is clearly closer (and the step is not
 * above the current height by about a unit). Then a GroundProbe of the two
 * collision-node lists gives a floor and a ceiling; a floor above the
 * octree height, or a ceiling below it, replaces it and drops out of the
 * probe result. With any candidate found, pos->y takes the probe's octree
 * height when it is within 1.0 and closer than the candidate, otherwise the
 * candidate; with none, it takes the octree height when within 1.0.
 *
 * NonMatching: register numbering only (the steppable height and the 1.0
 * constant swap f2/f3).
 */
void fn_80010C58(Actor *actor, Vec *pos) {
    GroundProbe probe;
    f32 groundY;
    f32 stepY;
    void *stepNode;
    f32 best;
    f32 posY;
    RenderSlotExtraData *extra;
    s32 hasGround;
    s32 hasStep;
    s32 bits;

    groundY = lbl_8029CA9C;
    hasStep = 0;
    hasGround = 0;
    extra = (RenderSlotExtraData *) actor->extraData;
    probe.pos = *pos;
    probe.node = (CollisionNode *) actor;
    posY = pos->y;
    if (g_scene->field0x1C != NULL && FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &groundY) != 0 &&
        fabsf(posY - groundY) < lbl_8029CA88) {
        best = groundY;
        hasGround = 1;
    }
    if (FindNearestSteppableNodeY(actor, &probe.pos, &stepY, &stepNode, extra->modelScale) != 0) {
        if (fabsf(posY - stepY) < lbl_8029CA88) {
            hasStep = 1;
            if (fabsf(posY - groundY) - fabsf(posY - stepY) < lbl_8029CA84) {
                if (posY <= stepY && posY < lbl_8029CA88 + stepY) {
                    best = stepY;
                } else {
                    best = groundY;
                }
            } else {
                best = stepY;
            }
        }
    } else {
        best = groundY;
    }
    bits = fn_800B0384(&probe) & 3;
    switch (bits) {
    case 0:
        probe.floorY = lbl_8029CA9C;
        probe.ceilY = lbl_8029CAA0;
        break;
    case 1:
        if (probe.floorY > groundY) {
            bits &= ~1;
            groundY = probe.floorY;
            probe.floorY = lbl_8029CA9C;
        }
        break;
    case 2:
        if (probe.ceilY < groundY) {
            bits &= ~2;
            groundY = probe.ceilY;
            probe.ceilY = lbl_8029CAA0;
        }
        break;
    case 3:
        if (probe.floorY > groundY) {
            bits &= ~1;
            groundY = probe.floorY;
            probe.floorY = lbl_8029CA9C;
        }
        if (probe.ceilY < groundY) {
            bits &= ~2;
            groundY = probe.ceilY;
            probe.ceilY = lbl_8029CAA0;
        }
        break;
    }
    if (hasGround != 0 || hasStep != 0) {
        if (bits != 0) {
            if (fabsf(posY - groundY) < lbl_8029CA88) {
                if (fabsf(posY - groundY) - fabsf(posY - best) < lbl_8029CA84) {
                    pos->y = groundY;
                } else {
                    pos->y = best;
                }
            }
        } else {
            pos->y = best;
        }
    } else if (bits != 0 && fabsf(posY - groundY) < lbl_8029CA88) {
        pos->y = groundY;
    }
}
