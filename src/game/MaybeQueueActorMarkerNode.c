#include <dolphin/types.h>
#include "game/MaybeQueueActorMarkerNode.h"

/**
 * @note Address: 0x800AE184
 * @note Size: 0x28
 *
 * First-time decompile (hand-disasm, trivial). Address-contiguous gap
 * right after game/fn_800ADFC4.c, previously wrongly swept into
 * game/InitActorManager.c's own claimed range at 0% match.
 *
 * Bounded array-append: pushes `node` onto `queue`'s own +0x58 pointer
 * array at index +0x50 (current count) if it's still below the fixed
 * capacity at +0x54, then increments +0x50. A no-op once the queue is
 * full. `queue` is g_actorManager->0x64 (the fn_800AE208-allocated
 * descriptor block) at all 4 confirmed call sites - see
 * game/fn_800ADFC4.c's own top comment for the full field-by-field
 * cross-reference establishing that object's identity (this function's
 * own +0x50/+0x54/+0x58 fields are the exact ones
 * MaybeFlushActorMarkerQueue drains and MaybeResetIndexedArraySlot
 * resets). 4 direct `bl` callers found (elfutil.py find_bl_callers):
 * both of game/DispatchNodeListByKind.c's own `fn_800AE184(a->0x64,
 * node)` call sites, run after a dispatched node's handler returns a
 * positive result AND the node's own +0x10 flag bit 0x20000 is set -
 * i.e. "this dispatched node wants a marker drawn on top of it", the
 * actual queuing step MaybeFlushActorMarkerQueue/
 * MaybeDrawActorMarkerGeometry later drain and render.
 *
 * Kept this function's own already-landed, DispatchNodeListByKind.c-
 * facing header signature (`s32 a, void *b`) unchanged rather than
 * "fixing" it to `void *` now that the real object identity is known -
 * same "kept the existing raw-cast signature to avoid regressing an
 * already-matching caller" policy as MaybeResolveRelOffsetEntry.
 *
 * Real struct/field names for `queue` are otherwise unconfirmed - kept
 * as raw offsets, same convention as every other first-time decompile
 * in this project.
 *
 * TRUE 100% (raw_bytes_match, 0 diffs). The append store itself hit
 * the project's known kero_indexed_load_store_plateau class (MWCC
 * folds `base + index*4 + 0x58` into indexed `stwx` no matter how the
 * arithmetic is split into locals) - fixed with that memory's own
 * documented "OFFSET >= STRIDE, remainder == 0" recipe: index the
 * ORIGINAL `void **` view of `queue` at `count + 0x16` (0x16*4 ==
 * 0x58) instead of pointer-arithmetic-and-cast, which flips MWCC back
 * to plain immediate-offset `stw`.
 */
void MaybeQueueActorMarkerNode(s32 a, void *b) {
    u8 *queue = (u8 *) a;
    s32 count = *(s32 *) (queue + 0x50);

    if (count < *(s32 *) (queue + 0x54)) {
        void **elems = (void **) queue;
        elems[count + 0x16] = b; /* 0x16*4 == 0x58 */
        *(s32 *) (queue + 0x50) = count + 1;
    }
}
