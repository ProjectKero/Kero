#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5710
 * @note Size: 0x18
 *
 * Landed against ac-decomp's real source (targimpl.c) - prepended, exactly
 * contiguous with TRKTargetStopped below. ac-decomp's own source declares
 * this `u32 TRKTargetStop()`, but Kero's real confirmed signature (see
 * trk.h) is `DSError TRKTargetStop(void)` - same 4-byte int-register
 * return either way. Real disasm-confirmed divergence: retail sets
 * gTRKState.isStopped directly (24 bytes, raw_bytes_match confirmed) - it
 * does NOT call TRKTargetSetStopped() despite this file defining that
 * function too, same "direct field write, not cross-TU-looking call"
 * pattern already established at targimpl_7.c/targimpl_9.c's own
 * TRKTargetDoStep (see those files' own comments).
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
