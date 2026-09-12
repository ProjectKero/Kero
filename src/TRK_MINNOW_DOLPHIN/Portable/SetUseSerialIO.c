#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 lbl_8026FA30;

/**
 * @note Address: 0x800F73EC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Trivial setter storing `value` into lbl_8026FA30 (paired getter:
 * GetUseSerialIO.c).
 */
void SetUseSerialIO(u8 value) {
    lbl_8026FA30 = value;
}
