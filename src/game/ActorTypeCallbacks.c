#include "game/ActorTypeCallbacks.h"
#include "game/fabsf.h"
#include "game/KeroAssert.h"
#include "game/ModelActorMode.h"
#include "game/ActorCode.h"

#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/ActorTreeOps.h"
#include "game/WorldHub.h"
#include "game/GameState.h"
#include "game/SweepCollision.h"
#include "game/KeroVM.h"
#include "game/Animation.h"
#include "game/DispatchActorHit.h"
#include "game/NumberPopup.h"
#include "game/SoundPlayback.h"
#include "game/ParticleTasks.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ParticleEmitter.h"
#include "game/FrogMovement.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/ModelPose.h"
#include "game/ActorWalker.h"

typedef s32 (*ActorTypeCallback)(Scene *scene, Actor *node);

/* A call through a function pointer must match the callee's type, so the port calls
 * TickPositionedSoundEmitter through a callback that returns a value. */
#ifdef KERO_PORT
static s32 TickPositionedSoundEmitterCallback(Scene *scene, Actor *node) {
    TickPositionedSoundEmitter(scene, node);
    return 0;
}
#define POSITIONED_SOUND_EMITTER_CALLBACK TickPositionedSoundEmitterCallback
#else
#define POSITIONED_SOUND_EMITTER_CALLBACK (ActorTypeCallback) TickPositionedSoundEmitter
#endif

/* Indexed by Actor::type - 1, so it covers types 1 to 13 (ACTOR_TYPE_NONE
 * never dispatches). TickCollisionTreeSiblings' switch sends any type above
 * ACTOR_TYPE_SOUND_EMITTER to the dispatch too, which would read past the
 * table, but no actor has such a type. NULL slots mean "no callback for this
 * type". TickPositionedSoundEmitter returns nothing, hence its cast; the
 * others return 0 and the dispatcher ignores the result. */
ActorTypeCallback g_actorTypeCallbacks[13] = {
    NULL,
    TickBranchActor,
    TickShapeActor,
    UpdateModelActor,
    TickActorTrailPools,
    StepActorTrailTasks,
    NULL,
    UpdateAnimationNode,
    NULL,
    TickNumberPopup,
    CheckObjectTrigger,
    DispatchActorTick,
    POSITIONED_SOUND_EMITTER_CALLBACK,
};

/**
 * @note Address: 0x80022B8C
 * @note Size: 0x130
 *
 * The per-frame callback of render-slot nodes (ACTOR_TYPE_MODEL, entry 3 of the
 * table TickCollisionTreeSiblings dispatches through): the node's pose byte (subtype)
 * picks which updater steps it by the frame time. Poses 1/14 and 13/15
 * share updaters (UpdateActorWalker, UpdateFollowerActor), 2 is the movement state
 * machine, 3/5 switch to animation 0 if one is set, 6/7 only advance the
 * animation timer, and 8-12 are the posed slot's own steps. Poses 0 and 4
 * and any outside 0-15 do nothing. Returns 0, like the other type
 * callbacks.
 */
s32 UpdateModelActor(Scene *scene, Actor *actor) {
    ModelExtraData *extra = actor->extraData;
    BOOL advanceTimer = FALSE;

    switch (actor->subtype) {
    case MODEL_MODE_WALKER:
    case MODEL_MODE_WALKER_PART:
        UpdateActorWalker(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_FOLLOWER_13:
    case MODEL_MODE_FOLLOWER_15:
        UpdateFollowerActor(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_MOVER:
        DispatchFrogMovementState(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_SNAP_ANIM_3:
    case MODEL_MODE_SNAP_ANIM_5:
        if (extra->animIndex != 0) {
            SwitchAnimChannel(actor, 0);
        }
        break;
    case MODEL_MODE_PROP:
    case MODEL_MODE_HELD:
        advanceTimer = TRUE;
        break;
    case MODEL_MODE_HUB_POSED_CHARACTER:
        UpdateHubPosedCharacter(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_HUB_FOLLOWER:
        UpdateHubFollower(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_POSED:
        UpdatePosedActor(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_IDLE:
        UpdateIdleModelActor(actor, extra, scene->frameDt);
        break;
    case MODEL_MODE_WALKER_POSE:
        UpdateWalkerPose(actor, extra, scene->frameDt);
        break;
    }
    if (advanceTimer) {
        AdvanceAnimTimerAndEvaluate(actor, scene->frameDt);
        KERO_ASSERT(fabsf(extra->stateTime) < FLT_MAX);
    }
    return 0;
}

/**
 * @note Address: 0x8002299C
 * @note Size: 0x1F0
 *
 * Steps the four trail pools an actor keeps (the table at actor+0x68, see
 * StepTrailPool) by the scene's frame time. The actor's extents (vecA/vecB)
 * start out empty; a pool that has flag 0x20 in its +0x18 is stepped with the
 * extents emptied again, so it can grow them from its particles, and its result
 * is moved by the actor's position and merged with what was there before.
 * Then flags the first ACTOR_TYPE_BRANCH actor in the actor's sibling list, unless it is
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
        ParticleEmitter *pool = actor->particleTasks[i];

        if (pool != NULL) {
            if (pool->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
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
            if (sibling != scene->poolNodeListHead) {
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
 * Advances each of `actor`'s four tasks (the words at +0x68) by the scene's
 * dt (`scene` + 4). A g_actorTypeCallbacks table entry, so the signature is fixed by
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
 * @note Address: 0x80022858
 * @note Size: 0xDC
 *
 * The per-frame tick of a trigger volume (ACTOR_TYPE_TRIGGER), such as the
 * hole's cup. When it has an event (eventIndex >= 0) and the player's frog
 * (the world hub's player character in the hub) is inside it
 * (TestPointInsideConvexFaceRegion), and
 * the trigger isn't ACTOR_FLAG_TRIGGER_STANDING or the frog stands (MOVEMENT_POSE_RESTING),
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
                 (((ModelExtraData *) ((Actor *) target)->extraData)->pose == MOVEMENT_POSE_RESTING))) {
                if (!(flags & ACTOR_FLAG_TRIGGER_FIRED)) {
                    StartKeroEvent(scene->vm, trigger->eventIndex, KERO_VALUE_FROM_PTR(trigger), 0);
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
 */
s32 TickBranchActor(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * The tick callbacks of shape nodes (ACTOR_TYPE_SHAPE, table slot 2) and of branch
 * nodes (ACTOR_TYPE_BRANCH, slot 1, TickBranchActor), in reverse address order: those
 * two types have nothing to do, so both callbacks just return 0.
 *
 * @note Address: 0x80022848
 * @note Size: 0x8
 */
s32 TickShapeActor(Scene *scene, Actor *actor) {
    return 0;
}

/**
 * @note Address: 0x80022718
 * @note Size: 0x130
 *
 * Walks a collision-tree sibling chain (`node`, then `node->next`),
 * dispatching each node's own callback (`g_actorTypeCallbacks[type - 1]`;
 * ACTOR_TYPE_NONE has no entry, gated on `subtype != 0xff` and the
 * `ACTOR_FLAG_DISABLED` bit), then recurses into `node->child`
 * (skipped for a disabled ACTOR_TYPE_BRANCH node), then - for a
 * ACTOR_TYPE_BRANCH node with ACTOR_FLAG_BOUNDS_DIRTY set -
 * resets the node's own AABB to empty (`+FLT_MAX`/`-FLT_MAX`) and
 * re-derives it via `MergeAabbTreeRecursive(node, node->child)`, clearing
 * that bit afterward.
 *
 * The switch on `type` picks where each node enters that sequence; a
 * `type > 0xD` node enters at the subtype check and would index past the
 * table, but no actor type goes above ACTOR_TYPE_SOUND_EMITTER.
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
        if (node->flags & ACTOR_FLAG_NO_CALLBACK) {
            goto afterMerge;
        }

    dispatchCallback:
        if (node->subtype == ACTOR_CODE_NONE) {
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
        if (type == ACTOR_TYPE_BRANCH) {
            if (node->flags & ACTOR_FLAG_DISABLED) {
                goto afterMerge;
            }
        }
        if (node->child != NULL) {
            TickCollisionTreeSiblings(scene, node->child);
        }

    afterMerge:
        if (type == ACTOR_TYPE_BRANCH && (node->flags & ACTOR_FLAG_BOUNDS_DIRTY)) {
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
