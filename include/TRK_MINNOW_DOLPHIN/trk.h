#ifndef _METROTRK_TRK_H
#define _METROTRK_TRK_H

#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

/* real layout only partially known - the fields below are confirmed via
 * disasm (EnableEXI2Interrupts/TRKInitializeIntDrivenUART/ReserveEXI2Port/
 * UnreserveEXI2Port), the rest is unconfirmed padding. Total size (0x1C)
 * confirmed via symbols.txt - smaller than, and with a different field
 * order than, pikmin2's 10-field/0x28 DBCommTable (this retail build
 * strips the BBA/GDEV/AMC comm backends down to fewer, reordered slots -
 * see dolphin_trk_glue.c's file comment in configure.py). */
typedef struct DBCommTable {
    void (*initialize_func)(void *r5, void (*callback)(s16 chan, void *ctx)); /* 0x0 */
    void (*init_interrupts_func)(void);                                      /* 0x4 */
    void (*poll_func)(void);                                                 /* 0x8 - confirmed via disasm of InitMetroTRKCommTable (DBQueryData/EXI2_Poll) */
    void (*read_func)(void);                                                 /* 0xC - confirmed via disasm of InitMetroTRKCommTable (DBRead/EXI2_ReadN) */
    void (*write_func)(void);                                                /* 0x10 - confirmed via disasm of InitMetroTRKCommTable (DBWrite/EXI2_WriteN) */
    void (*post_stop_func)(void);    /* 0x14 - confirmed real backend is DBOpen/EXI2_Reserve here, despite the field's pikmin2-derived name */
    void (*pre_continue_func)(void); /* 0x18 - confirmed real backend is DBClose/EXI2_Unreserve here, despite the field's pikmin2-derived name */
} DBCommTable;

extern DBCommTable gDBCommTable;

void EnableEXI2Interrupts(void);
DSError TRKInitializeIntDrivenUART(u32, u32, u32, void *r5);
void TRKReleaseBuffer(int idx);
DSError TRKTerminateSerialHandler(void);
DSError TRKInitializeMutex(void *mutex);
DSError TRKAcquireMutex(void *mutex);
DSError TRKReleaseMutex(void *mutex);
void *TRK_memcpy(void *dst, const void *src, u32 n);

/* real SDK type/global, verbatim (projectPiki/pikmin2 include/PowerPC_EABI_Support/MetroTRK/trktypes.h) */
#define TRKMSGBUF_SIZE (0x800 + 0x80)

typedef struct MessageBuffer {
    u32 _00;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[TRKMSGBUF_SIZE];
} MessageBuffer;

extern MessageBuffer gTRKMsgBufs[3];

DSError TRKAppendBuffer(MessageBuffer *msg, const void *data, u32 length);
DSError TRKAppendBuffer1_ui16(MessageBuffer *buffer, u16 data);
DSError TRKAppendBuffer1_ui32(MessageBuffer *buffer, u32 data);
DSError TRKAppendBuffer_ui32(MessageBuffer *buffer, const u32 *data, int count);
DSError TRKAppendBuffer_ui8(MessageBuffer *buffer, const u8 *data, int count);

/* real address 0x800F14AC/size 0x88 confirmed via disasm of
 * TRKTargetAddStopInfo's FPR-dump loop (targimpl_9.c) - real ac-decomp
 * signature (msgbuf.c) takes the 64-bit value directly, not a high/low
 * pair; not yet independently landed (still fn_800F14AC in symbols.txt,
 * sandwiched in the same not-yet-landed msgbuf.c-cluster auto-blob gap as
 * TRKReadBuffer1_ui8/TRKMessageSend/etc - see those bare externs below). */
extern DSError TRKAppendBuffer1_ui64(MessageBuffer *buffer, u64 data);
DSError TRKSetBufferPosition(MessageBuffer *msg, u32 pos);
void TRKResetBuffer(MessageBuffer *msg, u8 keepData);
void *TRKGetBuffer(int idx);
DSError TRKGetFreeBuffer(int *msgID, MessageBuffer **outMsg);
DSError TRKInitializeMessageBuffers(void);
DSError TRKInitializeDispatcher(void);
void TRK_board_display(char *msg);
DSError TRKTerminateNub(void);
void TRKNubWelcome(void);

/* real layout per the reference decomps' MetroTRK/trktypes.h, except
 * receiveState - confirmed via Kero's own disasm of TRKInitializeSerialHandler
 * (single-byte store to offset 0x8, not a 4-byte enum store) to be a u8 here,
 * same real-vs-reference divergence pattern as TRKEvent.eventType
 * (see nubevent.h). isEscape confirmed still a 4-byte BOOL (word store to 0xC). */
typedef struct TRKFramingState {
    MessageBufferID msgBufID; /* 0x0 */
    MessageBuffer *buffer;    /* 0x4 */
    u8 receiveState;          /* 0x8 */
    BOOL isEscape;             /* 0xC */
    u8 fcsType;                /* 0x10 */
} TRKFramingState;

void TRKProcessInput(int bufferIdx);
DSError TRKInitializeSerialHandler(void);
void TRKGetInput(void);

/* real struct per the reference decomps' MetroTRK/trktypes.h (size 0xA4) -
 * only the fields confirmed via Kero's own disasm are named; the rest is
 * padding. */
typedef struct TRKState {
    u32 gpr[32]; /* 0x00 - confirmed via disasm of TRKInterruptHandlerEnableInterrupts */
    u32 lr;      /* 0x80 */
    u32 ctr;     /* 0x84 */
    u32 xer;     /* 0x88 */
    u32 msr;     /* 0x8C */
    u32 dar;     /* 0x90 */
    u32 dsisr;   /* 0x94 */
    BOOL isStopped;        /* 0x98 */
    /* real pikmin2 header declares this BOOL (4 bytes, matching a real word
     * read confirmed via disasm of TRKPostInterruptEvent), even though the
     * only writers (TRKSwapAndGo/TRKInterruptHandler) use single-byte `stb`
     * stores - safe since the upper 3 bytes are never otherwise touched and
     * gTRKState starts zeroed (.bss). */
    BOOL inputActivated;   /* 0x9C */
    void *inputPendingPtr; /* 0xA0 */
} TRKState;

/* left extern (not claimed via splits.txt) - claiming its .bss range
 * created a real link-order cycle with the interleaved
 * TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c / mpc_7xx_603e.c splits; same
 * safe fallback as __piReg/__cpReg elsewhere. */
extern TRKState gTRKState;

BOOL TRKTargetStopped(void);
void TRKTargetSetStopped(u32 stopped);
void TRKTargetSetInputPendingPtr(void *ptr);
DSError TRKTargetInterrupt(TRKEvent *event);
DSError TRKTargetSupportRequest(void);
DSError TRKTargetContinue(void);
DSError TRKDispatchMessage(MessageBuffer *msg);
void TRKNubMainLoop(void);

extern void *gTRKInputPendingPtr;

/* Real SDK struct - every field independently verified via
 * TRK_MINNOW_DOLPHIN/Portable/targimpl_7.c and targimpl_9.c, both
 * Object(Matching)/TRUE 100% against ac-decomp's real targimpl.c source
 * (NOT pikmin2 - per kero_pikmin2_sdk_match, TRK_MINNOW_DOLPHIN matches
 * ac-decomp, not pikmin2). */
typedef struct TRKStepStatus {
    BOOL active;    /* 0x0 */
    u8 type;        /* 0x4 - real storage is a single byte (confirmed via
                     * disasm: `lbz`, not `lwz`), despite pikmin2's literal
                     * source declaring it as the 4-byte DSStepOptions enum -
                     * DSSTEP_* values (0/1/0x10/0x11) all fit in a byte. */
    u8 pad5[3];     /* 0x5 */
    u32 count;      /* 0x8 */
    u32 rangeStart; /* 0xC */
    u32 rangeEnd;   /* 0x10 */
} TRKStepStatus;

extern TRKStepStatus gTRKStepStatus;
extern DSError TRKDoNotifyStopped(MessageCommandID cmd);

/* callees of TRKDoNotifyStopped, real addresses confirmed via disasm
 * (0x800F4B04/0x800F5A84/0x800F5B30). TRKTargetAddExceptionInfo (see
 * targimpl_9.c) and TRKTargetAddStopInfo (see targimpl_9.c, appended
 * right after it - exactly contiguous in retail) are both independently
 * landed now; TRKRequestSend remains a bare extern, still not
 * independently landed (placeholder name for tools/elfutil.py rename). */
extern DSError TRKRequestSend(MessageBuffer *msgBuf, int *bufferId, u32 p1, u32 p2, int p3);
DSError TRKTargetAddExceptionInfo(MessageBuffer *buffer);
DSError TRKTargetAddStopInfo(MessageBuffer *buffer);

u32 TRKTargetTranslate(u32 val);
DSError TRKValidMemory32(const void *addr, u32 length, ValidMemoryOptions readWriteable);
DSError TRKTargetAccessMemory(void *data, u32 start, u32 *length, MemoryAccessOptions accessOptions, BOOL read);
void TRK_flush_cache(u32 param_1, int param_2);
void TRK_ppc_memcpy(register void *dest, register const void *src, register int n, register u32 param_4, register u32 param_5);

/* Reads exactly 1 byte from msg's buffer at the current position into
 * *out and advances msg->position. Not yet independently landed (still
 * a bare extern at both real callers, dispatch.c/serpoll.c). */
DSError TRKReadBuffer1_ui8(MessageBuffer *msg, u8 *out);

/* Real msgbuf.c-cluster accessors, all confirmed via direct disasm of
 * msghndlr.c's TRKDo* handlers this session (0x800F0D50-0x800F1958, the
 * unclaimed gap between nubinit.c and msgbuf.c) - none independently
 * landed yet (same "confirmed real name/address, bare extern" status as
 * TRKReadBuffer1_ui8 above), all real, non-inlined cross-TU calls. */
DSError TRKMessageSend(MessageBuffer *msg);
DSError TRKReadBuffer(MessageBuffer *msg, void *data, u32 length);
DSError TRKReadBuffer1_ui16(MessageBuffer *msg, u16 *out);
DSError TRKReadBuffer1_ui32(MessageBuffer *msg, u32 *out);
DSError TRKReadBuffer1_ui64(MessageBuffer *msg, u64 *data);
DSError TRKReadBuffer_ui32(MessageBuffer *msg, u32 *data, u32 count);
DSError TRKReadBuffer_ui8(MessageBuffer *msg, u8 *data, u32 count);
DSError TRKAppendBuffer(MessageBuffer *msg, const void *data, u32 length);
DSError TRKAppendBuffer1_ui16(MessageBuffer *msg, u16 data);

/* real SDK function, verbatim (ac-decomp/pikmin2's own trk.h) - `static
 * inline`, matching Kero's own confirmed-via-disasm behavior: every real
 * caller (msghndlr.c's TRKDoUnsupported/TRKDoConnect/TRKDoDisconnect/
 * TRKDoReset/etc, and TRKStandardACK itself) fully inlines this rather
 * than emitting a `bl` - there is no standalone TRKAppendBuffer1_ui8
 * symbol anywhere in retail. */
static inline DSError TRKAppendBuffer1_ui8(MessageBuffer *msg, u8 data) {
    if (msg->position >= TRKMSGBUF_SIZE) {
        return DS_MessageBufferOverflow;
    }
    msg->data[msg->position++] = data;
    msg->length++;
    return DS_NoError;
}

/* real SDK global, verbatim (ac-decomp/pikmin2's own trk.h) - drives the
 * byte-swap direction in TRKAppendBuffer1_ui16/32/64 and
 * TRKReadBuffer1_ui16/32/64 (see msgbuf.c-cluster accessors above);
 * confirmed real via disasm of TRK_MINNOW_DOLPHIN/Portable/
 * InitTRKTargetInfo.c's TRKTargetCPUType (stored directly into the real
 * DSCPUType.bigEndian reply field). */
extern BOOL gTRKBigEndian;

/* MaybeIsTRKConnected: .bss:0x8026D270 - real IsTRKConnected flag (see
 * game/SetTrkDispatchWord.c's Maybe{Get,Set}TrkDispatchWord, and
 * msghndlr.c's TRKDoConnect/TRKDoDisconnect which both write it directly
 * inline rather than through those wrapper calls). */
extern s32 MaybeIsTRKConnected;

/* Real TRKTarget* message-handler support functions, all confirmed via
 * disasm this session as the real (former fn_/Maybe-guess) callees of
 * msghndlr.c's TRKDo* handlers - see each one's own file comment. */
DSError TRKTargetVersions(DSVersions *versions);
DSError TRKTargetSupportMask(u8 *mask);
DSError TRKTargetCPUType(DSCPUType *cpuType);
/* first/last are real u32 here (not u16, despite their sole real caller -
 * msghndlr.c's TRKDoReadRegisters/TRKDoWriteRegisters - only ever holding
 * u16 locals) - confirmed via disasm of TRKTargetAccessDefault/FP/
 * Extended1: retail compares/uses the raw incoming register directly, no
 * `clrlwi` mask, which a u16 parameter here would have cost. */
DSError TRKTargetAccessDefault(u32 first, u32 last, MessageBuffer *msg, u32 *length, BOOL read);
DSError TRKTargetAccessFP(u32 first, u32 last, MessageBuffer *msg, u32 *length, BOOL read);
DSError TRKTargetAccessExtended1(u32 first, u32 last, MessageBuffer *msg, u32 *length, BOOL read);
DSError TRKTargetAccessExtended2(u32 first, u32 last, MessageBuffer *msg, u32 *length, BOOL read);
DSError TRKTargetFlushCache(u8 options, void *start, void *end);
DSError TRKTargetStop(void);
u32 TRKTargetGetPC(void);
DSError TRKTargetSingleStep(u32 count, BOOL isOver);
DSError TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, BOOL isOver);
void SetUseSerialIO(u8 value);
u8 GetUseSerialIO(void);

/* TRKStandardACK: real standalone function (0x800F45D8, immediately after
 * TRKDoUnsupported in msghndlr.c) - unlike TRKMessageIntoReply/TRKSendACK
 * (both fully inlined at every real call site, no standalone symbol
 * exists for either in retail), this one keeps a real compiled body,
 * matching ac-decomp's own non-static TRKStandardACK. */
DSError TRKStandardACK(MessageBuffer *msg, MessageCommandID commandID, DSReplyError replyError);

/* Real ASM bodies (src/TRK_MINNOW_DOLPHIN/Portable/mpc_7xx_603e.c /
 * targimpl_2.c) - declared here since 2+ callers used to hand-copy their
 * own separate extern for each. */
void TRKSaveExtended1Block(void);
u32 __TRK_get_MSR(void);
void __TRK_set_MSR(register u32 v);
void TRKPostInterruptEvent(void);
void TRKRestoreExtended1Block(void);
void TRKUARTInterruptHandler(void);

/* real SDK's own dedicated memset, distinct from libc memset (both real,
 * separate addresses). TRK_fill_mem is not yet independently landed
 * (still m2c-guessed, no confirmed Kero address). */
void *TRK_memset(void *dst, int val, u32 n);
void TRK_fill_mem(void *dst, int val, u32 n);

void usr_put_initialize(void);
BOOL usr_puts_serial(const char *str);

/* Real body (src/TRK_MINNOW_DOLPHIN/Portable/mpc_7xx_603e.c) returns a
 * constant 0x54 - real signature confirmed via ac-decomp's own trk.h. */
u8 TRKTargetCPUMinorType(void);

s32 TRKTestForPacket(void);

/* real address 0x800F45D8 confirmed via disasm of TRKTestForPacket's
 * callees, but not yet independently landed - real name from ac-decomp's
 * own trk.h prototype. */
DSError TRKStandardACK(MessageBuffer *buffer, MessageCommandID commandID, DSReplyError replyError);

/**
 * Real address 0x800F700C, size 0xF0 - landed 2026-09-04 against
 * ac-decomp's real source (dolphin_trk_glue.c). Confirmed via disasm to
 * fully inline away its own real callees TRKPollUART/TRKReadUARTN (both
 * themselves trivial 1-line wrappers around gDBCommTable.poll_func()/
 * read_func() - neither has a standalone symbol in EITHER this build or
 * ac-decomp's own GAFE01_00 reference build, confirmed via that build's
 * own symbols.txt, so there is no "un-inlined" real body to port
 * separately). See dolphin_trk_glue_2.c (appended, exactly contiguous)
 * for the full writeup and the file-local gWritePos/gReadPos/gReadCount/
 * gReadBuf/gWriteBuf globals this whole tiny UART-polling cluster uses -
 * real ac-decomp globals, defined directly in dolphin_trk_glue_2.c itself
 * (carved out of game/PersistentGameStateHead.c's unified .bss blob, see
 * that file's own comment for why) rather than declared here, since retail's
 * real compiled code shares ONE base-address computation across all 3
 * scalar fields - only possible when they're visible same-TU, not a
 * cross-file extern.
 */
UARTError TRKReadUARTPoll(u8 *arg0);

/* Real siblings of TRKReadUARTPoll, address-contiguous right after it in
 * both this build and ac-decomp's reference (0x800F70FC/0x800F7124) -
 * landed alongside it, see dolphin_trk_glue_2.c. */
UARTError WriteUART1(u8 data);
UARTError WriteUARTFlush(void);

void TRKEXICallBack(s16 chan, OSContext *ctx);
void TRKExceptionHandler(u16 r3);
DSError TRKInitializeNub(void);
void TRKInterruptHandler(void);
void TRKInterruptHandlerEnableInterrupts(void);
void TRKLoadContext(OSContext *ctx, u32 r4);
void TRKSwapAndGo(void);
DSError TRK_main(void);
int InitMetroTRKCommTable(int hwId);
void ReserveEXI2Port(void);
void UnreserveEXI2Port(void);

/* Real names/shapes confirmed 2026-09-10 via ac-decomp's own
 * TRK_MINNOW_DOLPHIN/targsupp.s (identical `twui r0, 0x0`/`blr`
 * unconditional-trap bodies, same 4-symbol source order) - this
 * target's own compiled bodies are ALSO a bare `twi 31, r0, 0`/`blr`
 * (an "unimplemented on this SDK build" stub family), matching byte-
 * for-byte. TRKAccessFile's own real prototype is independently
 * confirmed via ac-decomp's own trk.h. TRKCloseFile's own real caller
 * (game/MSL/CloseConsole.c's __close_console) genuinely sets up 2 live
 * registers (r3=DSMSG_CloseFile, r4=handle) before this exact `bl`, so
 * that's this call site's own confirmed real shape - the trap body
 * itself never reads either. TRKOpenFile/TRKPositionFile have NO
 * confirmed C-level caller in either codebase (raw .s symbol only),
 * so kept as plain void(void) - accurate to what's actually confirmed
 * (their own bodies read nothing), not an asserted-but-unverified
 * argument count. */
u32 TRKAccessFile(u32 cmd, u32 handle, u32 *count, u8 *buffer);
void TRKOpenFile(void);
u32 TRKCloseFile(MessageCommandID cmd, u32 handle);
void TRKPositionFile(void);

/* NOP-filled initializer data for the JIT trampoline buffers built by
 * TRKPPCAccessSPR/TRKPPCAccessPairedSingleRegister/TRKPPCAccessFPRegister.
 * Retail's single targimpl.c pooled each initializer once; our split
 * targimpl_N.c files copy from these instead of emitting duplicates. */
typedef struct TRKInstrBuffer {
    u32 words[10];
} TRKInstrBuffer;

extern TRKInstrBuffer lbl_80163928; /* TRKPPCAccessSPR */
extern TRKInstrBuffer lbl_80163950; /* TRKPPCAccessPairedSingleRegister */
extern TRKInstrBuffer lbl_80163978; /* TRKPPCAccessFPRegister */

#endif
