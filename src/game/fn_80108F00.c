#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80108F00
 * @note Size: 0x34
 *
 * NonMatching: 6/15 words differ (raw_bytes_match against the retail
 * passthrough object - a prior "TRUE 100%" claim on this function was
 * false, corrected 2026-09-04). Real logic/control-flow/relocations are
 * all correct - returns fn_8010CE38()'s +0x4 byte field if the call
 * returns non-NULL, else 0. The real gap is the prologue/epilogue frame
 * size: retail reserves a 0x10-byte stack frame (`stwu r1,-0x10(r1)`,
 * LR saved at 0x14(r1)), this compile reserves only the ABI-minimum
 * 8-byte frame (`stwu r1,-0x8(r1)`, LR at 0x4(r1)) - same instruction
 * count/total size (0x34 either way), just a different frame-size
 * constant baked into 4 instructions. Tried a single-exit-point
 * rewrite (result local instead of 2 early returns) - no effect. Real
 * struct/field names unconfirmed, no caller found yet.
 */
void *fn_8010CE38(void);                            /* extern, still undecompiled */

u8 fn_80108F00(void) {
    void *temp_r3;

    temp_r3 = fn_8010CE38();
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, u8 *, 4);
    }
    return 0U;
}
