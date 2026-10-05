#include "game/CheckObjectTrigger.h"
#include <dolphin/types.h>
#include <float.h>
#include "game/SharedConstants.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/Actor.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/GetGlobalStateField.h"
#include <game/GameState.h>
#include "game/TestPointInsideConvexFaceRegion.h"
#include "game/StartActorEvent.h"


#include "game/sweep_data/StepActorTrailTasks.h"
#include "game/UpdateModelActor.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/NumberPopup.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"
#include "game/UpdateParticleEmitter.h"
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ParticleTask.h"
#include "game/TickActorTrailPools.h"
#include "game/ActorTrails.h"
#include "game/DispatchActorMovementState.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/UpdateFollowerActor.h"
#include "game/UpdateWalkerPose.h"
#include "game/UpdateActorWalker.h"

typedef s32 (*ActorTypeCallback)(Scene *scene, Actor *node);

/* Indexed by Actor::treeState (0-12; retail's own table is
 * only sized for that range - treeState==13 falls into this same
 * dispatch path in TickCollisionTreeSiblings' switch but would read 1 past the
 * table's own end, an existing retail quirk transcribed as-is, not
 * fixed here). NULL slots mean "no callback for this treeState".
 * TickPositionedSoundEmitter is cast: retail compiled it as void (it
 * falls off the end without setting r3), while the others return 0 and the
 * dispatcher ignores the result. */

ActorTypeCallback g_actorTypeCallbacks[13] = {
    NULL,
    TreeStateCallbackNoop1,
    TreeStateCallbackNoop2,
    UpdateModelActor,
    TickActorTrailPools,
    StepActorTrailTasks,
    NULL,
    UpdateMotionNode,
    NULL,
    TickNumberPopup,
    CheckObjectTrigger,
    DispatchActorTick,
    (ActorTypeCallback) TickPositionedSoundEmitter,
};

/**
 * @note Address: 0x80022718
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * Walks a collision-tree sibling chain (`node`, then `node->next`),
 * dispatching each node's own callback (`g_actorTypeCallbacks[treeState - 1]`;
 * type 0 has no entry, gated on `unk17 != 0xff` and the
 * `ACTOR_FLAG_DISABLED` bit), then recurses into `node->child`
 * (skipped for a disabled `treeState == 2` node), then - for a
 * `treeState == 2` node with an unconfirmed flag bit 0x01000000 set -
 * resets the node's own AABB to empty (`+FLT_MAX`/`-FLT_MAX`,
 * FLT_MAX and -FLT_MAX) and re-derives it via
 * `MergeAabbTreeRecursive(node, node->child)`, clearing that bit
 * afterward.
 *
 * A `treeState <= 0xD` node's callback/AABB-reset path is chosen by a
 * SELF-REFERENTIAL jump table (.data at 0x801665DC): each entry is one of 4 addresses INSIDE this same
 * function's own body (this project's game/GameStates_2.c also takes 4
 * of these exact byte offsets - +0x44/+0x50/+0x5c/+0x94 - as a reusable
 * function-pointer table elsewhere, already landed). Reproduced here
 * as a `switch` with `goto`s into the corresponding basic blocks rather
 * than guessed structured control flow, since the retail binary's own
 * shape (a real self-jump table into mid-function labels) all but
 * requires the source to have used `goto` here too. An unconfirmed
 * `treeState > 0xD` node skips the jump table and enters directly at
 * the "check unk17" block.
 *
 * The switch has to be a plain `switch` with `default: goto
 * dispatchCallback;` inside a `do {} while` loop, with `type` an `s32`
 * (the `treeState == 2` re-checks are signed compares).
 *
 * Flag 0x200 has no name yet: a node with it skips its update callback.
 */
void TickCollisionTreeSiblings(Scene *scene, Actor *node) {
    do {
        s32 type = node->treeState;

        switch (type) {
        case 0:
        case 1:
        case 7:
            goto afterCallback;
        case 2:
        case 4:
            goto checkHitMark;
        case 3:
        case 9:
        case 12:
            goto dispatchCallback;
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 13:
            goto checkDisabled;
        default:
            goto dispatchCallback;
        }

    checkHitMark:
        if (node->flags & 0x200) {
            goto afterMerge;
        }

    dispatchCallback:
        if (node->subtype == 0xff) {
            goto afterCallback;
        }

    checkDisabled:
        if (!(node->flags & ACTOR_FLAG_DISABLED)) {
            ActorTypeCallback callback = g_actorTypeCallbacks[type - 1];

            if (callback != NULL) {
                callback(scene, node);
            }
        }

    afterCallback:
        if (type == 2) {
            if (node->flags & ACTOR_FLAG_DISABLED) {
                goto afterMerge;
            }
        }
        if (node->child != NULL) {
            TickCollisionTreeSiblings(scene, node->child);
        }

    afterMerge:
        if (type == 2 && (node->flags & ACTOR_FLAG_BOUNDS_DIRTY)) {
            node->extentMin.x = FLT_MAX;
            node->extentMin.y = FLT_MAX;
            node->extentMin.z = FLT_MAX;
            node->extentMax.x = -FLT_MAX;
            node->extentMax.y = -FLT_MAX;
            node->extentMax.z = -FLT_MAX;
            MergeAabbTreeRecursive(node, node->child);
            node->flags &= ~ACTOR_FLAG_BOUNDS_DIRTY;
        }

        node = node->next;
    } while (node != NULL);
}

/**
 * Slots 2 and 1 of the treeState callback table above (note the
 * reversed order versus the functions' own address order): those two
 * tree states have nothing to do, so both callbacks just return 0.
 *
 * @note Address: 0x80022848
 * @note Size: 0x8
 */
s32 TreeStateCallbackNoop2(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * @note Address: 0x80022850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
s32 TreeStateCallbackNoop1(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * @note Address: 0x80022858
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Checks whether `trigger` (arg1, a s16 id field at +0x18 must be >= 0 to
 * even run) overlaps a target object - the current level's boss/actor at
 * g_levelData+0x294, or a special one from GetGlobalStateField when
 * g_gameStateIndex is GAME_STATE_WORLD_HUB (3) - via
 * TestPointInsideConvexFaceRegion(trigger, target). If it overlaps, and
 * either flag bit 0x2000 (of trigger+0x10) is clear or the target's own
 * nested state (target+0x74, byte +0x7A) equals 6, dispatches via
 * StartActorEvent(owner+0x44, trigger's id, trigger, 0) once (guarded by flag bit
 * 0x4000, set right after dispatching so it only fires once per trigger) -
 * otherwise clears flag bit 0x4000 so it can fire again once the object stops
 * overlapping and re-enters.
 */
s32 CheckObjectTrigger(Scene *scene, Actor *trigger) {
    void *target;
    s32 flags;

    if (trigger->eventIndex >= 0) {
        if (g_gameStateIndex == GAME_STATE_WORLD_HUB) {
            target = GetGlobalStateField();
        } else {
            target = g_levelData->player;
        }
        if (target != NULL) {
            if ((TestPointInsideConvexFaceRegion(trigger, target) != 0) &&
                ((((flags = trigger->flags) & 0x2000) == 0) ||
                 (((RenderSlotExtraData *) ((Actor *) target)->extraData)->pose == 6))) {
                if (!(flags & 0x4000)) {
                    StartActorEvent(scene->eventRecords, trigger->eventIndex, trigger, 0);
                    trigger->flags |= 0x4000;
                }
            } else {
                trigger->flags &= ~0x4000;
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x80022934
 * @note Size: 0x68
 *
 * Advances each of `b`'s four tasks (the words at +0x68) by the scene's
 * dt (`a` + 4). A g_actorTypeCallbacks table entry, so the signature is fixed by
 * that table.
 */
s32 StepActorTrailTasks(Scene *scene, Actor *actor) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (actor->particleTasks[i] != NULL) {
            UpdateParticleEmitter(actor->particleTasks[i], scene->frameDt);
        }
    }
    return 0;
}

/**
 * @note Address: 0x8002299C
 * @note Size: 0x1F0
 * @note Match: 100% (fuzzy)
 *
 * Steps the four trail pools an actor keeps (the table at actor+0x68, see
 * StepTrailPool) by the scene's frame time. The actor's extents (vecA/vecB)
 * start out empty; a pool that has flag 0x20 in its +0x18 is stepped with the
 * extents emptied again, so it can grow them from its particles, and its result
 * is moved by the actor's position and merged with what was there before.
 * Then flags the first type 2 actor in the actor's sibling list, unless it is
 * the scene's own root, with 0x01000000. Returns 0.
 */
s32 TickActorTrailPools(Scene *scene, Actor *actor) {
    s32 i;
    Actor *sibling;
    Vec oldMin;
    Vec oldMax;

    actor->vecA.x = FLT_MAX;
    actor->vecA.y = FLT_MAX;
    actor->vecA.z = FLT_MAX;
    actor->vecB.x = -FLT_MAX;
    actor->vecB.y = -FLT_MAX;
    actor->vecB.z = -FLT_MAX;
    for (i = 0; i < 4; i++) {
        ParticleTask *pool = actor->particleTasks[i];

        if (pool != NULL) {
            if (pool->flags & 0x20) {
                oldMin = actor->vecA;
                oldMax = actor->vecB;
                actor->vecA.x = FLT_MAX;
                actor->vecA.y = FLT_MAX;
                actor->vecA.z = FLT_MAX;
                actor->vecB.x = -FLT_MAX;
                actor->vecB.y = -FLT_MAX;
                actor->vecB.z = -FLT_MAX;
                UpdateParticleEmitter(pool, scene->frameDt);
                AddVecInPlace(&actor->vecA, &actor->pos);
                AddVecInPlace(&actor->vecB, &actor->pos);
                if (actor->vecA.x > oldMin.x) {
                    actor->vecA.x = oldMin.x;
                }
                if (actor->vecA.y > oldMin.y) {
                    actor->vecA.y = oldMin.y;
                }
                if (actor->vecA.z > oldMin.z) {
                    actor->vecA.z = oldMin.z;
                }
                if (actor->vecB.x < oldMax.x) {
                    actor->vecB.x = oldMax.x;
                }
                if (actor->vecB.y < oldMax.y) {
                    actor->vecB.y = oldMax.y;
                }
                if (actor->vecB.z < oldMax.z) {
                    actor->vecB.z = oldMax.z;
                }
            } else {
                UpdateParticleEmitter(pool, scene->frameDt);
            }
        }
    }
    for (sibling = actor->parent; sibling != NULL; sibling = sibling->parent) {
        if (sibling->type == 2) {
            if ((void *) sibling != scene->poolNodeListHead) {
                sibling->flags |= ACTOR_FLAG_BOUNDS_DIRTY;
            }
            break;
        }
    }
    return 0;
}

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

/* The word between UpdateModelActor's jump table and the next
 * object; split out so that jump table can own its .data range. */
__declspec(section ".data") u32 gap_05_80166654_data[1] = {
    0x00000000,
};
