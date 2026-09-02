#include <dolphin/types.h>

extern u8 gTRKCPUState[0x430];

/**
 * @note Address: 0x800F598C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter (no argument used) for gTRKCPUState's own +0x80 s32
 * field, using the same raw-offset access style as this project's
 * other gTRKCPUState accessors (see TRK_MINNOW_DOLPHIN/Portable/
 * targimpl_6.c). Sole bl caller at 0x800F2358, not yet identified.
 */
s32 MaybeGetTrkCpuStateField0x80(void) {
    return *(s32 *) (gTRKCPUState + 0x80);
}
