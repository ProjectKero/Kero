#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/Actor.h"
#include "game/MergeAabbTreeRecursive.h"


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
                                                        * fn_80022934, NULL, UpdateMotionNode,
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
