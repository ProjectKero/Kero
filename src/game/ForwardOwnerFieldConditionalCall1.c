#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeAdvanceHistoryRing(void *ctx);

/**
 * @note Address: 0x80029FA4
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Uses `dest` directly
 * (not `list`): if dest->ownerPtr's own +0x4D8 field is non-NULL,
 * calls the already-named MaybeAdvanceHistoryRing (game/HistoryRingBuffer.c)
 * with it. Same owner struct as ActorEventRecord.h's documented
 * +0x4D4 field, a different offset on it.
 */
void MaybeForwardOwnerFieldConditionalCall1(ActorEventRecord *dest, s32 *list) {
    void *field = *(void **) ((u8 *) dest->ownerPtr + 0x4D8);
    if (field != NULL) {
        MaybeAdvanceHistoryRing(field);
    }
}
