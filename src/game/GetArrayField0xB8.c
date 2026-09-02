#include <dolphin/types.h>

extern u8 lbl_8026B000[0x220];

/**
 * @note Address: 0x800E4FF4
 * @note Size: 0x18
 *
 * true 100% - the base+offset add needed a real pointer local
 * (`p = lbl_8026B000; p = p + index * 0x110;`) rather than a single
 * folded expression, so MWCC computes the base into the same register
 * it later adds the offset into (matching retail's `add r3,r3,r0`)
 * instead of keeping base/offset in separate registers (found via
 * decomp-permuter). Element stride 0x110. Reads element[index]'s field
 * at +0xB8. Struct/field name unconfirmed.
 */
u32 MaybeGetArrayField0xB8(s32 index) {
    u8 *p = lbl_8026B000;
    p = p + index * 0x110;
    return *(u32 *) (p + 0xB8);
}
