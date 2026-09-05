#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_800C5A74.h"

extern f32 lbl_8029EF64;
extern f32 lbl_8029EF68;

/**
 * @note Address: 0x800C5A74
 * @note Size: 0x48
 *
 * Advances a float accumulator at `dst+0x0` by `value` (clamped to a max
 * of lbl_8029EF68), then re-derives a scaled byte at `dst+0x4` from the
 * (possibly clamped) accumulator: `(s8) (lbl_8029EF64 * dst[0])`. Called
 * 3 times from MaybeInitPicwickState (game/PicwickState.c) on 3 sibling
 * +0x24/+0x3C/+0x4C sub-records, each time with `value` = lbl_8029DBA8 -
 * looks like a shared "fade-in progress"/"counter tick" helper for those
 * 3 slots, but real struct/field semantics beyond this are not
 * independently confirmed.
 *
 * Confirmed via m2c + ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800C0294_text.s): real 2-arg signature - a
 * spurious 2nd pointer argument m2c had inferred here (from a dead,
 * unrelated magic-double conversion constant left in r4 at every one of
 * this function's 3 call sites) was fixed by hand, matching
 * game/PicwickState.c's own comment on this function's real callers.
 *
 * NonMatching (raw_bytes_match: 7/18 instructions differ, all past the
 * first store): logic/control-flow/every operand confirmed correct via
 * full instruction diff - the only gap is retail loading the shared
 * lbl_8029EF68 constant BEFORE the initial `dst[0]+value` read, while
 * every structural variant tried here (direct extern reads, an early
 * cached local in every declaration order tried, an explicit `f32 *`
 * pointer local instead of M2C_FIELD, an intermediate sum temp) instead
 * loads `dst[0]` first - a pure instruction-scheduling residual, same
 * accepted class as game/fn_800AA7CC.c's own load-ordering gap.
 */
void fn_800C5A74(void *dst, f32 value) {
    f32 maxVal = lbl_8029EF68;

    M2C_FIELD(dst, f32 *, 0) = (f32) (M2C_FIELD(dst, f32 *, 0) + value);
    if (M2C_FIELD(dst, f32 *, 0) > maxVal) {
        M2C_FIELD(dst, f32 *, 0) = maxVal;
    }
    M2C_FIELD(dst, s8 *, 4) = (s8) (lbl_8029EF64 * M2C_FIELD(dst, f32 *, 0));
}
