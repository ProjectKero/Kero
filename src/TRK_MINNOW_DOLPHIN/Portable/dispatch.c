#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/DispatchCommands.h>

/*
 * Kero's TRKDispatchMessage does NOT match pikmin2's literal switch-statement
 * source (see pikmin2/src/Dolphin/TRK_MINNOW_DOLPHIN/dispatch.c). Instead the
 * command byte indexes directly into a 32-entry function-pointer jump table
 * (MaybeDispatchTable, .data:0x8025A448) whose valid length is stored in a
 * separate runtime-initialized global (MaybeDispatchTableSize, .bss:0x8026D268)
 * that TRKInitializeDispatcher sets to 0x20 (32).
 *
 * Extracted ground truth (build/orig_main.dol @ 0x8025A448, 34 words = 0x88
 * bytes, matching the dtk-claimed object size): 16 of the 32 meaningful slots
 * point to distinct real handler functions, the other 16 (all remaining
 * "default" slots, including command 0) point to the same fallback handler
 * TRKDoUnsupported, and the trailing 2 words (indices 32-33, outside the
 * valid 0x20 range) are zero padding included in the object's claimed byte
 * range but never read.
 *
 * All 16 distinct handlers are now landed for real in
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c - ac-decomp's real msghndlr.c
 * (GAFE01_00 build) is the primary reference: every one of Kero's 16 real
 * handler sizes (plus the real standalone TRKStandardACK) matches
 * ac-decomp's own compiled size BYTE FOR BYTE, and their real address order
 * is the exact reverse of ac-decomp's own source declaration order - very
 * strong evidence this is the literal same real MetroTRK msghndlr.c source,
 * not game-specific customization. pikmin2's own msghndlr.c is a smaller/
 * older MetroTRK build (different sizes throughout), so it does NOT closely
 * match here - see msghndlr.c's own top comment for the full writeup.
 */

typedef DSError (*MaybeTRKDispatchFunc)(MessageBuffer *msg);

/* TRKSetBufferPosition: already landed for real in msgbuf.c
 * (DSError TRKSetBufferPosition(MessageBuffer* msg, u32 pos)) - called here
 * with pos=0, i.e. rewinds the message buffer before reading, matching
 * pikmin2's TRKSetBufferPosition(msg, 0) at the top of TRKDispatchMessage. */

/* MaybeDispatchTable: .data:0x8025A448, size 0x88 (34 words). Only indices
 * 0..0x1F are ever reachable (bounds-checked against MaybeDispatchTableSize
 * below); the trailing 2 words are unread zero padding included in the
 * dtk-claimed object range. Command 6 (TRKDoCPUType) and command 0x16
 * (TRKDoFlushCache) are real, live commands in THIS build's table despite
 * not existing in the standard DSMSG_ enum in either reference decomp (both
 * compile those 2 handlers as real, unused/unwired dead code) - see
 * msghndlr.c's own per-function comments. */
MaybeTRKDispatchFunc lbl_8025A448[34] = {
    TRKDoUnsupported, TRKDoConnect, TRKDoDisconnect, TRKDoReset, TRKDoVersions, TRKDoSupportMask, TRKDoCPUType,
    TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported,
    TRKDoReadMemory, TRKDoWriteMemory, TRKDoReadRegisters, TRKDoWriteRegisters,
    TRKDoUnsupported, TRKDoUnsupported,
    TRKDoFlushCache, TRKDoSetOption, TRKDoContinue, TRKDoStep, TRKDoStop,
    TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported, TRKDoUnsupported,
    NULL, NULL
};

/* MaybeDispatchTableSize: .bss:0x8026D268, size 0x8. Only the first word
 * (.size, set to 0x20 by TRKInitializeDispatcher) is ever read or written by
 * landed code; the second word's purpose is unknown but is included to match
 * the dtk-claimed 8-byte object size. */
typedef struct {
    u32 size;
    u32 unk4;
} MaybeDispatchTableInfo;

MaybeDispatchTableInfo MaybeDispatchTableSize;

DSError TRKInitializeDispatcher(void) {
    MaybeDispatchTableSize.size = 0x20;
    return DS_NoError;
}

/**
 * @note Address: 0x800F1DB0
 * @note Size: 0x84
 *
 * Real logic 100%. Two real, known-class gaps remain once integrated into
 * the full project build (bigger than the 1-instruction gap found in an
 * isolated single-file test - the aggregate .sbss size across the WHOLE
 * link changes MWCC's small-data eligibility threshold for
 * MaybeDispatchTableSize):
 * 1. Retail addresses MaybeDispatchTableSize (real .bss) via far lis/addi
 *    (2 instrs) here in the full build; our compile places it in .sbss and
 *    uses 1-instr @sda21 addressing - same small-vs-far addressing
 *    threshold class of gap as TRK_mainError/lc_base/gTRKInputPendingPtr/
 *    gTRKBigEndian elsewhere in this project, not chased further.
 * 2. One extra `clrlwi r3,r4,24` mask retail emits before the bounds
 *    compare that MWCC optimizes away here (cmd is already a clean u8 by
 *    the time it's compared, so the mask is provably redundant) - tried an
 *    explicit (u32) cast and an `& 0xFF` mask, both got optimized away
 *    identically by MWCC. Permuter ran 450+ iterations without finding a
 *    zero-score candidate (plateaued, not converging).
 * Everything else, including the .data table bytes, is correct.
 */
DSError TRKDispatchMessage(MessageBuffer *msg) {
    u8 cmd;
    DSError err;

    err = DS_DispatchError;
    TRKSetBufferPosition(msg, 0);
    TRKReadBuffer1_ui8(msg, &cmd);
    if (cmd < MaybeDispatchTableSize.size) {
        err = lbl_8025A448[cmd](msg);
    }
    return err;
}
