#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* DI (DVD interface) hardware registers - real SDK layout, verified against
 * projectPiki/pikmin2 include/Dolphin/hw_regs.h (exact SDK build match, see
 * kero_pikmin2_sdk_match memory). Declared locally as in src/dolphin/vi/vi.c's
 * __VIRegs, since Kero has no shared hw_regs.h yet. */
#define __DIRegs ((vu32*)0xCC006000)
#define DI_STATUS 0
#define DI_COVER_STATUS 1

/* Low-level DVD command queue entry (size 0x14) - real SDK layout, verified
 * against pikmin2 src/Dolphin/dvd/dvdlow.c DVDCommand. */
typedef struct DVDCommand {
    /* 0x00 */ s32 cmd;
    /* 0x04 */ void* addr;
    /* 0x08 */ u32 length;
    /* 0x0C */ u32 offset;
    /* 0x10 */ DVDLowCallback callback;
} DVDCommand;

/* Own file rather than combined with dvdlow.c's DVDLowReset - claiming both
 * ranges under one Object() created a cyclic link-order dependency with the
 * auto blobs between them (same class of issue as dvd.c/dvd_2.c's split,
 * see kero_dvd_recovery memory). Only the subset __DVDInterruptHandler
 * touches is declared here (as `extern`, not `static`) since the rest of
 * dvdlow.c (DVDLowRead/DVDLowSeek/DVDLowReadDiskID/etc.) isn't landed in
 * this file yet - real names/addresses confirmed via projectPiki/pikmin2's
 * dvdlow.c (exact SDK build match) cross-referenced against
 * config/GKREB2/symbols.txt. */
extern DVDCommand CommandList[3];
/* Prev/Curr (DVDBuffer, real SDK type) sit right after CommandList in bss
 * (0x8026AD28/0x8026AD34) but have no independent relocation in the real
 * binary - the retail compile addresses them purely as
 * CommandList-plus-constant-offset through one base register, so they're
 * accessed the same way here rather than as separate extern globals (which
 * would make MWCC compute two independent symbol addresses and produce
 * extra instructions - confirmed via diff_symbol). */
#define Prev(base) (*(DVDBuffer*)((u8*)(base) + 0xB8))
#define Curr(base) (*(DVDBuffer*)((u8*)(base) + 0xC4))
extern volatile BOOL StopAtNextInt;
extern DVDLowCallback Callback;
extern DVDLowCallback ResetCoverCallback;
extern volatile OSTime LastResetEnd;
extern vu32 ResetOccurred;
extern volatile BOOL WaitingCoverClose;
extern BOOL Breaking;
extern volatile OSTime LastReadFinished;
extern BOOL LastCommandWasRead;
extern vu32 NextCommandNumber;
/* single write only (`= FALSE`) - matches pikmin2's `FirstRead = FALSE;`
 * here, but not independently confirmed as FirstRead since this .sdata
 * slot's neighbors don't obviously match pikmin2's dvdlow.c declaration
 * order (see kero_undecompiled_leads memory). */
extern BOOL lbl_8029BE38;

/* ProcessNextCommand()'s two dispatch targets - real address confirmed
 * (Read()/DVDLowSeek() call sites), not yet independently landed/named. */
extern void fn_800D743C(void* addr, u32 length, u32 offset, DVDLowCallback callback);
extern void fn_800D7864(u32 offset, DVDLowCallback callback);

/**
 * @note Address: 0x800D7068
 * @note Size: 0x2E0
 *
 * Real Dolphin SDK DI interrupt handler - verbatim structural match to
 * projectPiki/pikmin2 src/Dolphin/dvd/dvdlow.c __DVDInterruptHandler
 * (exact SDK build match, see kero_pikmin2_sdk_match memory). Registered via
 * __OSSetInterruptHandler(21, __DVDInterruptHandler) in DVDInit (dvd.c).
 * ProcessNextCommand() is inlined here exactly as it is in pikmin2's own
 * retail build (its @note Address there is N/A - always inlined into its
 * one caller, this function).
 *
 * 85% instruction match (28/187 mismatched). Logic/field-offsets/branch
 * targets/callees confirmed 100% against pikmin2's __DVDInterruptHandler via
 * m2c. Remaining gap: real binary keeps the DI_COVER_STATUS register base
 * resident (lwzu-based addressing) across both cause-branches, and computes
 * ProcessNextCommand's TRUE/FALSE result as an explicit flag checked once
 * at the join point rather than returning directly from each dispatch case
 * - both confirmed-real -O4 scheduling choices, reproducing them exactly
 * was attempted (see kero_undecompiled_leads memory) but made things worse,
 * not better, so left as direct returns instead.
 */
void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext* context)
{
    OSContext exceptionContext;
    DVDCommand* cmdList = CommandList;
    u32 cause = 0;
    u32 reg;
    u32 intr;
    u32 mask;
    DVDLowCallback cb;

    if (LastCommandWasRead) {
        LastReadFinished = __OSGetSystemTime();
        lbl_8029BE38 = FALSE;
        Prev(cmdList).addr = Curr(cmdList).addr;
        Prev(cmdList).length = Curr(cmdList).length;
        Prev(cmdList).offset = Curr(cmdList).offset;
        if (StopAtNextInt == TRUE) {
            cause |= 8;
        }
    }

    LastCommandWasRead = FALSE;
    StopAtNextInt = FALSE;
    reg = __DIRegs[DI_STATUS];
    mask = reg & 0x2a;
    intr = (reg & 0x54) & (mask << 1);

    if (intr & 0x40) {
        cause |= 8;
    }
    if (intr & 0x10) {
        cause |= 1;
    }
    if (intr & 4) {
        cause |= 2;
    }

    if (cause) {
        ResetOccurred = FALSE;
        /* AlarmForTimeout accessed via cmdList+0x68 rather than its own
         * symbol - same real-binary pattern as Prev/Curr above (confirmed
         * via diff_symbol: retail computes this address relative to the
         * already-resident CommandList base register, not a fresh
         * AlarmForTimeout relocation). */
        OSCancelAlarm((OSAlarm*)((u8*)cmdList + 0x68));
    }

    __DIRegs[DI_STATUS] = intr | mask;

    if (ResetOccurred && (__OSGetSystemTime() - LastResetEnd) < OSMillisecondsToTicks(200)) {
        reg = __DIRegs[DI_COVER_STATUS];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (ResetCoverCallback) {
                ResetCoverCallback(4);
            }
            ResetCoverCallback = NULL;
        }
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
    } else if (WaitingCoverClose) {
        reg = __DIRegs[DI_COVER_STATUS];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            cause |= 4;
        }
        __DIRegs[DI_COVER_STATUS] = intr | mask;
        WaitingCoverClose = FALSE;
    } else {
        __DIRegs[DI_COVER_STATUS] = 0;
    }

    if ((cause & 8) && !Breaking) {
        cause &= ~8;
    }

    if (cause & 1) {
        /* ProcessNextCommand(), hand-inlined exactly as pikmin2's own
         * retail build inlines it (@note Address: N/A there). */
        s32 n = NextCommandNumber;
        if (cmdList[n].cmd == 1) {
            NextCommandNumber++;
            fn_800D743C(cmdList[n].addr, cmdList[n].length, cmdList[n].offset, cmdList[n].callback);
            return;
        } else if (cmdList[n].cmd == 2) {
            NextCommandNumber++;
            fn_800D7864(cmdList[n].offset, cmdList[n].callback);
            return;
        }
    } else {
        cmdList[0].cmd = -1;
        NextCommandNumber = 0;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (cause) {
        cb = Callback;
        Callback = NULL;
        if (cb) {
            cb(cause);
        }
        Breaking = FALSE;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
