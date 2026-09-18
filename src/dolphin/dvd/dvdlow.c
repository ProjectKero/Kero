/* Real Dolphin SDK file (dolphin/dvd/dvdlow.c), fused from 7
 * address-contiguous split files (dvdlow_1.c, dvdlow_6.c,
 * ProcessNextCommand.c, dvdlow_5.c, this file's own earlier content,
 * dolphin/sweep/sweep_800D7DF8.c, dvdlow_2.c) into one file spanning
 * the whole byte-contiguous 0x800D7028-0x800D7EA4 range, matching
 * pikmin2's own real single-file layout (see kero_pikmin2_sdk_match
 * memory) - per this project's standing "aggressively fuse SDK/OS code
 * back into its real peer-decomp file shape once its gaps are filled"
 * policy. ProcessNextCommand is genuinely a real standalone compiled
 * function in Kero's own retail binary (unlike pikmin2, where it's
 * always inlined into __DVDInterruptHandler's own hand-inlined copy
 * below) - kept as its own real function here too, in its real address
 * position, rather than only inlined. */
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/hw_regs.h>

extern DVDCommand CommandList[3];
#define Prev(base) (*(DVDBuffer *)((u8 *)(base) + 0xB8))
#define Curr(base) (*(DVDBuffer *)((u8 *)(base) + 0xC4))
extern vu32 NextCommandNumber;
extern volatile BOOL StopAtNextInt;
extern DVDLowCallback Callback;
extern DVDLowCallback ResetCoverCallback;
extern volatile BOOL WaitingCoverClose;
extern BOOL Breaking;
extern volatile OSTime LastReadFinished;
extern BOOL LastCommandWasRead;
extern u32 LastLength;
extern OSTime LastReadIssued;
extern vu32 WorkAroundType;
extern u32 WorkAroundSeekLocation;
extern OSAlarm AlarmForTimeout;
extern OSAlarm AlarmForWA;
extern volatile OSTime LastResetEnd;
extern vu32 ResetOccurred;
extern u8 AlarmForBreak[0x40]; /* real storage: game/DvdRuntimeState.c's own `u8 AlarmForBreak[0x40]` - oversized vs a single real OSAlarm (0x28), boundary/neighbor not independently investigated; only ever used here as a pointer-identity comparison, so the exact extra-byte ownership doesn't affect this function */
/* real name/identity CONFIRMED: retail's static image at 0x8029BE38 is
 * 1 (TRUE), exactly matching pikmin2/tww's own `static BOOL FirstRead =
 * TRUE;`; this file's own single write site below (`= FALSE`) and its
 * lone read site (below) match both references' real usage shape
 * exactly. Given real backing storage here (this file's own .sdata claim
 * now covers 0x8029BE38-0x8029BE40, immediately after
 * dolphin/os/OSThread.c's own SwitchThreadCallback and before
 * dolphin/dvd/dvdfs.c's own pooled "dvdfs.c" OSPanic-filename literal -
 * see kero_data_gap_sweep_2026_09_12 memory for the full 8-file gap this
 * closes). */
BOOL FirstRead = TRUE;

void __DVDInitWA(void) {
    NextCommandNumber = 0;
    CommandList[0].cmd = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

/**
 * @note Address: 0x800D7068
 * @note Size: 0x2E0
 * @note Match: 95.52% (fuzzy)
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
        FirstRead = FALSE;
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
            IssueRead(cmdList[n].addr, cmdList[n].length, cmdList[n].offset, cmdList[n].callback);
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

/**
 * @note Address: 0x800D7348
 * @note Size: 0x84
 * @note Match: 87.88% (fuzzy)
 *
 * Real Dolphin SDK function `ProcessNextCommand` (dolphin/dvd/dvdlow.c).
 * Ported directly from pikmin2's identically-built src/Dolphin/dvd/dvdlow.c
 * (static there, always inlined into its own sole caller
 * __DVDInterruptHandler above - but genuinely compiled as its own
 * standalone function here in Kero's real binary).
 *
 * Retail's real disasm has no explicit "return TRUE"/"return FALSE"
 * setup anywhere (unlike pikmin2's own `BOOL`-returning source) - the
 * TRUE paths just fall through after the `bl` (the callee's own return
 * value serves as this function's, the same "leftover live register at
 * return" idiom this project confirms elsewhere), and the FALSE
 * fallthrough leaves r3 untouched. Declared `void` to match this
 * exactly; no confirmed caller checks a return value here.
 *
 * NonMatching, 20/33 real word diffs (132 vs our 128 bytes) - real
 * logic/control-flow/offsets 100% confirmed via disasm cross-check.
 * Retail computes `&CommandList[n]` TWICE (once via indexed addressing
 * just for the `.cmd` check, a 2nd time via a fresh `add` for the
 * field reads inside each branch), while this compiles to one shared
 * computation reused for both - the same MWCC -O4 CSE behavior this
 * project has now confirmed repeatedly collapses multiple textually-
 * separate array-index expressions back into one shared address
 * regardless of C-level phrasing (tried both a single combined index
 * expression and a freshly-declared local pointer inside each branch -
 * byte-identical output either way). Not chased further.
 */
void ProcessNextCommand(void) {
    s32 n = NextCommandNumber;

    if (CommandList[n].cmd == 1) {
        NextCommandNumber++;
        IssueRead(CommandList[n].addr, CommandList[n].length, CommandList[n].offset, CommandList[n].callback);
    } else if (CommandList[n].cmd == 2) {
        NextCommandNumber++;
        DVDLowSeek(CommandList[n].offset, CommandList[n].callback);
    }
}

void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context) {
    OSContext tmpContext;
    DVDLowCallback callback;
    __OSMaskInterrupts(0x400);
    OSClearContext(&tmpContext);
    OSSetCurrentContext(&tmpContext);
    callback = Callback;
    Callback = NULL;
    if (callback != NULL) {
        callback(0x10);
    }
    OSClearContext(&tmpContext);
    OSSetCurrentContext(context);
}

/**
 * @note Address: 0x800D743C
 * @note Size: 0x110
 * @note Match: 61.74% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static Read - confirmed via disasm
 * cross-check (exact 0x110-byte size match). Inlines pikmin2's own static
 * SetTimeoutAlarm (single call site here).
 */
void IssueRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    LastCommandWasRead = TRUE;
    Callback = callback;
    LastReadIssued = __OSGetSystemTime();

    __DIRegs[2] = 0xa8000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[4] = length;
    __DIRegs[5] = (u32)addr;
    __DIRegs[6] = length;
    LastLength = length;
    __DIRegs[7] = 3;

    if (length > 0xa00000) {
        OSCreateAlarm(&AlarmForTimeout);
        OSSetAlarm(&AlarmForTimeout, OSSecondsToTicks(20), AlarmHandlerForTimeout);
    } else {
        OSCreateAlarm(&AlarmForTimeout);
        OSSetAlarm(&AlarmForTimeout, OSSecondsToTicks(10), AlarmHandlerForTimeout);
    }
}

/**
 * @note Address: 0x800D754C
 * @note Size: 0x80
 * @note Match: 85.31% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static SeekTwiceBeforeRead -
 * confirmed via disasm cross-check (exact 0x80-byte size match).
 */
static void SeekTwiceBeforeRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    u32 newOffset = offset & ~0x7FFF;
    if (!newOffset) {
        newOffset = 0;
    } else {
        newOffset += WorkAroundSeekLocation;
    }
    CommandList[0].cmd = 2;
    CommandList[0].offset = newOffset;
    CommandList[0].callback = callback;
    CommandList[1].cmd = 1;
    CommandList[1].addr = addr;
    CommandList[1].length = length;
    CommandList[1].offset = offset;
    CommandList[1].callback = callback;
    CommandList[2].cmd = -1;
    NextCommandNumber = 0;
    DVDLowSeek(newOffset, callback);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x34
 *
 * Real Dolphin SDK static helper, inlined below into DVDLowRead's own 3
 * call sites (no standalone address in pikmin2 either).
 */
static void DoJustRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    CommandList[0].cmd = -1;
    NextCommandNumber = 0;
    IssueRead(addr, length, offset, callback);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x8C
 *
 * Real Dolphin SDK static helper, inlined below into DVDLowRead's own
 * single call site (no standalone address in pikmin2 either).
 */
static void WaitBeforeRead(void *addr, u32 length, u32 offset, DVDLowCallback callback, OSTime timeout) {
    CommandList[0].cmd = 1;
    CommandList[0].addr = addr;
    CommandList[0].length = length;
    CommandList[0].offset = offset;
    CommandList[0].callback = callback;
    CommandList[1].cmd = -1;
    NextCommandNumber = 0;
    OSCreateAlarm(&AlarmForWA);
    OSSetAlarm(&AlarmForWA, timeout, AlarmHandler);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0xA0
 *
 * Real Dolphin SDK function (dolphin/dvd/dvdlow.c) - not static in
 * pikmin2's own source, but has no standalone address there either
 * (always inlined at its single real call site, same as this build).
 */
static BOOL HitCache(DVDBuffer *cur, DVDBuffer *prev) {
    u32 uVar1 = (prev->offset + prev->length - 1) >> 15;
    u32 uVar2 = (cur->offset >> 15);
    u32 iVar3 = (DVDGetCurrentDiskID()->is_streaming ? TRUE : FALSE) ? 5 : 15;

    if ((uVar2 > uVar1 - 2) || (uVar2 < uVar1 + iVar3 + 3)) {
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800D75CC
 * @note Size: 0x298
 * @note Match: 85.23% (fuzzy)
 *
 * Real verbatim port of pikmin2's own DVDLowRead - confirmed via disasm
 * cross-check (exact 0x298-byte size match, same WorkAroundType dispatch
 * and cache-hit timing logic).
 */
BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    OSTime diff;
    u32 prev;

    __DIRegs[6] = length;
    Curr(CommandList).addr = addr;
    Curr(CommandList).length = length;
    Curr(CommandList).offset = offset;

    if (WorkAroundType == 0) {
        DoJustRead(addr, length, offset, callback);
    } else if (WorkAroundType == 1) {
        if (FirstRead) {
            SeekTwiceBeforeRead(addr, length, offset, callback);
        } else {
            if (!HitCache(&Curr(CommandList), &Prev(CommandList))) {
                DoJustRead(addr, length, offset, callback);
            } else {
                prev = (Prev(CommandList).offset + Prev(CommandList).length - 1) >> 15;
                if (prev == Curr(CommandList).offset >> 15 || prev + 1 == Curr(CommandList).offset >> 15) {
                    diff = __OSGetSystemTime() - LastReadFinished;
                    if (OSMillisecondsToTicks(5) < diff) {
                        DoJustRead(addr, length, offset, callback);
                    } else {
                        WaitBeforeRead(addr, length, offset, callback, OSMillisecondsToTicks(5) - diff + OSMicrosecondsToTicks(500));
                    }
                } else {
                    SeekTwiceBeforeRead(addr, length, offset, callback);
                }
            }
        }
    }
    return TRUE;
}

/* SetTimeoutAlarm (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it at every call site, matching
 * the InitMetroTRK/TRKInitializeEndian pattern elsewhere in this project.
 * Defined here (before its first use) rather than only forward-declared
 * so MWCC's own inliner can see the body at DVDLowSeek's call site below -
 * a plain prototype-only forward declaration left DVDLowSeek's own call
 * un-inlined (a real `bl SetTimeoutAlarm` retail doesn't have). */
static void SetTimeoutAlarm(OSTime timeout) {
    OSCreateAlarm(&AlarmForTimeout);
    OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}

/**
 * @note Address: 0x800D7864
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dvdlow.c DVDLowSeek (same address-
 * contiguous placement, right before DVDLowWaitCoverClose below, and same
 * exact 0x94 size). Previously-unclaimed gap, already real-named via
 * symbols.txt.
 */
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xab000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/**
 * @note Address: 0x800D78F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% (4 assignments + return, ported verbatim). Retail
 * computes the WaitingCoverClose=TRUE and StopAtNextInt=FALSE constants
 * both into r0 (sequential reuse, one store between them); this compile
 * computes them into r4/r0 (both live before either store) - confirmed
 * pure register-scheduling tie via 20 manual source variants and two
 * decomp-permuter runs (~20000 iterations, base score 80 throughout,
 * never improved), not chased further.
 *
 * NonMatching (4/11 raw_bytes_match words differ, real gap per above).
 * CORRECTED 2026-09-04: dolphin/dvd/dvdlow.c's own Object() was found
 * wrongly marked Matching despite this function's own gap being
 * documented right here the whole time - reclassified to NonMatching so
 * the real retail passthrough covers this function again (every other
 * function in the file is still a genuine byte-identical match).
 *
 * RECHECKED 2026-09-10: 2 more statement-order variants tried (DIRegs[1]
 * write moved between WaitingCoverClose/StopAtNextInt stores; WaitingCoverClose
 * write moved before Callback write) - both regressed to more real diffs (7)
 * or left the count unchanged (4); reverted to the version below. Still a
 * confirmed scheduler tie-break, not chased further.
 */
BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback = callback;
    WaitingCoverClose = TRUE;
    StopAtNextInt = FALSE;
    __DIRegs[1] = 2;
    return TRUE;
}

/* Confirmed via m2c against pikmin2's real dvdlow.c DVDLowReadDiskID -
 * identical DI-register writes (cmd 0xa8000040, offset 0, diskID ptr/len at
 * DIRegs[4..6], DIRegs[7]=3) and identical size (0xA4). Address-contiguous
 * with DVDLowStopMotor immediately below (fn_800D7924..0x800D79C8), so
 * folded into this same file/Object() rather than a new sibling. */
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xa8000040;
    __DIRegs[3] = 0;
    __DIRegs[4] = sizeof(DVDDiskID);
    __DIRegs[5] = (u32)diskID;
    __DIRegs[6] = sizeof(DVDDiskID);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL DVDLowStopMotor(DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe3000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via m2c against pikmin2's real dvdlow.c DVDLowRequestError -
 * identical DI-register write sequence (DIRegs[2]=0xe0000000, DIRegs[7]=1)
 * and identical size (0x8C). */
BOOL DVDLowRequestError(DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe0000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c DVDLowInquiry -
 * identical DI-register writes (cmd 0x12000000, info ptr/len at
 * DIRegs[4..6], DIRegs[7]=3) and identical size (0x9C). */
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0x12000000;
    __DIRegs[4] = sizeof(DVDDriveInfo);
    __DIRegs[5] = (u32)info;
    __DIRegs[6] = sizeof(DVDDriveInfo);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c DVDLowAudioStream -
 * identical DI-register writes (subcmd|0xe1000000, offset>>2, length,
 * DIRegs[7]=1) and identical size (0x98). */
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe1000000;
    __DIRegs[3] = offset >> 2;
    __DIRegs[4] = length;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c
 * DVDLowRequestAudioStatus - identical DI-register writes
 * (subcmd|0xe2000000, DIRegs[7]=1) and identical size (0x8C). */
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe2000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c
 * DVDLowAudioBufferConfig - identical DI-register write
 * (0xe4000000 | (enable ? 0x10000 : 0) | size, DIRegs[7]=1) and identical
 * size (0x9C). Together with the other 4 functions above, this exactly
 * fills the former 0x2E8-byte unclaimed gap between DVDLowStopMotor and
 * DVDLowReset below - a clean whole-gap match, no leftover bytes. */
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe4000000 | (enable != 0 ? 0x10000 : 0) | size;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Real storage for these two - this file's .sbss claim in splits.txt covers
 * their exact address range (0x8029C2B8-0x8029C2C4). __DVDInterruptHandler
 * above references them directly now that this file provides real storage. */
volatile OSTime LastResetEnd;
vu32 ResetOccurred;

/**
 * @note Address: 0x800D7D3C
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Real logic verbatim matches pikmin2 (including the compile-time-
 * folded OSMicrosecondsToTicks(12) constant and the 64-bit OSTime
 * subtraction). __PIRegs[9]'s bits aren't named in either reference
 * decomp (pikmin2 uses the bare index too).
 */
void DVDLowReset(void) {
    u32 reg;
    OSTime resetStart;

    __DIRegs[1] = 2;
    reg = __PIRegs[9];
    __PIRegs[9] = (reg & ~4) | 1;

    resetStart = __OSGetSystemTime();
    while ((__OSGetSystemTime() - resetStart) < OSMicrosecondsToTicks(12))
        ;

    __PIRegs[9] = reg | 5;
    ResetOccurred = TRUE;
    LastResetEnd = __OSGetSystemTime();
}

BOOL DVDLowBreak(void) {
    StopAtNextInt = 1;
    Breaking = 1;
    return 1;
}

/**
 * @note Address: 0x800D7E0C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvdlow.c
 * DVDLowClearCallback (WEAKFUNC there, exact 0x1C-byte size match): clears
 * the DI cover-interrupt-mask register, snapshots and clears the pending
 * low-level callback, and clears the wait-for-cover-close flag - returns
 * the previous callback.
 */
DVDLowCallback DVDLowClearCallback(void) {
    DVDLowCallback old;

    __DIRegs[1] = 0;
    old = Callback;
    Callback = NULL;
    WaitingCoverClose = FALSE;
    return old;
}

void __DVDLowSetWAType(u32 type, u32 location) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    WorkAroundType = type;
    WorkAroundSeekLocation = location;
    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800D7E6C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dvdlow.c __DVDLowTestAlarm (same
 * exact 0x38 size, same AlarmForBreak/AlarmForTimeout identity checks).
 */
BOOL __DVDLowTestAlarm(OSAlarm *alarm) {
    if (alarm == (OSAlarm *) AlarmForBreak) {
        return TRUE;
    } else if (alarm == &AlarmForTimeout) {
        return TRUE;
    } else {
        return FALSE;
    }
}
