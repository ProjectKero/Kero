#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern BOOL gTRKBigEndian;

/**
 * @note Address: 0x800F5E70
 * @note Size: 0x60
 *
 * Real name/structure confirmed via ac-decomp's targimpl.c
 * (DSError TRKTargetCPUType(DSCPUType* cpuType)) - matches ground-truth
 * disasm exactly (a real struct-field-store sequence, not a raw byte
 * array indexed by pikmin2's literal `info[N] = ...` shape). Only one
 * direct `bl` caller found (0x800F3B3C), not yet identified.
 *
 * NonMatching: gTRKBigEndian is real .bss (not .sbss), so retail
 * computes its far address once and reuses it, while this compile
 * uses a 1-instr sda21-direct store - the same small-vs-far
 * addressing threshold class of gap already documented on
 * TRK_mainError/lc_base/gTRKInputPendingPtr elsewhere in this project
 * (see nubinit.c/mainloop.c's own comments). Fixed via -sdata 0/-sdata2 0.
 * Remaining 5-raw-diff gap (re-verified against ac-decomp's real struct
 * shape, not just pikmin2's - did NOT change the gap) is a genuine
 * register-number tie-break: retail computes gTRKBigEndian's far address
 * into r3, reusing r3 for the later `return 0`; this compile picks r4 for
 * the address, keeping r3 free throughout. Every instruction/opcode is
 * otherwise identical (raw_bytes_match confirms only the r3/r4 swap across
 * 4 instructions). ac-decomp's real struct-assignment shape doesn't change
 * the compiler's register choice either, confirming this is a genuine
 * codegen-level tie, not a source-shape artifact - not chased further.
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
