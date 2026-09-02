#include <dolphin/types.h>

extern u8 lbl_8016D8C8[0x18];

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeSetSharedFloatField0x8
 * (game/SetSharedFloatField0x8.c), offset +4 instead. Sole bl caller
 * at 0x8002DD60, not yet identified.
 */
void MaybeSetSharedFloatField0x4(f32 value) {
    *(f32 *) (lbl_8016D8C8 + 4) = value;
}
