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

/**
 * @note Address: 0x800F5A84
 * @note Size: 0xAC
 *
 * Landed 2026-09-04 against ac-decomp's real source (targimpl.c) - true
 * 100% (raw_bytes_match confirmed). Own file (not contiguous with
 * anything currently landed - sandwiched in an auto-blob gap between
 * game/GetTrkCpuStateField0x80.c and targimpl_7.c).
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
