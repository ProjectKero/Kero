#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/AllocActor.h"
#include "game/OpAllocRenderSlotEntry.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x80029550
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800291D0_text.s).
 * Allocates via AllocActor(8, source's field -0xC, -1); on success, writes
 * 2 bytes from the source's own fields -8/-4 into the new object's ctx+0x74
 * sub-struct (same nested pattern as MaybeConfigureRenderSlot) at offsets
 * 4/5, then always stores the (possibly NULL) result into ctx+0x10. The
 * ctx+0x74 sub-struct pointer must be re-read fresh before each of the 2
 * byte stores (retail does), not cached in a local (same "always
 * re-fetch" tell as game/RenderSlotLink.c). Reached only through
 * g_actorEventOpcodeTable, entry 72 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpAllocRenderSlotEntry(ActorEventRecord *ctx, void *src) {
    Actor *slot = (Actor *) AllocActor(8, *(s32 *) ((u8 *) src - 0xC), -1);

    if (slot != NULL) {
        ((ActorType8ExtraData *) slot->extraData)->kind = *(s32 *) ((u8 *) src - 8);
        ((ActorType8ExtraData *) slot->extraData)->unk5 = *(s32 *) ((u8 *) src - 4);
    }
    ctx->result = (s32) slot;
}
