#include "game/ActorTrails.h"
#include <dolphin/types.h>
#include <float.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/Actor.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/WorldHub.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/SweepCollision.h"
#include "game/KeroVM.h"


#include "game/Motion.h"
#include "game/DispatchActorHit.h"
#include "game/NumberPopup.h"
#include "game/SfxEmitters.h"
#include "game/ParticleTasks.h"
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ParticleTask.h"
#include "game/DispatchActorMovementState.h"
#include "game/ActorMovement.h"
#include "game/ShapeSkinning.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/ActorWalker.h"

typedef s32 (*ActorTypeCallback)(Scene *scene, Actor *node);

/* Indexed by Actor::type (0-12; retail's own table is
 * only sized for that range - type==13 falls into this same
 * dispatch path in TickCollisionTreeSiblings' switch but would read 1 past the
 * table's own end, an existing retail quirk transcribed as-is, not
 * fixed here). NULL slots mean "no callback for this type".
 * TickPositionedSoundEmitter is cast: retail compiled it as void (it
 * falls off the end without setting r3), while the others return 0 and the
 * dispatcher ignores the result. */

ActorTypeCallback g_actorTypeCallbacks[13] = {
    NULL,
    TreeStateCallbackNoop1,
    UpdateBranchActor,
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
 * @note Address: 0x80022B8C
 * @note Size: 0x130
 * @note Match: 100%
 *
 * The per-frame callback of render-slot nodes (type 4, entry 3 of the
 * table TickCollisionTreeSiblings dispatches through): the node's pose byte (subtype)
 * picks which updater steps it by the frame time. Poses 1/14 and 13/15
 * share updaters (UpdateActorWalker, UpdateFollowerActor), 2 is the movement state
 * machine, 3/5 switch to animation 0 if one is set, 6/7 only advance the
 * animation timer, and 8-12 are the posed slot's own steps. Poses 0 and 4
 * and any outside 0-15 do nothing. Returns 0 (retail's li r3, 0 before the
 * epilogue), like the other type callbacks.
 *
 * Its jump table is this unit's own .data.
 *
 * ===================== NOT GAME LOGIC: READ THIS =====================
 * Everything about `stateTime` below, and the two #pragma lines around
 * the function, is a fabricated fix for one compiler artefact. It does
 * nothing at runtime and must not be read as behaviour.
 *
 * The artefact: retail saves f31 in the prologue (stfd/psq_st at
 * 0x20/0x28) and restores it in the epilogue, but no instruction in the
 * body ever touches f31. Without that save the frame is 0x20 instead of
 * 0x30 and MWCC also orders the prologue differently (`li r31, 0` moves
 * ahead of the parameter copies), so the function cannot match without
 * reproducing it.
 *
 * How MWCC produces an unused save (read from the compiler's own source,
 * rayanht/mwcc): a float is defined before a call and its only use is a
 * dead assignment in a later block. The pcode dead-code pass deletes
 * that assignment, but it walks blocks in order with liveness computed
 * beforehand, so the earlier definition survives; the interference graph
 * is built from the same stale liveness, so the value "spans the call"
 * and claims callee-saved f31; the post-allocation peephole then deletes
 * the definition too. The saved-register span is never recomputed, so
 * the save stays. The same artefact exists in exactly one other retail
 * function (UpdateSceneViewProjection); a scan of every retail object
 * found no third.
 *
 * Why the pragma: the tree optimizer normally removes a dead assignment
 * long before any of that, which is why no plain-C spelling reproduces
 * the save (about 80 shapes tried). It only survives with dead-store
 * elimination off. `#pragma opt_dead_assignments off` is the in-source
 * form of `-opt nodeadstore`, scoped to this function and reset right
 * after it; every other function in this unit is byte-identical with and
 * without it. Building the whole game with that switch was tested and
 * is wrong (462 functions regress), so retail did NOT use it globally;
 * what retail actually had here is unknowable. Every dead float spelling
 * tried compiles to the same bytes, so `stateTime` is a placeholder
 * name, not a recovered variable.
 * =====================================================================
 */
#pragma opt_dead_assignments off /* FAKE FIX: keeps the dead `stateTime` below alive, see the comment above */
s32 UpdateModelActor(Scene *scene, Actor *actor) {
    RenderSlotExtraData *extra = (RenderSlotExtraData *) actor->extraData;
    BOOL advanceTimer = FALSE;
    f32 stateTime; /* FAKE FIX: never read by anything that survives; exists only to make MWCC save f31 */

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
        stateTime = extra->stateTime; /* FAKE FIX: the load MWCC deletes after assigning it f31 */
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
        stateTime = extra->stateTime - stateTime; /* FAKE FIX: dead on purpose; deleted by the compiler, emits nothing */
    }
    return 0;
}
#pragma opt_dead_assignments reset /* FAKE FIX ends: dead-store elimination back on for the rest of the unit */

/**
 * @note Address: 0x8002299C
 * @note Size: 0x1F0
 * @note Match: 100%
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

    actor->extentMin.x = FLT_MAX;
    actor->extentMin.y = FLT_MAX;
    actor->extentMin.z = FLT_MAX;
    actor->extentMax.x = -FLT_MAX;
    actor->extentMax.y = -FLT_MAX;
    actor->extentMax.z = -FLT_MAX;
    for (i = 0; i < 4; i++) {
        ParticleTask *pool = actor->particleTasks[i];

        if (pool != NULL) {
            if (pool->flags & 0x20) {
                oldMin = actor->extentMin;
                oldMax = actor->extentMax;
                actor->extentMin.x = FLT_MAX;
                actor->extentMin.y = FLT_MAX;
                actor->extentMin.z = FLT_MAX;
                actor->extentMax.x = -FLT_MAX;
                actor->extentMax.y = -FLT_MAX;
                actor->extentMax.z = -FLT_MAX;
                UpdateParticleEmitter(pool, scene->frameDt);
                AddVecInPlace(&actor->extentMin, &actor->pos);
                AddVecInPlace(&actor->extentMax, &actor->pos);
                if (actor->extentMin.x > oldMin.x) {
                    actor->extentMin.x = oldMin.x;
                }
                if (actor->extentMin.y > oldMin.y) {
                    actor->extentMin.y = oldMin.y;
                }
                if (actor->extentMin.z > oldMin.z) {
                    actor->extentMin.z = oldMin.z;
                }
                if (actor->extentMax.x < oldMax.x) {
                    actor->extentMax.x = oldMax.x;
                }
                if (actor->extentMax.y < oldMax.y) {
                    actor->extentMax.y = oldMax.y;
                }
                if (actor->extentMax.z < oldMax.z) {
                    actor->extentMax.z = oldMax.z;
                }
            } else {
                UpdateParticleEmitter(pool, scene->frameDt);
            }
        }
    }
    for (sibling = actor->parent; sibling != NULL; sibling = sibling->parent) {
        if (sibling->type == ACTOR_TYPE_BRANCH) {
            if ((void *) sibling != scene->poolNodeListHead) {
                sibling->flags |= ACTOR_FLAG_BOUNDS_DIRTY;
            }
            break;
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
 * @note Match: 100%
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
 * @note Address: 0x80022858
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Checks whether `trigger` (arg1, a s16 id field at +0x18 must be >= 0 to
 * even run) overlaps a target object - the current level's boss/actor at
 * g_levelData+0x294, or a special one from GetWorldHubPlayer when
 * g_gameStateIndex is GAME_STATE_WORLD_HUB (3) - via
 * TestPointInsideConvexFaceRegion(trigger, target). If it overlaps, and
 * the trigger isn't ACTOR_FLAG_TRIGGER_STANDING or the frog stands (pose 6),
 * starts the trigger's event once (ACTOR_FLAG_TRIGGER_FIRED); otherwise
 * clears ACTOR_FLAG_TRIGGER_FIRED so it fires again on the next entry.
 */
s32 CheckObjectTrigger(Scene *scene, Actor *trigger) {
    void *target;
    s32 flags;

    if (trigger->eventIndex >= 0) {
        if (g_gameStateIndex == GAME_STATE_WORLD_HUB) {
            target = GetWorldHubPlayer();
        } else {
            target = g_levelData->player;
        }
        if (target != NULL) {
            if ((TestPointInsideConvexFaceRegion(trigger, target) != 0) &&
                ((((flags = trigger->flags) & ACTOR_FLAG_TRIGGER_STANDING) == 0) ||
                 (((RenderSlotExtraData *) ((Actor *) target)->extraData)->pose == 6))) {
                if (!(flags & ACTOR_FLAG_TRIGGER_FIRED)) {
                    StartKeroEvent(scene->vm, trigger->eventIndex, trigger, 0);
                    trigger->flags |= ACTOR_FLAG_TRIGGER_FIRED;
                }
            } else {
                trigger->flags &= ~ACTOR_FLAG_TRIGGER_FIRED;
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x80022850
 * @note Size: 0x8
 * @note Match: 100%
 */
s32 TreeStateCallbackNoop1(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * Slots 2 and 1 of the type callback table above (note the
 * reversed order versus the functions' own address order): those two
 * types have nothing to do, so both callbacks just return 0.
 *
 * @note Address: 0x80022848
 * @note Size: 0x8
 * @note Match: 100%
 */
s32 UpdateBranchActor(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * @note Address: 0x80022718
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Walks a collision-tree sibling chain (`node`, then `node->next`),
 * dispatching each node's own callback (`g_actorTypeCallbacks[type - 1]`;
 * type 0 has no entry, gated on `unk17 != 0xff` and the
 * `ACTOR_FLAG_DISABLED` bit), then recurses into `node->child`
 * (skipped for a disabled `type == 2` node), then - for a
 * `type == 2` node with an unconfirmed flag bit 0x01000000 set -
 * resets the node's own AABB to empty (`+FLT_MAX`/`-FLT_MAX`,
 * FLT_MAX and -FLT_MAX) and re-derives it via
 * `MergeAabbTreeRecursive(node, node->child)`, clearing that bit
 * afterward.
 *
 * A `type <= 0xD` node's callback/AABB-reset path is chosen by a
 * SELF-REFERENTIAL jump table (.data at 0x801665DC): each entry is one of 4 addresses INSIDE this same
 * function's own body (the GameStates_2 also takes 4
 * of these exact byte offsets - +0x44/+0x50/+0x5c/+0x94 - as a reusable
 * function-pointer table elsewhere, already landed). Reproduced here
 * as a `switch` with `goto`s into the corresponding basic blocks rather
 * than guessed structured control flow, since the retail binary's own
 * shape (a real self-jump table into mid-function labels) all but
 * requires the source to have used `goto` here too. An unconfirmed
 * `type > 0xD` node skips the jump table and enters directly at
 * the "check unk17" block.
 *
 * The switch has to be a plain `switch` with `default: goto
 * dispatchCallback;` inside a `do {} while` loop, with `type` an `s32`
 * (the `type == 2` re-checks are signed compares).
 *
 * Flag 0x200 has no name yet: a node with it skips its update callback.
 */
void TickCollisionTreeSiblings(Scene *scene, Actor *node) {
    do {
        s32 type = node->type;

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
