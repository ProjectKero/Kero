#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/fn_80141044.h"

extern const f32 kThreePointZero; /* 3.0f */
extern const f32 kNegativeOnePointZero; /* -1.0f */
extern const f32 kTenPointZero; /* 10.0f */
extern const f32 kTwoPointZero; /* 2.0f */

/**
 * @note Address: 0x8004C2B4
 * @note Size: 0x140
 *
 * Calls fn_8003E6B8(arg1, 0xC), then initializes arg1's own +0x74
 * substruct: clears +0x1C, caches arg0/arg2/farg0/farg1 into
 * +0x24/+0x2C/+0x34/+0x38, sets fixed +0x3C/+0x40 constants (3.0f/
 * -1.0f), copies 3 f32 fields from arg0 (+0x38/+0x3C/+0x40 ->
 * +0x44/+0x48/+0x4C), and sets +0x50 to `10.0f*fn_80141044()+2.0f`. ORs
 * flag bits into both arg0's and arg1's own +0x10 flags words, then
 * selects a fixed ARGB color constant for +0x30 based on arg0's own
 * +0x74 substruct's own +0x78 u16 field (11/12/15, else a default).
 * Returns arg1. Real struct/field names and function name unconfirmed;
 * no caller found yet.
 *
 * TRUE 100% - m2c's own first-cut had wrongly attributed a bogus 3.0f
 * argument to the fn_80141044 call (real header is a confirmed 0-arg
 * `f32 fn_80141044(void)` - no float register is ever loaded for this
 * call site in the disasm; the "3.0f" m2c invented was actually just
 * `lfs f0, 0x40(r27)` feeding a completely separate, earlier store).
 * Needed local declaration order `sub, outer` (not source-usage order)
 * to match retail's real r30/r31 register assignment. The 4 float
 * literals (3.0f/-1.0f/10.0f/2.0f) are declared as named `extern const
 * f32` globals (kThreePointZero/kNegativeOnePointZero/kTenPointZero/
 * kTwoPointZero) against their real dtk-recovered .sdata2 addresses
 * instead of bare literals - this project's standard "always extern
 * const, never a bare literal" pooled-constant technique (see
 * game/fn_80052ED0.c) - which resolves the relocation-target NAME to
 * retail's own, not just an equivalent anonymous pool entry. rawdiff
 * IDENTICAL, not just relocation-name-equivalent.
 */
void *fn_8004C2B4(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1) {
    void *sub;
    void *outer;
    u16 kind;

    outer = *(void **) ((u8 *) arg0 + 0x74);
    fn_8003E6B8(arg1, 0xC);
    sub = *(void **) ((u8 *) arg1 + 0x74);
    *(s8 *) ((u8 *) sub + 0x1C) = 0;
    *(void **) ((u8 *) sub + 0x24) = arg0;
    *(s32 *) ((u8 *) sub + 0x2C) = arg2;
    *(f32 *) ((u8 *) sub + 0x34) = farg0;
    *(f32 *) ((u8 *) sub + 0x38) = farg1;
    *(f32 *) ((u8 *) sub + 0x3C) = kThreePointZero;
    *(f32 *) ((u8 *) sub + 0x40) = kNegativeOnePointZero;
    *(f32 *) ((u8 *) sub + 0x44) = *(f32 *) ((u8 *) arg0 + 0x38);
    *(f32 *) ((u8 *) sub + 0x48) = *(f32 *) ((u8 *) arg0 + 0x3C);
    *(f32 *) ((u8 *) sub + 0x4C) = *(f32 *) ((u8 *) arg0 + 0x40);
    *(f32 *) ((u8 *) sub + 0x50) = kTenPointZero * fn_80141044() + kTwoPointZero;
    *(s32 *) ((u8 *) arg0 + 0x10) |= 0x40;
    *(s32 *) ((u8 *) arg1 + 0x10) |= 4;
    kind = *(u16 *) ((u8 *) outer + 0x78);
    switch (kind) {
    case 11:
        *(s32 *) ((u8 *) sub + 0x30) = 0x821432FF;
        break;
    case 12:
        *(s32 *) ((u8 *) sub + 0x30) = 0xC3C6C8FF;
        break;
    case 15:
        *(s32 *) ((u8 *) sub + 0x30) = 0x464646FF;
        break;
    default:
        *(s32 *) ((u8 *) sub + 0x30) = 0x148232FF;
        break;
    }
    return arg1;
}
