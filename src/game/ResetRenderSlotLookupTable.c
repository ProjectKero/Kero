#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ResetVariableArrayAndSecondaryBuffer.h"
#include "game/ResetRenderSlotLookupTable.h"

/**
 * @note Address: 0x8013BA7C
 * @note Size: 0xDC
 * @note Match: 98.36% (fuzzy) (NonMatching)
 *
 * Teardown/reset counterpart of game/AllocCounted48ByteArray.c's own
 * `MaybeAllocCounted48ByteArray(count)` - that allocator builds a single
 * `count*0x30+0x88`-byte buffer: an 0x88-byte header (`count` at +0,
 * one other field at +4, two 16-entry bucket-head arrays at +8..+0x47
 * and +0x48..+0x87) followed by `count` 0x30-byte records at +0x88.
 * Sole confirmed caller: game/MaybeResetActorManager.c, on
 * `g_actorManager->renderSlotLookupTable` (allocated via
 * `MaybeAllocCounted48ByteArray(0x80)` in game/InitActorManager.c) -
 * the same 16-bucket hash tables game/LookupRenderSlotKeyRecordFast.c/
 * game/LookupRenderSlotKeyRecordSlow.c/game/InsertRenderSlotKeyRecordFast.c/
 * game/InsertRenderSlotKeyRecordSlow.c walk (+8 array = the "fast" table,
 * +0x48 array = the "slow" table, matching those files' own documented
 * offsets).
 *
 * Clears `table`'s own +4 field, then for each of the 16 bucket indices:
 * walks the +8 (fast) bucket's singly-linked node chain (next pointer at
 * node+0), freeing each node's own +8 sub-object via GameHeapFree if
 * non-NULL, then nulls that bucket head; then walks the +0x48 (slow)
 * bucket's chain the same way, but ALSO calls
 * `ResetVariableArrayAndSecondaryBuffer(node + 0x10)` on every node
 * before freeing its own +8 sub-object, then nulls that bucket head too.
 * Note neither loop unlinks/frees the node structs themselves - only
 * their owned +8 sub-object and (slow-list only) the nested +0x10
 * variable-array/secondary-buffer header; the nodes are presumably part
 * of the fixed `records[count]` array reclaimed below, not individually
 * heap-allocated.
 *
 * After all 16 buckets are processed, memsets the whole `records[count]`
 * area (`table+0x88`, `count*0x30` bytes, `count` read fresh from
 * `table+0`) back to 0, then redundantly clears `table`'s own +4 field a
 * second time (same address as the very first store - literal retail
 * shape, not a copy/paste mistake on this side).
 *
 * Real struct/field names unconfirmed throughout (raw offset casts),
 * same convention as every other first-time decompile in this cluster.
 *
 * NonMatching, 98.36% fuzzy: raw_bytes_match reports 13/55 real
 * instruction diffs, every one a straight r30/r31 register swap between
 * the outer bucket-cursor pointer (retail: r31) and the inner node-walk
 * pointer (retail: r30) - identical opcodes/operands/branch targets on
 * both sides, only the saved-register NUMBER differs. Tried and did not
 * change the result: swapping declaration order, block-scoping `node`
 * inside the outer loop (its true live range), and factoring the
 * repeated "free node's own +8 value" logic into a `static inline`
 * helper (fully inlined, zero byte-size change, same swap). A
 * genetic-mode decomp-permuter run (13,510 iterations, `-j 18`,
 * `--stop-on-zero`, stalled after 480s with no improving candidate)
 * never beat the base score - not chased further, treated as a real
 * -O4 register-coloring tie for this compiler/flag combination.
 */
void ResetRenderSlotLookupTable(void *table) {
    u8 *bucket = (u8 *) table;
    s32 i;
    s32 count;

    *(s32 *) ((u8 *) table + 4) = 0;

    for (i = 0; i < 16; i++, bucket += 4) {
        u8 *node;

        for (node = *(u8 **) (bucket + 8); node != NULL; node = *(u8 **) node) {
            if (*(void **) (node + 8) != NULL) {
                GameHeapFree(*(void **) (node + 8));
            }
        }
        *(s32 *) (bucket + 8) = 0;

        for (node = *(u8 **) (bucket + 0x48); node != NULL; node = *(u8 **) node) {
            ResetVariableArrayAndSecondaryBuffer(node + 0x10);
            if (*(void **) (node + 8) != NULL) {
                GameHeapFree(*(void **) (node + 8));
            }
        }
        *(s32 *) (bucket + 0x48) = 0;
    }

    count = *(s32 *) table;
    memset((u8 *) table + 0x88, 0, count * 0x30);
    *(s32 *) ((u8 *) table + 4) = 0;
}
