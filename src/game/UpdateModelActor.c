#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DispatchActorMovementState.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/Scene.h"
#include "game/UpdateFollowerActor.h"
#include "game/UpdateWalkerPose.h"
#include "game/UpdateActorWalker.h"
#include "game/UpdateModelActor.h"

/**
 * @note Address: 0x80022B8C
 * @note Size: 0x130
 * @note Match: 86.64% (fuzzy)
 *
 * The per-frame callback of render-slot nodes (treeState 4, entry 3 of the
 * table TickCollisionTreeSiblings dispatches through): the node's pose byte (subtype)
 * picks which updater steps it by the frame time. Poses 1/14 and 13/15
 * share updaters (UpdateActorWalker, UpdateFollowerActor), 2 is the movement state
 * machine, 3/5 switch to animation 0 if one is set, 6/7 only advance the
 * animation timer, and 8-12 are the posed slot's own steps. Poses 0 and 4
 * and any outside 0-15 do nothing. Returns 0 (retail's li r3, 0 before the
 * epilogue), like the other treeState callbacks.
 *
 * NonMatching: retail also saves f31 (unused in the body) and stores the
 * callee-saved GPRs in another order; no source form found that
 * reserves it. Its jump table is this unit's own .data.
 */
s32 UpdateModelActor(Scene *scene, Actor *actor) {
    RenderSlotExtraData *extra = (RenderSlotExtraData *) actor->extraData;
    BOOL advanceTimer = FALSE;

    switch (actor->subtype) {
    case 1:
    case 14:
        UpdateActorWalker(actor, extra, scene->frameDt);
        break;
    case 13:
    case 15:
        UpdateFollowerActor(actor, extra, scene->frameDt);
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
        UpdatePosedActor(actor, extra, scene->frameDt);
        break;
    case 11:
        UpdateIdleModelActor(actor, extra, scene->frameDt);
        break;
    case 12:
        UpdateWalkerPose(actor, extra, scene->frameDt);
        break;
    }
    if (advanceTimer) {
        AdvanceAnimTimerAndEvaluate(actor, scene->frameDt);
    }
    return 0;
}
