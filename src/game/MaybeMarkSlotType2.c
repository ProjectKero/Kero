#include <dolphin/types.h>

extern s32 fn_8007BA34(s32 a);

/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800BEC88_text.s).
 * If fn_8007BA34(ctx's own field +0xC) returns nonzero, sets ctx's own
 * field +0 to 2. True 100%.
 */
void MaybeMarkSlotType2(void *ctx) {
    if (fn_8007BA34(*(s32 *) ((u8 *) ctx + 0xC)) != 0) {
        *(s32 *) ctx = 2;
    }
}
