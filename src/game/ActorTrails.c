#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/Actor.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/GetGlobalStateField.h"
#include <game/GameState.h>
#include "game/TestPointInsideConvexFaceRegion.h"
#include "game/StartActorEvent.h"


#include "game/sweep_data/StepActorTrailTasks.h"
#include "game/UpdateParticleEmitter.h"
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/TrailPool.h"
#include "game/TickActorTrailPools.h"

typedef void (*ActorTypeCallback)(void *scene, void *node);

/* Indexed by Actor::treeState (0-12; retail's own table is
 * only sized for that range - treeState==13 falls into this same
 * dispatch path per jumptable_801665DC but would read 1 past the
 * table's own end, an existing retail quirk transcribed as-is, not
 * fixed here). NULL slots mean "no callback for this treeState".
 * Several of these (UpdateRenderSlotNode/UpdateMotionNode/DispatchActorTick/TickPositionedSoundEmitter)
 * have their own independently-verified 0-arg real signatures - cast
 * through this table's generic 2-arg type the same way this project's
 * other dispatch tables (e.g. game/GameStates.c's own) call through a
 * wider pointer type than some slots' own real bodies read. */
extern const ActorTypeCallback lbl_801665A8[13]; /* owned by this TU's real neighbor
                                                        * game/GameStates_3.c, whose own
                                                        * huge existing .data claim already
                                                        * covers this address range - see
                                                        * that file for the actual bytes.
                                                        * Confirmed contents (tools/elfutil.py
                                                        * dolval) in address order: NULL,
                                                        * fn_80022850, fn_80022848,
                                                        * UpdateRenderSlotNode, TickActorTrailPools,
                                                        * StepActorTrailTasks, NULL, UpdateMotionNode,
                                                        * NULL, fn_80052798,
                                                        * CheckObjectTrigger,
                                                        * DispatchActorTick, TickPositionedSoundEmitter. */

/**
 * @note Address: 0x80022718
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * Walks a collision-tree sibling chain (`node`, then `node->next`),
 * dispatching each node's own callback (`lbl_801665A8[treeState - 1]`;
 * type 0 has no entry, gated on `unk17 != 0xff` and the
 * `ACTOR_FLAG_DISABLED` bit), then recurses into `node->child`
 * (skipped for a disabled `treeState == 2` node), then - for a
 * `treeState == 2` node with an unconfirmed flag bit 0x01000000 set -
 * resets the node's own AABB to empty (`+FLT_MAX`/`-FLT_MAX`,
 * `lbl_8029CBC0`/`lbl_8029CBC4`) and re-derives it via
 * `MergeAabbTreeRecursive(node, node->child)`, clearing that bit
 * afterward.
 *
 * A `treeState <= 0xD` node's callback/AABB-reset path is chosen by a
 * SELF-REFERENTIAL jump table (`jumptable_801665DC`, .data at
 * 0x801665DC): each entry is one of 4 addresses INSIDE this same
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
 * Bit flags 0x200 and 0x01000000 are not yet in game/Actor.h's
 * own confirmed-flags list - kept as raw hex pending a confirming
 * caller elsewhere.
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
            ActorTypeCallback callback = lbl_801665A8[type - 1];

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
        if (type == 2 && (node->flags & 0x01000000)) {
            node->extentMin.x = lbl_8029CBC0;
            node->extentMin.y = lbl_8029CBC0;
            node->extentMin.z = lbl_8029CBC0;
            node->extentMax.x = lbl_8029CBC4;
            node->extentMax.y = lbl_8029CBC4;
            node->extentMax.z = lbl_8029CBC4;
            MergeAabbTreeRecursive(node, node->child);
            node->flags &= ~0x01000000;
        }

        node = node->next;
    } while (node != NULL);
}

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): both trivial
 * `return 0` stubs with zero real bl callers. Located (via a raw .data
 * word scan) at .data:0x801665AC (fn_80022850) and 0x801665B0
 * (fn_80022848, note the reversed order vs. the functions' own address
 * order) - part of a run of small NULL-separated function-pointer
 * groups in 0x80166590-0x801665F0, all targeting addresses in the
 * 0x80022xxx region this project's g_frontEndPhaseHandlers/g_gameStates/
 * LogoState/FrontEnd machinery already occupies (see
 * game/FrontEndPhases.c's own top comment), but NOT the same table as
 * g_frontEndPhaseHandlers itself (that one starts later, at
 * .data:0x80166658) - a separate, smaller, not-yet-identified table in
 * the same neighborhood. Not graduated since neither the table's real
 * purpose nor these entries' sibling functions (0x80022630/0x8002258C/
 * 0x80022554/0x8002254C/0x800226C4/0x80022B8C/0x8002299C/0x80022934,
 * all still undecompiled) give an independently-confirmed name.
 *
 * @note Address: 0x80022848
 * @note Size: 0x8
 */
s32 fn_80022848(void) {
    return 0;
}

/**
 * @note Address: 0x80022850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
s32 fn_80022850(void) {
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
s32 CheckObjectTrigger(void *owner, void *trigger) {
    void *target;
    s32 flags;

    if (*(s16 *) ((u8 *) trigger + 0x18) >= 0) {
        if (g_gameStateIndex == GAME_STATE_WORLD_HUB) {
            target = GetGlobalStateField();
        } else {
            target = g_levelData->player;
        }
        if (target != NULL) {
            if ((TestPointInsideConvexFaceRegion(trigger, target) != 0) &&
                ((((flags = *(s32 *) ((u8 *) trigger + 0x10)) & 0x2000) == 0) ||
                 (*(u8 *) (*(u8 **) ((u8 *) target + 0x74) + 0x7A) == 6))) {
                if (!(flags & 0x4000)) {
                    StartActorEvent(*(s32 *) ((u8 *) owner + 0x44), *(s16 *) ((u8 *) trigger + 0x18), trigger, 0);
                    *(s32 *) ((u8 *) trigger + 0x10) |= 0x4000;
                }
            } else {
                *(s32 *) ((u8 *) trigger + 0x10) &= ~0x4000;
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
 * dt (`a` + 4). A lbl_801665A8 table entry, so the signature is fixed by
 * that table.
 */
s32 StepActorTrailTasks(void *a, void *b) {
    u8 *elem = (u8 *) b;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (*(void **) (elem + 0x68) != NULL) {
            UpdateParticleEmitter(*(void **) (elem + 0x68), *(f32 *) ((u8 *) a + 4));
        }

        elem += 4;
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

    actor->vecA.x = lbl_8029CBC0;
    actor->vecA.y = lbl_8029CBC0;
    actor->vecA.z = lbl_8029CBC0;
    actor->vecB.x = lbl_8029CBC4;
    actor->vecB.y = lbl_8029CBC4;
    actor->vecB.z = lbl_8029CBC4;
    for (i = 0; i < 4; i++) {
        TrailPool *pool = *(TrailPool **) ((u8 *) actor + i * 4 + 0x68);

        if (pool != NULL) {
            if (pool->unk18 & 0x20) {
                oldMin = actor->vecA;
                oldMax = actor->vecB;
                actor->vecA.x = lbl_8029CBC0;
                actor->vecA.y = lbl_8029CBC0;
                actor->vecA.z = lbl_8029CBC0;
                actor->vecB.x = lbl_8029CBC4;
                actor->vecB.y = lbl_8029CBC4;
                actor->vecB.z = lbl_8029CBC4;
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
                sibling->flags |= 0x01000000;
            }
            break;
        }
    }
    return 0;
}
