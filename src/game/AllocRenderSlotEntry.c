#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/AllocActor.h"

/**
 * @note Address: 0x80029550
 * @note Size: 0x68
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800291D0_text.s).
 * Allocates via AllocActor(8, source's field -0xC, -1); on success, writes
 * 2 bytes from the source's own fields -8/-4 into the new object's ctx+0x74
 * sub-struct (same nested pattern as MaybeConfigureRenderSlot) at offsets
 * 4/5, then always stores the (possibly NULL) result into ctx+0x10. True
 * 100% - the ctx+0x74 sub-struct pointer must be re-read fresh before each
 * of the 2 byte stores (retail does), not cached in a local (same "always
 * re-fetch" tell as game/RenderSlotLink.c).
 */
void MaybeAllocRenderSlotEntry(ActorEventRecord *ctx, void *src) {
    void *slot = AllocActor(8, *(s32 *) ((u8 *) src - 0xC), -1);

    if (slot != NULL) {
        (*(u8 **) ((u8 *) slot + 0x74))[4] = *(s32 *) ((u8 *) src - 8);
        (*(u8 **) ((u8 *) slot + 0x74))[5] = *(s32 *) ((u8 *) src - 4);
    }
    *(void **) ((u8 *) ctx + 0x10) = slot;
}
