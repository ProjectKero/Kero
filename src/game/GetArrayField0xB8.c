#include <dolphin/types.h>

extern u8 lbl_8026B000[0x220];

/**
 * @note Address: 0x800E4FF4
 * @note Size: 0x18
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - a register-scheduling tie-break (retail reuses r3 for the
 * global base and folds the offset into it with `add r3,r3,r0`; this
 * compile keeps the offset in r4 and the base in r0, then
 * `add r3,r0,r4`), not fixable via a local offset variable, reordering
 * the addition, or indexing through a real struct-array type (all
 * tried, all produced identical codegen). Element stride 0x110. Reads
 * element[index]'s field at +0xB8. Struct/field name unconfirmed.
 */
u32 MaybeGetArrayField0xB8(s32 index) {
    return *(u32 *) (lbl_8026B000 + index * 0x110 + 0xB8);
}
