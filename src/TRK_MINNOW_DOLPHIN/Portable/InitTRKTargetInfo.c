#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5E70
 * @note Size: 0x60
 *
 * RENAMED 2026-09-04 from the guess "MaybeInitTRKTargetInfo": this is the
 * real TRKTargetCPUType - the sole `bl` caller is
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoCPUType (fn_800F3A30, real
 * command byte 6 in dispatch.c's own lbl_8025A448 table), which passes a
 * stack DSCPUType struct here then appends its 7 fields verbatim to the
 * reply message - exactly matching ac-decomp/pikmin2's real `DSError
 * TRKTargetCPUType(DSCPUType*)`. Fills the 7-byte struct: cpuMajor = 0,
 * cpuMinor = fn_800F6EB0() (a constant 0x54, CPU-family/platform ID),
 * bigEndian = gTRKBigEndian, defaultTypeSize/extended1TypeSize = 4,
 * fpTypeSize/extended2TypeSize = 8 (int/double size pairs, matching the
 * standard TRK target-type descriptor shape). Always returns DS_NoError.
 *
 * NonMatching: gTRKBigEndian is real .bss (not .sbss), so retail
 * computes its far address once and reuses it, while this compile
 * uses a 1-instr sda21-direct store - the same small-vs-far
 * addressing threshold class of gap already documented on
 * TRK_mainError/lc_base/gTRKInputPendingPtr elsewhere in this project
 * (see nubinit.c/mainloop.c's own comments), not chased further here
 * either. Kept as byte-index writes into a cast u8* (rather than
 * DSCPUType field writes) since that's the exact form the existing
 * register-tiebreak analysis above was tuned against - switching to
 * struct-field writes risks perturbing MWCC's register choice again.
 */
DSError TRKTargetCPUType(DSCPUType *out) {
    u8 *info = (u8 *) out;

    info[0] = 0;
    info[1] = fn_800F6EB0();
    info[2] = gTRKBigEndian;
    info[3] = 4;
    info[4] = 8;
    info[5] = 4;
    info[6] = 8;
    return DS_NoError;
}
