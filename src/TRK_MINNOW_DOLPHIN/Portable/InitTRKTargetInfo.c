#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5E70
 * @note Size: 0x60
 *
 * RENAMED 2026-09-04 from the guess "MaybeInitTRKTargetInfo": this is the
 * real TRKTargetCPUType, confirmed independently via both ac-decomp's
 * targimpl.c source AND the sole `bl` caller,
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoCPUType (fn_800F3A30, real
 * command byte 6 in dispatch.c's own lbl_8025A448 table), which passes a
 * stack DSCPUType struct here then appends its 7 fields verbatim to the
 * reply message - exactly matching ac-decomp/pikmin2's real `DSError
 * TRKTargetCPUType(DSCPUType*)`. Fills the 7-byte struct: cpuMajor = 0,
 * cpuMinor = TRKTargetCPUMinorType() (a constant 0x54, CPU-family/platform
 * ID), bigEndian = gTRKBigEndian, defaultTypeSize/extended1TypeSize = 4,
 * fpTypeSize/extended2TypeSize = 8 (int/double size pairs, matching the
 * standard TRK target-type descriptor shape). Always returns DS_NoError.
 * Uses real struct-field writes (ac-decomp's real shape, not pikmin2's
 * literal byte-array `info[N] = ...` form).
 *
 * TRUE 100% (raw_bytes_match confirmed IDENTICAL): gTRKBigEndian is real
 * .bss (not .sbss), so retail computes its far address once and reuses
 * it - same small-vs-far addressing threshold class of gap already
 * documented on TRK_mainError/lc_base/gTRKInputPendingPtr elsewhere in
 * this project (see nubinit.c/mainloop.c's own comments), fixed here via
 * -sdata 0/-sdata2 0. Combined with the real ac-decomp struct-field-write
 * shape (rather than pikmin2's hand-guessed byte-array form), this closes
 * completely with no residual - a genuine register-number tie-break each
 * agent hit independently while testing the addressing fix and the
 * struct-shape fix in isolation vanished once both were applied together.
 */
DSError TRKTargetCPUType(DSCPUType *cpuType) {
    cpuType->cpuMajor = 0;
    cpuType->cpuMinor = TRKTargetCPUMinorType();
    cpuType->bigEndian = gTRKBigEndian;
    cpuType->defaultTypeSize = 4;
    cpuType->fpTypeSize = 8;
    cpuType->extended1TypeSize = 4;
    cpuType->extended2TypeSize = 8;
    return DS_NoError;
}
