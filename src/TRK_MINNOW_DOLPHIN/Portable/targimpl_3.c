#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5710
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Real TRKTargetStop (ac-decomp declares it `u32 TRKTargetStop()`; Kero's
 * confirmed signature is `DSError TRKTargetStop(void)`, same 4-byte
 * int-register return). Sets gTRKState.isStopped directly rather than
 * calling TRKTargetSetStopped(), despite this file also defining that
 * function.
 */
DSError TRKTargetStop(void) {
    gTRKState.isStopped = TRUE;
    return DS_NoError;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

void TRKTargetSetStopped(u32 stopped) {
    gTRKState.isStopped = stopped;
}

/**
 * @note Address: 0x800F5748
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Landed against ac-decomp's real source (targimpl.c) - appended, exactly
 * contiguous with TRKTargetSetStopped above. `options` is real but unused
 * (ac-decomp's own source leaves this 1st param unnamed).
 */
DSError TRKTargetFlushCache(u8 options, void *start, void *end) {
    if (start < end) {
        TRK_flush_cache((u32) start, (u8 *) end - (u8 *) start);
        return DS_NoError;
    }

    return DS_InvalidMemory;
}
