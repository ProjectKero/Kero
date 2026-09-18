#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 gTRKCPUState[0x430];

/**
 * @note Address: 0x800F598C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Pure getter (no argument used) for gTRKCPUState's own +0x80 field - the
 * saved LR slot immediately after the 32-GPR array (32*4=0x80).
 */
u32 TRKTargetGetPC(void) {
    return *(u32 *) (gTRKCPUState + 0x80);
}
