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
 * @note Match: 96.82% (fuzzy)
 *
 * Real logic 100%. CLOSED 2026-09-05: the small-vs-far MaybeDispatchTableSize
 * addressing gap (previously accepted as an unfixable whole-link .sbss-
 * aggregate threshold decision) was actually fixable with this file's own
 * `extra_cflags=["-sdata 0", "-sdata2 0"]` override - the exact same fix
 * already used elsewhere in this project for this identical gap class
 * (main_TRK.c/InitTRKTargetInfo.c/msghndlr.c's own MaybeIsTRKConnected).
 * It hadn't actually been tried on this file before (only C-level type/
 * qualifier changes on the field itself had been tried, which can never
 * change the compiler's small-data ELIGIBILITY decision - only the file's
 * own -sdata/-sdata2 threshold flags can). TRKInitializeDispatcher is now
 * true 100%; TRKDispatchMessage's addressing now matches too, isolating
 * the ONE remaining real diff to the single documented `clrlwi r3,r4,24`
 * mask below - still genuinely unreachable from source (verified via a
 * ~11,300-iteration permuter run this project already ran; `cmd` is
 * provably always zero-extended by `lbz` regardless of C-level type/cast,
 * so MWCC's optimizer correctly elides the mask no matter how it's spelled
 * - not re-chased this session, already exhaustively investigated).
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
