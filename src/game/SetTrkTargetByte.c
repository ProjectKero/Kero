#include <dolphin/types.h>

extern s8 lbl_8026FA30;

/**
 * @note Address: 0x800F73EC
 * @note Size: 0xC
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial setter storing `value` into lbl_8026FA30. Sole bl caller at
 * 0x800F1F50, not yet identified. Real purpose unconfirmed.
 */
void MaybeSetTrkTargetByte(s8 value) {
    lbl_8026FA30 = value;
}
