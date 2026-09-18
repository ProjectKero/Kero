#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataFloats0x1C0x200x24.h"
#include "game/fn_800874A8.h"
#include "game/OpConfigureRenderSlotFromCtx.h"


/**
 * @note Address: 0x80028AC0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. Real signature takes 2 params -
 * the first is genuinely dead (retail never touches r3, only reads
 * r4), the classic K&R shape seen elsewhere in this project. If the
 * slot pointer at ctx-0x10 is non-NULL, calls fn_8003E6B8(slot, 0x36)
 * (game/RenderSlotFlags.h), fn_800874A8(slot) (still auto-blob
 * passthrough, not independently landed), then
 * MaybeSetActorExtraDataFloats0x1C0x200x24(slot, ctx-0xC, ctx-8,
 * ctx-4) (game/SetActorExtraDataFloats0x1C0x200x24.c) forwarding 3
 * floats located immediately before ctx. Reached only through
 * g_actorEventOpcodeTable, entry 389 (no direct `bl` callers found
 * anywhere else in the project). Real struct/field names unconfirmed.
 */
void OpConfigureRenderSlotFromCtx(ActorEventRecord *unused, void *ctx) {
    void *slot = *(void **) ((u8 *) ctx - 0x10);

    if (slot != NULL) {
        fn_8003E6B8(slot, 0x36);
        fn_800874A8(slot);
        MaybeSetActorExtraDataFloats0x1C0x200x24((Actor *) slot, *(f32 *) ((u8 *) ctx - 0xC), *(f32 *) ((u8 *) ctx - 8), *(f32 *) ((u8 *) ctx - 4));
    }
}
