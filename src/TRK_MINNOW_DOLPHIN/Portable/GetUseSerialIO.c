#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 lbl_8026FA30;

/**
 * @note Address: 0x800F73DC
 * @note Size: 0x10
 *
 * RENAMED 2026-09-04 from the guess "MaybeGetTrkTargetByte": this is the
 * real GetUseSerialIO, matching ac-decomp/pikmin2's real `u8
 * GetUseSerialIO(void)`. True 100% - trivial getter for lbl_8026FA30, the
 * same .bss byte set by SetUseSerialIO (TRK_MINNOW_DOLPHIN/Portable/
 * SetUseSerialIO.c), sitting immediately before it in retail. No direct
 * `bl` callers found, likely function-pointer-table referenced.
 */
u8 GetUseSerialIO(void) {
    return lbl_8026FA30;
}
