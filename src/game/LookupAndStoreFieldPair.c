#include <dolphin/types.h>
#include "game/LookupAndStoreFieldPair.h"

extern u32 lbl_80263EC8[0x12]; /* real .bss object, size 0x48 - real per-element meaning unconfirmed, 1-indexed lookup (index b-1) confirmed via disasm */

/**
 * @note Address: 0x8007D334
 * @note Size: 0x24
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Looks up
 * the shared lbl_80263EC8 table at index `b-1` and stores it into
 * `a->0x74`'s own object's +0x24 field, then stores `b` (truncated to a
 * byte) into that same object's own +0x21 field. Real
 * table/field/object shapes otherwise unconfirmed - part of a large
 * batch-mined "forward 2 values to a 2-arg target" opcode cluster (see
 * this file's sole real caller, game/ActorEventHandlerCluster_8002D488.c)
 * whose targets are mostly not independently landed/verified.
 */
void LookupAndStoreFieldPair(s32 a, s32 b) {
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);

    *(s32 *) (obj + 0x24) = lbl_80263EC8[b - 1];
    *(u8 *) (obj + 0x21) = (u8) b;
}
