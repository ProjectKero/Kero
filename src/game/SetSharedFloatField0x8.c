#include <dolphin/types.h>

extern u8 lbl_8016D8C8[0x18];

/**
 * @note Address: 0x80083178
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Setter for lbl_8016D8C8's own +8 f32 field. Sole bl caller at
 * 0x8002DD3C, not yet identified. Real struct/field names unconfirmed.
 */
void MaybeSetSharedFloatField0x8(f32 value) {
    *(f32 *) (lbl_8016D8C8 + 8) = value;
}

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Byte-identical shape to MaybeSetSharedFloatField0x8 above, offset +4
 * instead.
 */
void MaybeSetSharedFloatField0x4(f32 value) {
    *(f32 *) (lbl_8016D8C8 + 4) = value;
}

/**
 * @note Address: 0x80083198
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_80083198(void) {
}
