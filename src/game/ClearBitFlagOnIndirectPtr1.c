#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029A68
 * @note Size: 0x20
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read. `list[-2]` is a pointer (NULL-checked, no-op if
 * NULL); clears the bits set in `list[-1]` from that pointer's own +0x10
 * field. Sibling to MaybeSetBitFlagOnIndirectPtr1.c (same shape, `or`
 * instead of `andc`), immediately after this one in the table.
 * Batch-mined from g_actorInitValueHandlers.
 */
void MaybeClearBitFlagOnIndirectPtr1(ActorEventRecord *dest, s32 *list) {
    s32 raw = list[-2];

    if (raw != 0) {
        *(u32 *) ((u8 *) raw + 0x10) &= ~list[-1];
    }
}
