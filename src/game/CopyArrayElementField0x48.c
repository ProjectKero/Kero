#include <dolphin/types.h>

/**
 * @note Address: 0x800A60A8
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Element stride 0x60, base offset 0xC. Copies an element's field at +0x48
 * into its own field at +0x4.
 */
void MaybeCopyArrayElementField0x48(void *base, s32 index) {
    u8 *elem = (u8 *) base + index * 0x60 + 0xC;
    *(s32 *) (elem + 4) = *(s32 *) (elem + 0x48);
}

#include "game/fn_800A60C0.h"
#include "game/Scene.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029ECAC; /* 0.0f */

/**
 * @note Address: 0x800A60C0
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Initializes a spawn-record element (SAME stride-0x60/base-0xC layout
 * as MaybeCopyArrayElementField0x48 above): stores `c` (twice, at
 * +0x4c and +0x50), `d` at +0x54, `e` at +0x58, and a fixed 0.0f at
 * +0x5c. Copies the element's own +4 word into +0x48 and ORs bit
 * 0x2000 into its own +0x44 flags word, then quantizes its own
 * +0x4c/+0x4e float pair (scaled by its own +0x4c float, confirmed via
 * ground-truth disasm) into signed-16-bit fixed-point form at +4/+6
 * via a real Gekko paired-single quantized load/store (GQR2, type 2) -
 * hand-transcribed as a real asm island (m2c can't decode quantized
 * psq_l/psq_st either) rather than derived scalar C, to avoid silently
 * miscomputing the exact fixed-point scale/rounding. Was previously
 * unclaimed; confirmed 1 real caller (game/ActorEventHandlerCluster_8002C040.c's
 * OpForwardPoolFieldValueAndThreeFloats1). Real struct/field names
 * unconfirmed - kept as raw offsets.
 *
 * @note Match: 100% (TRUE) - retail reuses `index`'s own register for
 * the final `base+index` sum instead of a fresh `entry` variable
 * (which the compiler put in a different physical register than
 * retail's own choice); eliminating the separate `entry` register
 * variable and computing the sum back into `index` itself matched
 * exactly.
 */
void fn_800A60C0(register s32 base, register s32 index, register f32 c, register f32 d, register f32 e) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        mulli   index, index, 0x60
        lfs     f0, lbl_8029ECAC
        addi    index, index, 0xc
        add     index, base, index
        stfs    c, 0x50(index)
        stfs    c, 0x4c(index)
        stfs    d, 0x54(index)
        stfs    e, 0x58(index)
        stfs    f0, 0x5c(index)
        lwz     r0, 4(index)
        stw     r0, 0x48(index)
        lwz     r0, 0x44(index)
        ori     r0, r0, 0x2000
        stw     r0, 0x44(index)
        lfs     f2, 0x4c(index)
        psq_l   f1, 0x48(index), 0, 2
        psq_l   f0, 0x4a(index), 0, 2
        ps_muls0 f1, f1, f2
        ps_muls0 f0, f0, f2
        psq_st  f1, 4(index), 0, 2
        psq_st  f0, 6(index), 0, 2
    }
#endif // clang-format on
}
