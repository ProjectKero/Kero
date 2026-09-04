#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 gTRKCPUState[0x430];

/**
 * @note Address: 0x800F598C
 * @note Size: 0x10
 *
 * RENAMED 2026-09-04 from the guess "MaybeGetTrkCpuStateField0x80": this is
 * the real TRKTargetGetPC - the sole `bl` caller is
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoStep (fn_800F20F0), in its
 * DSSTEP_IntoRange/DSSTEP_OverRange path (`pc = TRKTargetGetPC(); if
 * (pc >= rangeStart && pc <= rangeEnd) ...`), matching ac-decomp/pikmin2's
 * real `u32 TRKTargetGetPC(void)`. Pure getter (no argument used) for
 * gTRKCPUState's own +0x80 field - the saved LR slot immediately after the
 * 32-GPR array (32*4=0x80), using the same raw-offset access style as this
 * project's other gTRKCPUState accessors (see TRK_MINNOW_DOLPHIN/Portable/
 * targimpl_6.c). True 100%.
 */
u32 TRKTargetGetPC(void) {
    return *(u32 *) (gTRKCPUState + 0x80);
}
