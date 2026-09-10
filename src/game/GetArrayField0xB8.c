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
 *
 * lbl_8026B000 is 0x220 bytes total (= exactly 2 elements at this
 * stride). Confirmed to be a lock-guarded 2-slot resource pool: the real
 * acquire function, landed as dolphin/card/CARDBios_800E3704.c (__CARDGetControlBlock,
 * 76.6% - real logic/branches/relocations all confirmed, small residual
 * prologue-scheduling gap only), computes this SAME base+index*0x110
 * address, validates index/state, and either returns an error or claims
 * the slot (element+4 = -1) inside a real critical section
 * (OSDisableInterrupts/OSRestoreInterrupts). game/sweep/sweep_800E500C.c
 * (field +0x88) and sweep_800E5410.c (field +0x84, 14 real callers) are
 * 2 more confirmed sibling field-getters on the same array/struct - see
 * sweep_800E500C.c's own comment for the full writeup. The pooled
 * resource's real-world meaning still isn't confirmed.
 */
u32 MaybeGetArrayField0xB8(s32 index) {
    u8 *p = lbl_8026B000;
    p = p + index * 0x110;
    return *(u32 *) (p + 0xB8);
}
