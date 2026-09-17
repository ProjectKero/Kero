#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011CEA0.h"

/**
 * @note Address: 0x8010FA4C
 * @note Size: 0x68
 * @note Match: 98.85%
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
 *
 * UPDATED 2026-09-17: `idx` was widened to `u8` (previously `s32`) -
 * retail's own `clrlslwi rD, rS, 24, 2` (clear-top-24-then-shift-left-2,
 * i.e. re-mask to a byte THEN shift) only emerges when the shifted value
 * is actually byte-typed in C; an `s32 idx` lets MWCC's CSE recognize the
 * shift's `& 0x1F` mask is already redundant with `idx`'s own definition
 * and drop it to a plain `slwi`, which is what this file previously
 * emitted. Also switched from a separate `s8 *p = ctx + shift;
 * M2C_FIELD(p, ..., 0xAC)` two-step to one combined-offset
 * `M2C_FIELD(ctx, ..., 0xAC + (idx << 2))` call, matching retail's real
 * `add r3,r3,shift` + immediate-0xAC `lwz` fold instead of a separate
 * `addi`+`lwzx` indexed load. Closed 2 of 6 real word diffs this way
 * (6->4). Remaining 4 are a commutative `add` operand-order tie-break on
 * the ctx branch (`add r3,r3,r0` vs `add r3,r0,r3` - MWCC canonicalizes
 * regardless of source order, confirmed not fixable by reordering the C
 * expression) plus the same `lbl_8027E614`-branch shape already used
 * identically in game/ActorEventFieldOpCluster_8010FAB4.c (far/SDA-base
 * addressing case, not reachable via the same ctx-branch fix).
 */
s16 fn_8010FA4C(void *ctx, u32 useCallback, s32 index) {
    u8 idx;
    s32 value;

    if (useCallback != 0) {
        value = (u16) fn_8011CEA0(ctx, index);
    } else {
        idx = index & 0x1F;
        if (idx < 0x10) {
            value = M2C_FIELD(ctx, s32 *, 0xAC + (idx << 2));
        } else {
            value = M2C_FIELD(lbl_8027E614 + (idx << 2), s32 *, -0x40);
        }
    }
    return (s16) value;
}
