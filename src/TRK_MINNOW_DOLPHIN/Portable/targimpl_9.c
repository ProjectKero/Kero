#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>

/* real total size 0x10 confirmed via symbols.txt/disasm - only the fields
 * this function actually touches (exceptionInfo.PC@0x0, u32;
 * exceptionInfo.exceptionID@0x8, u16) are named here via raw offsets,
 * matching this project's established convention for this same global
 * elsewhere (targimpl_6.c's own TRKExceptionStatus view only names
 * exceptionDetected@0xd) - each TU views the fields it actually needs. */
extern u8 gTRKExceptionStatus[0x10];

/* real total size 0x430 confirmed via symbols.txt; used below by
 * TRKTargetEnableTrace/AddExceptionInfo/AddStopInfo, see the 2nd extern
 * further down for the full field-offset documentation. */
extern u8 gTRKCPUState[0x430];

/* real pikmin2 address 0x800BF5F8/size 0x4C - kept as its own static
 * function (matching ac-decomp's real source) so -inline auto folds it at
 * this call site exactly like retail, same N/A-address-inline pattern as
 * targimpl_7.c's own copy (a separate TU needs its own copy - MWCC can't
 * fold a cross-TU call to a `static` function). */
static DSError TRKTargetReadInstruction(void *data, u32 start) {
    DSError error;
    u32 registersLength = 4;

    error = TRKTargetAccessMemory(data, start, &registersLength, MEMACCESS_UserMemory, TRUE);

    if (error == DS_NoError && registersLength != 4) {
        error = DS_InvalidMemory;
    }

    return error;
}

/* TRKTargetEnableTrace/TRKTargetDoStep (pikmin2/ac-decomp both Address:
 * N/A) have no real address of their own - a separate TU needs its own
 * static copy for -inline auto to fold them away at their call sites here,
 * same N/A-function pattern as targimpl_7.c's own copies (that file's own
 * comment documents the 2 real divergences from pikmin2/ac-decomp's
 * literal source: gTRKState.isStopped is set directly, not via
 * TRKTargetSetStopped(), and TRKStepStatus.type is really a single byte). */
static DSError TRKTargetEnableTrace(BOOL val) {
    if (val) {
        *(u32 *) (gTRKCPUState + 0x1f8) = (*(u32 *) (gTRKCPUState + 0x1f8) | 0x400);
    } else {
        *(u32 *) (gTRKCPUState + 0x1f8) = (*(u32 *) (gTRKCPUState + 0x1f8) & ~0x400);
    }
    return DS_NoError;
}

static DSError TRKTargetDoStep(void) {
    gTRKStepStatus.active = TRUE;
    TRKTargetEnableTrace(TRUE);

    if (gTRKStepStatus.type == DSSTEP_IntoCount || gTRKStepStatus.type == DSSTEP_OverCount) {
        gTRKStepStatus.count--;
    }

    /* real Kero disasm: gTRKState.isStopped set directly here, not via a
     * TRKTargetSetStopped() call - that function lives in a different
     * translation unit (targimpl_3.c) so -inline auto can't fold a call
     * to it here even though it's trivial; same divergence already
     * documented at targimpl_7.c's own copy of this exact helper. */
    gTRKState.isStopped = FALSE;
    return DS_NoError;
}

/**
 * @note Address: 0x800F599C
 * @note Size: 0x7C
 *
 * Landed against ac-decomp's real source (targimpl.c) - prepended, exactly
 * contiguous with TRKTargetSingleStep below (own file, not contiguous with
 * targimpl_8.c/TargetGetPC.c on the other side). Real Kero signature (see
 * trk.h) uses `isOver` for ac-decomp's `stepOver`.
 */
DSError TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, BOOL isOver) {
    DSError error = DS_NoError;

    if (isOver) {
        error = DS_UnsupportedError;
    } else {
        gTRKStepStatus.type = DSSTEP_IntoRange;
        gTRKStepStatus.rangeStart = rangeStart;
        gTRKStepStatus.rangeEnd = rangeEnd;
        error = TRKTargetDoStep();
    }

    return error;
}

/**
 * @note Address: 0x800F5A18
 * @note Size: 0x6C
 *
 * Landed against ac-decomp's real source (targimpl.c) - appended, exactly
 * contiguous with TRKTargetStepOutOfRange above and with
 * TRKTargetAddExceptionInfo below. `count` really is u32 at this level
 * (matching ac-decomp) despite its sole real caller (msghndlr.c's
 * TRKDoStep) only ever passing a u8 local - retail stores the raw
 * incoming register straight into gTRKStepStatus.count with no defensive
 * mask, confirmed via disasm/raw_bytes_match (a u8 parameter here would
 * cost an extra clrlwi retail doesn't have).
 */
DSError TRKTargetSingleStep(u32 count, BOOL isOver) {
    DSError error = DS_NoError;

    if (isOver) {
        error = DS_UnsupportedError;
    } else {
        gTRKStepStatus.type = DSSTEP_IntoCount;
        gTRKStepStatus.count = count;
        error = TRKTargetDoStep();
    }

    return error;
}

/**
 * @note Address: 0x800F5A84
 * @note Size: 0xAC
 *
 * Landed 2026-09-04 against ac-decomp's real source (targimpl.c) - true
 * 100% (raw_bytes_match confirmed). Own file (not contiguous with
 * anything currently landed - sandwiched in an auto-blob gap between
 * game/GetTrkCpuStateField0x80.c and targimpl_7.c); TRKTargetAddStopInfo
 * below IS exactly contiguous with this function's end, appended here
 * rather than a new file.
 */
DSError TRKTargetAddExceptionInfo(MessageBuffer *buffer) {
    DSError error;
    u32 instruction;

    error = TRKAppendBuffer1_ui32(buffer, *(u32 *) (gTRKExceptionStatus + 0));
    if (error == DS_NoError) {
        error = TRKTargetReadInstruction(&instruction, *(u32 *) (gTRKExceptionStatus + 0));
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui32(buffer, instruction);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui16(buffer, *(u16 *) (gTRKExceptionStatus + 8));
    }

    return error;
}

/* real total size 0x430 confirmed via symbols.txt; only the fields this
 * function actually touches are named via raw offsets, matching this
 * file's own convention for gTRKExceptionStatus above: Default.PC@0x80
 * (u32, confirmed via TargetGetPC.c/targimpl_6.c disasm),
 * Extended1.exceptionID@0x2f8 (real type u32 per ac-decomp's own
 * ppc_reg.h Extended1_PPC_6xx_7xx, confirmed via targimpl_7.c disasm -
 * NOT the hand-computed 0x2f4 a literal Default_PPC+Float_PPC+Extended1
 * struct-arithmetic offset would give, see targimpl_6.c's own comment for
 * why), and Float.FPR[i]@0x98+i*8 (u64 per ac-decomp, but only the LOW
 * 32-bit half at +4 is ever loaded here - see below). */
extern u8 gTRKCPUState[0x430];

/**
 * @note Address: 0x800F5B30
 * @note Size: 0x124
 *
 * Landed 2026-09-04 against ac-decomp's real source (targimpl.c) - true
 * 100% (raw_bytes_match confirmed). Appended (exactly contiguous with
 * TRKTargetAddExceptionInfo above). Real ac-decomp source calls the same
 * TRKTargetReadInstruction both functions in this file share - reusing
 * this file's existing static copy (declared above) reproduces that: it
 * fully inlines away at both call sites (confirmed via disasm - a direct
 * `bl TRKTargetAccessMemory`, no intermediate call), same as
 * TRKTargetAddExceptionInfo's own call.
 *
 * Real 64-iteration register dump: 32 GPRs (gTRKCPUState.Default.GPR[],
 * real type u32) each truncated to (u16) before being sent through the
 * u32 append helper, then 32 FPRs (gTRKCPUState.Float.FPR[], real type
 * u64) each ALSO truncated to (u16) before being sent through the u64
 * append helper - ac-decomp's own literal source really does throw away
 * all but the low 16 bits of every register it reports for this message
 * (not a decompilation artifact - TRK's "add stop info" message genuinely
 * only sends a coarse register snapshot). Confirmed via disasm that only
 * the LOW 32-bit half of each 64-bit FPR slot is ever loaded (a single
 * `lwz` at +4 into the 8-byte slot, never the high half at +0) - the high
 * half is provably dead once the value is truncated to 16 bits, so it's
 * read directly here as a u32 rather than materializing an unused u64
 * temporary just to cast it away.
 */
DSError TRKTargetAddStopInfo(MessageBuffer *buffer) {
    DSError error;
    u32 instruction;
    s32 i;

    error = TRKAppendBuffer1_ui32(buffer, *(u32 *) (gTRKCPUState + 0x80));
    if (error == DS_NoError) {
        error = TRKTargetReadInstruction(&instruction, *(u32 *) (gTRKCPUState + 0x80));
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui32(buffer, instruction);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui16(buffer, (u16) *(u32 *) (gTRKCPUState + 0x2f8));
    }

    if (error == DS_NoError) {
        for (i = 0; i < 32; i++) {
            error = TRKAppendBuffer1_ui32(buffer, (u16) *(u32 *) (gTRKCPUState + i * 4));
        }
        for (i = 0; i < 32; i++) {
            error = TRKAppendBuffer1_ui64(buffer, (u16) *(u32 *) (gTRKCPUState + 0x9c + i * 8));
        }
    }

    return error;
}
