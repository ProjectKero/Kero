#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>

/*
 * Kero's TRKDispatchMessage does NOT match pikmin2's literal switch-statement
 * source (see pikmin2/src/Dolphin/TRK_MINNOW_DOLPHIN/dispatch.c). Instead the
 * command byte indexes directly into a 32-entry function-pointer jump table
 * (MaybeDispatchTable, .data:0x8025A448) whose valid length is stored in a
 * separate runtime-initialized global (MaybeDispatchTableSize, .bss:0x8026D268)
 * that TRKInitializeDispatcher sets to 0x20 (32).
 *
 * Extracted ground truth (build/orig_main.dol @ 0x8025A448, 34 words = 0x88
 * bytes, matching the dtk-claimed object size): 15 of the 32 meaningful slots
 * point to distinct real handler functions, the other 17 (16 "default" slots
 * plus command 0) point to the same fallback handler fn_800F4528, and the
 * trailing 2 words (indices 32-33, outside the valid 0x20 range) are zero
 * padding included in the object's claimed byte range but never read.
 *
 * None of the 16 distinct handler sizes closely match pikmin2's real
 * TRKDo*() handler sizes, so Kero's build genuinely diverges from pikmin2's
 * dispatch/command-numbering scheme here - the handlers stay under their
 * fn_ placeholder names (not yet independently decompiled/identified).
 */

typedef DSError (*MaybeTRKDispatchFunc)(MessageBuffer *msg);

/* TRKSetBufferPosition: already landed for real in msgbuf.c
 * (DSError TRKSetBufferPosition(MessageBuffer* msg, u32 pos)) - called here
 * with pos=0, i.e. rewinds the message buffer before reading, matching
 * pikmin2's TRKSetBufferPosition(msg, 0) at the top of TRKDispatchMessage. */
extern DSError TRKSetBufferPosition(MessageBuffer *msg, u32 pos);

/* TRKReadBuffer1_ui8: real name already used (extern-only) in serpoll.c;
 * reads exactly 1 byte from msg's buffer at the current position into *out
 * and advances msg->position. Not yet independently landed itself. */
extern DSError TRKReadBuffer1_ui8(MessageBuffer *msg, u8 *out);

/* command 0 and every other unassigned table slot: sends a standard ACK with
 * reply byte 0x10 (not pikmin2's silent TRKDoUnsupported no-op - Kero's
 * default handler still replies over the wire, just with an "unsupported"
 * code). Behaviorally confirmed via disasm this session (see below). */
extern DSError fn_800F4528(MessageBuffer *msg);

/* MaybeTRKDoConnect (command 1, matches pikmin2's DSMSG_Connect=0x1):
 * behaviorally confirmed this session - writes MaybeIsTRKConnected
 * = 1, then sends a standard ACK with reply byte 0x00 (DS_NoError), exactly
 * matching pikmin2's `IsTRKConnected = TRUE; return TRKStandardACK(buffer,
 * 0x80, DSREPLY_NoError);`. Not yet independently landed. */
extern DSError fn_800F446C(MessageBuffer *msg);

/* MaybeTRKDoDisconnect (command 2, matches pikmin2's DSMSG_Disconnect=0x2):
 * behaviorally confirmed this session - writes MaybeIsTRKConnected
 * = 0, sends a standard ACK (reply byte 0x00), then on success calls
 * TRKConstructEvent(&stackEvent, 1) (formerly fn_800F09CC, now landed and
 * confirmed - no Maybe prefix, see TRK_MINNOW_DOLPHIN/nubevent.h) followed
 * by TRKPostEvent(&stackEvent) (TRKPostEvent = .text:0x800F09E4, already
 * landed in nubevent.c) - an exact match for pikmin2's `IsTRKConnected =
 * FALSE; TRKStandardACK(...); TRKConstructEvent(&event, 1);
 * TRKPostEvent(&event);`. This function itself (fn_800F4388) is not yet
 * independently landed. */
extern DSError fn_800F4388(MessageBuffer *msg);

/* MaybeTRKDoReset (command 3, matches pikmin2's DSMSG_Reset=0x3): sends a
 * standard ACK (reply byte 0x00) then calls fn_800053E0, which inspects a
 * GameCube reset-switch-style state word (compares against 0x44/0x4044 and
 * a second flags word) rather than doing a tight vector-table copy loop -
 * consistent with pikmin2's `TRKStandardACK(...); __TRK_reset();` and NOT
 * with TRKDoOverride's `__TRK_copy_vectors()`. Not yet independently landed. */
extern DSError fn_800F42D0(MessageBuffer *msg);

extern DSError fn_800F3FF8(MessageBuffer *msg); /* command 4; pikmin2's DSMSG_Versions=0x4 is an 8-byte no-op but this handler is 0x2D8 bytes - real divergence, not yet identified */
extern DSError fn_800F3DC8(MessageBuffer *msg); /* command 5; pikmin2's DSMSG_SupportMask=0x5 is an 8-byte no-op but this handler is 0x230 bytes - real divergence, not yet identified */
extern DSError fn_800F3A30(MessageBuffer *msg); /* command 6; not yet identified */
extern DSError fn_800F3620(MessageBuffer *msg); /* command 16 (0x10); not yet identified */
extern DSError fn_800F3200(MessageBuffer *msg); /* command 17 (0x11); not yet identified */
extern DSError fn_800F2E34(MessageBuffer *msg); /* command 18 (0x12); not yet identified */
extern DSError fn_800F2A6C(MessageBuffer *msg); /* command 19 (0x13); not yet identified */
extern DSError fn_800F2774(MessageBuffer *msg); /* command 22 (0x16); not yet identified */
extern DSError fn_800F1E4C(MessageBuffer *msg); /* command 23 (0x17); not yet identified */
extern DSError fn_800F2620(MessageBuffer *msg); /* command 24 (0x18); not yet identified */
extern DSError fn_800F20F0(MessageBuffer *msg); /* command 25 (0x19); not yet identified */
extern DSError fn_800F1FF0(MessageBuffer *msg); /* command 26 (0x1A); not yet identified */

/* MaybeDispatchTable: .data:0x8025A448, size 0x88 (34 words). Only indices
 * 0..0x1F are ever reachable (bounds-checked against MaybeDispatchTableSize
 * below); the trailing 2 words are unread zero padding included in the
 * dtk-claimed object range. */
MaybeTRKDispatchFunc lbl_8025A448[34] = {
    fn_800F4528, fn_800F446C, fn_800F4388, fn_800F42D0, fn_800F3FF8, fn_800F3DC8, fn_800F3A30,
    fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528,
    fn_800F3620, fn_800F3200, fn_800F2E34, fn_800F2A6C,
    fn_800F4528, fn_800F4528,
    fn_800F2774, fn_800F1E4C, fn_800F2620, fn_800F20F0, fn_800F1FF0,
    fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528, fn_800F4528,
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
