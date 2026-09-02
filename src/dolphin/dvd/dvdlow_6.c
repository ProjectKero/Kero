#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

#include <dolphin/hw_regs.h>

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
/* DVDLowSeek - real SDK name, confirmed via ac-decomp's own real source
 * (exact size 0x94 match, exact call-site pattern match: `DVDLowSeek(cmd[n]
 * .offset, cmd[n].callback)`). Real declaration now in dolphin/dvd/dvdlow.h. */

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
 * 89% instruction match (20/185 mismatched, up from 28/187). Logic/field-
 * offsets/branch-targets/callees confirmed 100% against pikmin2's
 * __DVDInterruptHandler via m2c. The DI_COVER_STATUS addressing gap is now
 * CLOSED: writing the two branches' first `__DIRegs[DI_COVER_STATUS]` read
 * as `*(p += DI_COVER_STATUS)` through a local `vu32 *p = __DIRegs;`
 * makes MWCC emit the same `lwzu`-then-0-offset addressing retail uses in
 * both branches, confirmed byte-identical in that section via
 * raw_bytes_match. NOT a claim this is retail's literal source - the more
 * natural `vu32 *p = &__DIRegs[DI_COVER_STATUS];` compiles to the SAME
 * lwzu in the first branch but a real register swap (r4/r5) in the
 * second, actually regressing to 25/185; the `+=` form is kept purely
 * because it measures closer, same as other "matched the bytes, not the
 * expression" gaps in this project. Remaining gap: ProcessNextCommand's
 * TRUE/FALSE result is computed as an explicit flag checked once at the
 * join point in retail rather than returning directly from each dispatch
 * case - reproducing that exact shape was attempted before the addressing
 * fix above and made things worse (see kero_undecompiled_leads memory);
 * not re-attempted since.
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
        vu32 *p = __DIRegs;
        reg = *(p += DI_COVER_STATUS);
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (ResetCoverCallback) {
                ResetCoverCallback(4);
            }
            ResetCoverCallback = NULL;
        }
        *p = *p;
    } else if (WaitingCoverClose) {
        vu32 *p = __DIRegs;
        reg = *(p += DI_COVER_STATUS);
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            cause |= 4;
        }
        *p = intr | mask;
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
            DVDLowSeek(cmdList[n].offset, cmdList[n].callback);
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
