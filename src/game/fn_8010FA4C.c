#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011CEA0.h"

/**
 * @note Address: 0x8010FA4C
 * @note Size: 0x68
 *
 * If `useCallback` is set, forwards (ctx, index) to fn_8011CEA0 (a large,
 * still-unclaimed dispatcher confirmed via direct disasm to take a real
 * (ctx, index) pair - m2c's own per-call-site guess for it dropped the
 * implicit ctx argument since r3 is simply never reassigned before the
 * `bl`, making it look single-argument). Otherwise looks up a signed
 * 16-bit-truncated s32 field: `index & 0x1F` selects either
 * ctx+idx*4+0xAC (idx<0x10) or lbl_8027E614+idx*4-0x40 (idx>=0x10) -
 * lbl_8027E614 is a real 0x40-byte .bss array (16 s32 entries), not a
 * scalar, so it needs far (`lis`/`addi`) addressing, not small-data.
 */
s16 fn_8010FA4C(void *ctx, u32 useCallback, s32 index) {
    s32 idx;
    s32 value;
    s8 *p;

    if (useCallback != 0) {
        value = (u16) fn_8011CEA0(ctx, index);
    } else {
        idx = index & 0x1F;
        if ((u32) idx < 0x10) {
            p = (s8 *) ctx + ((index & 0x1F) << 2);
            value = M2C_FIELD(p, s32 *, 0xAC);
        } else {
            p = (s8 *) &lbl_8027E614[(index & 0x1F) << 2];
            value = M2C_FIELD(p, s32 *, -0x40);
        }
    }
    return (s16) value;
}
