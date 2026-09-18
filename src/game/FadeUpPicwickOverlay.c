#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/FadeUpPicwickOverlay.h"

extern f32 lbl_8029EF60;
extern f32 lbl_8029EF64;
extern f32 lbl_8029EF68;

/**
 * @note Address: 0x800C5A2C
 * @note Size: 0x48
 * @note Match: 91.39% (fuzzy)
 *
 * The "fade DOWN" mirror of FadeUpPicwickOverlay below (found while ground-truth-
 * disassembling that function's own callers, e.g. game/UpdatePicwickScreenFrame.c's
 * real body - address-contiguous, immediately precedes it, and shares
 * its exact instruction shape with the add/max clamp swapped for a
 * subtract/min clamp): decrements a float accumulator at `dst+0x0` by
 * `value` (floored at lbl_8029EF60, the min-clamp sibling of
 * FadeUpPicwickOverlay's own lbl_8029EF68), then re-derives the SAME scaled byte
 * at `dst+0x4` via the SAME lbl_8029EF64 scale constant - the two
 * functions are genuinely a matched up/down pair over one shared
 * accumulator+derived-byte record, confirmed via game/UpdatePicwickScreenFrame.c's
 * own real body, which calls one or the other on the SAME `dst` address
 * depending on which direction a given crossfade/highlight widget should
 * be animating that frame.
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8005B4A8_text.s
 * shows this address as the real callee at every `dst+=value` site).
 * NonMatching, same accepted instruction-scheduling residual class as
 * FadeUpPicwickOverlay below (real logic/operands confirmed, load-ordering not
 * chased further).
 */
void FadeDownPicwickOverlay(void *dst, f32 value) {
    f32 minVal = lbl_8029EF60;

    M2C_FIELD(dst, f32 *, 0) = (f32) (M2C_FIELD(dst, f32 *, 0) - value);
    if (M2C_FIELD(dst, f32 *, 0) < minVal) {
        M2C_FIELD(dst, f32 *, 0) = minVal;
    }
    M2C_FIELD(dst, s8 *, 4) = (s8) (lbl_8029EF64 * M2C_FIELD(dst, f32 *, 0));
}

/**
 * @note Address: 0x800C5A74
 * @note Size: 0x48
 * @note Match: 91.39% (fuzzy)
 *
 * Advances a float accumulator at `dst+0x0` by `value` (clamped to a max
 * of lbl_8029EF68), then re-derives a scaled byte at `dst+0x4` from the
 * (possibly clamped) accumulator: `(s8) (lbl_8029EF64 * dst[0])`. Called
 * 3 times from MaybeInitPicwickState (game/PicwickState.c) on 3 sibling
 * +0x24/+0x3C/+0x4C sub-records, each time with `value` = lbl_8029DBA8 -
 * looks like a shared "fade-in progress"/"counter tick" helper for those
 * 3 slots, but real struct/field semantics beyond this are not
 * independently confirmed. See FadeDownPicwickOverlay above for its "fade DOWN"
 * mirror, address-contiguous and fused into this same file.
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
 * accepted class as game/AllocAndInitAabbObject.c's own load-ordering gap.
 */
void FadeUpPicwickOverlay(void *dst, f32 value) {
    f32 maxVal = lbl_8029EF68;

    M2C_FIELD(dst, f32 *, 0) = (f32) (M2C_FIELD(dst, f32 *, 0) + value);
    if (M2C_FIELD(dst, f32 *, 0) > maxVal) {
        M2C_FIELD(dst, f32 *, 0) = maxVal;
    }
    M2C_FIELD(dst, s8 *, 4) = (s8) (lbl_8029EF64 * M2C_FIELD(dst, f32 *, 0));
}
