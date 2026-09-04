#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 lbl_8026FA30;

/**
 * @note Address: 0x800F73EC
 * @note Size: 0xC
 *
 * RENAMED 2026-09-04 from the guess "MaybeSetTrkTargetByte": this is the
 * real SetUseSerialIO - the sole `bl` caller is
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoSetOption (fn_800F1E4C),
 * matching ac-decomp/pikmin2's real `void SetUseSerialIO(u8)` exactly
 * (`if (sp9 == 1) SetUseSerialIO(sp8);`). True 100% - trivial setter
 * storing `value` into lbl_8026FA30 (paired getter: GetUseSerialIO.c).
 */
void SetUseSerialIO(u8 value) {
    lbl_8026FA30 = value;
}
