#include <dolphin/types.h>
#include "game/PoolNodeReleaseHook.h"
#include "game/GameHeap.h"
#include "game/FreeRenderSlotWeightBlendData.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/fn_8012C3E0.h"
#include "game/ResetVariableArrayAndSecondaryBuffer.h"
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x800B1C58
 * @note Size: 0x130
 * @note Match: 96.05% (fuzzy)
 *
 * The shared pool-node release hook: registered via
 * game/InitActorManager.c's `SetPoolNodeReleaseHook((s32) PoolNodeReleaseHook)`,
 * and invoked as `g_poolNodeReleaseHook(n)` from
 * game/ReleasePoolNode.c's own `MaybeReleasePoolNode` right before it
 * frees `n`'s own generic +0x74 extra-data buffer - confirming the real
 * signature takes the released node itself (NOT `void(void)`, the stale
 * placeholder this file's header previously declared). Switches on the
 * node's own +0x16 "actor type" byte (the SAME byte
 * game/ReleaseActorPoolNode.c and game/ReleasePoolNode.c's own
 * MaybeReleasePoolNode already inspect) via a real
 * jumptable_8024FD6C-dispatching `switch` (same proven pattern as
 * game/AllocActor.c's own jumptable_8024FD40 switch - MWCC's own
 * compiler-synthesized table, not a hand-claimed one; sweep_data's
 * already-landed `jumptable_8024FD6C` array, expressed as
 * `PoolNodeReleaseHook + offset` entries, is independent confirmation of every
 * case target address used here) to run per-actor-kind teardown of
 * whatever sub-resources that kind owns, before the generic +0x74 free:
 *  - type 3 or 0xC: if flag bit 0x04000000 of +0x10 is set, frees (and
 *    clears) +0x74's own +0xC sub-buffer.
 *  - type 4: frees +0x74's own +0xD0's own +0x54 sub-buffer (and runs
 *    ResetVariableArrayAndSecondaryBuffer on +0xD0+0x30, its own
 *    variable-length-array-plus-secondary-buffer reset helper), then always
 *    calls fn_8012C3E0(node) (already-landed: clears +0x74's own +0xD0
 *    and frees its +0xDC if set).
 *  - type 5 or 6: 4 consecutive Task* slots at +0x68/+0x6C/+0x70/+0x74
 *    are each freed via FreeTaskFromPool and cleared if non-NULL (the
 *    SAME task-pool release FreeTaskFromPool's own comment already
 *    names this exact call site as its "sole bl caller").
 *  - type 7: frees +0x74 via FreeRenderSlotWeightBlendData (the render-
 *    slot weight-blend struct's own real teardown helper) and clears
 *    +0x74.
 *  - type 8: if +0x74's own +4 byte is 0x12 or 0x13, frees (but does
 *    NOT clear) +0x74's own +0x1C sub-buffer.
 *  - type 9/10/11: no-op (a real jump-table entry pointing at the plain
 *    epilogue, not merged into the out-of-range default path).
 *  - type 0xD: forwards to ForwardOffsetToThunk800CD5B4(node) (already-landed;
 *    forwards again to the still-undecompiled ForwardToUnlinkDebugMarkerEventNode).
 *  - anything else (a bounds check on `(type - 3) > 10` unsigned, before
 *    the jump table is even indexed): no-op.
 * `node` is a real `Actor*` (game/Actor.h); type-4's own +0xD0 sub-buffer
 * is the confirmed `RenderSlotExtraData.link` field (game/
 * RenderSlotExtraData.h). Other real struct/field names largely
 * unconfirmed past what's documented above and in the sibling
 * pool-node-release files.
 *
 * NonMatching (21 real diffs, raw_bytes_match): every case body's own
 * instructions, operand order, and call sequence already match
 * byte-for-byte - the residual is 2 separate, already-understood gaps:
 * 1. The switch's own compiler-synthesized jump table lands as an
 *    anonymous local symbol (`@41`) in this object instead of retail's
 *    real named `jumptable_8024FD6C` (2 words) - the exact same
 *    structural pattern already present and un-chased in
 *    game/AllocActor.c's own `jumptable_8024FD40` switch (both tables
 *    are compiler output, not something a plain C switch can reference
 *    by name).
 * 2. A genuine r29/r30 register tie-break: retail keeps `node` itself in
 *    r30 and the type-5/6 loop counter in r29; this compile picks the
 *    opposite assignment, which by itself accounts for every other
 *    diffed instruction (identical bytes, only the register field
 *    differs). Tried: hoisting the loop counter to function scope,
 *    `int` vs `s32`, reordering the `for` update clause, a separate
 *    pointer local vs. mutating `node` in place, and an array-indexed
 *    rewrite of the type-5/6 loop - none changed the allocation.
 *    decomp-permuter (single-function base.c, ~18,000 iterations,
 *    20 threads, genetic mode): no byte-exact candidate found; the one
 *    "better-scoring" candidate it produced used `p` before assigning
 *    it (real UB, not a legitimate fix) - rejected.
 */
void PoolNodeReleaseHook(u8 *node) {
    Actor *actor = (Actor *) node;

    switch (actor->type) {
    case 3:
    case 0xC:
        if (actor->flags & 0x04000000) {
            if (*(void **) ((u8 *) actor->extraData + 0xC) != NULL) {
                GameHeapFree(*(void **) ((u8 *) actor->extraData + 0xC));
                *(void **) ((u8 *) actor->extraData + 0xC) = NULL;
            }
        }
        break;
    case 4: {
        RenderSlotExtraData *extraData = (RenderSlotExtraData *) actor->extraData;
        u8 *sub = (u8 *) extraData->link;

        if (*(void **) (sub + 0x54) != NULL) {
            GameHeapFree(*(void **) (sub + 0x54));
            ResetVariableArrayAndSecondaryBuffer(sub + 0x30);
        }
        fn_8012C3E0(node);
        break;
    }
    case 7:
        FreeRenderSlotWeightBlendData(actor->extraData);
        actor->extraData = NULL;
        break;
    case 0xD:
        ForwardOffsetToThunk800CD5B4((s32 *) node);
        break;
    case 5:
    case 6: {
        s32 i;

        for (i = 0; i < 4; i++, node += 4) {
            if (*(void **) (node + 0x68) != NULL) {
                FreeTaskFromPool(*(void **) (node + 0x68));
                *(void **) (node + 0x68) = NULL;
            }
        }
        break;
    }
    case 8: {
        ActorType8ExtraData *sub = (ActorType8ExtraData *) actor->extraData;
        u32 kind = sub->kind;

        if (kind == 0x12 || kind == 0x13) {
            if (sub->subBuffer != NULL) {
                GameHeapFree(sub->subBuffer);
            }
        }
        break;
    }
    }
}
