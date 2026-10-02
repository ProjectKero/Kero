#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DispatchActorMovementState.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/Scene.h"
#include "game/UpdateFollowerRenderSlot.h"
#include "game/fn_80010690.h"
#include "game/UpdateRenderSlotWalker.h"
#include "game/sweep_data/UpdateRenderSlotNode.h"

/**
 * @note Address: 0x80022B8C
 * @note Size: 0x130
 *
 * The per-frame callback of render-slot nodes (treeState 4, entry 3 of the
 * table TickCollisionTreeSiblings dispatches through): the node's pose byte (subtype)
 * picks which updater steps it by the frame time. Poses 1/14 and 13/15
 * share updaters (UpdateRenderSlotWalker, UpdateFollowerRenderSlot), 2 is the movement state
 * machine, 3/5 switch to animation 0 if one is set, 6/7 only advance the
 * animation timer, and 8-12 are the posed slot's own steps. Poses 0 and 4
 * and any outside 0-15 do nothing.
 *
 * NonMatching: retail also saves f31 (unused in the body) and stores the
 * callee-saved GPRs in another order; no source form found that
 * reserves it. Its jump table is this unit's own .data.
 */
void UpdateRenderSlotNode(Scene *scene, Actor *actor) {
    RenderSlotExtraData *extra = (RenderSlotExtraData *) actor->extraData;
    BOOL advanceTimer = FALSE;

    switch (actor->subtype) {
    case 1:
    case 14:
        UpdateRenderSlotWalker(actor, extra, scene->frameDt);
        break;
    case 13:
    case 15:
        UpdateFollowerRenderSlot(actor, extra, scene->frameDt);
        break;
    case 2:
        DispatchActorMovementState(actor, extra, scene->frameDt);
        break;
    case 3:
    case 5:
        if (extra->animIndex != 0) {
            SwitchAnimChannel(actor, 0);
        }
        break;
    case 6:
    case 7:
        advanceTimer = TRUE;
        break;
    case 8:
        UpdateHubPosedCharacter(actor, extra, scene->frameDt);
        break;
    case 9:
        UpdateHubFollower(actor, extra, scene->frameDt);
        break;
    case 10:
        UpdatePosedRenderSlot(actor, extra, scene->frameDt);
        break;
    case 11:
        Nop_80047698(actor, extra, scene->frameDt);
        break;
    case 12:
        fn_80010690(actor, extra, scene->frameDt);
        break;
    }
    if (advanceTimer) {
        AdvanceAnimTimerAndEvaluate(actor, scene->frameDt);
    }
}
