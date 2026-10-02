#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"

/**
 * @note Address: 0x80099C50
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_41) (unported - a large, jump-table-dispatched
 * function, likely a per-code render-slot setup dispatcher given the `cmplwi
 * r4,0xff` bounds check on its own 2nd arg), then reaches into a nested
 * struct at ctx+0x74 and writes `value` to its offset 0x21 and the constant 4
 * to its offset 0x20. Returns `ctx` unchanged (real disasm sets r3=ctx right
 * before the final 2 stores, with no other use of the original ctx after
 * InitCtxSubtypeAndAllocExtraData - the standard "returns its own first arg" pattern).
 */
void *ConfigureRenderSlot(void *ctx, s32 value) {
    u8 *slot;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_41);
    slot = *(u8 **) ((u8 *) ctx + 0x74);
    slot[0x21] = value;
    slot[0x20] = 4;
    return ctx;
}
