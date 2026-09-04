#include <dolphin/types.h>
#include "game/TryEnterState2AndResetFields.h"


/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800BEC88_text.s).
 * If TryEnterState2AndResetFields(ctx's own field +0xC) returns nonzero, sets ctx's own
 * field +0 to 2. True 100%.
 */
void MaybeMarkSlotType2(void *ctx) {
    if (TryEnterState2AndResetFields((void *) *(s32 *) ((u8 *) ctx + 0xC)) != 0) {
        *(s32 *) ctx = 2;
    }
}
