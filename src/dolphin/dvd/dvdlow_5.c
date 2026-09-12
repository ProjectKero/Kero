#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/hw_regs.h>

extern DVDLowCallback Callback;
extern OSAlarm AlarmForTimeout;
extern OSAlarm AlarmForWA;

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

/* Fills the previously-unclaimed gap right after this file's own original
 * end (0x800D743C-0x800D7864). Same CommandList-base-pointer addressing
 * convention as dolphin/dvd/dvdlow_6.c's own Prev/Curr macros (real
 * DVDBuffer fields have no independent relocation in the retail binary -
 * they're addressed purely as CommandList-plus-constant-offset through one
 * base register). */
extern DVDCommand CommandList[3];
#define Prev(base) (*(DVDBuffer *)((u8 *)(base) + 0xB8))
#define Curr(base) (*(DVDBuffer *)((u8 *)(base) + 0xC4))
extern vu32 NextCommandNumber;
extern volatile BOOL StopAtNextInt;
extern BOOL LastCommandWasRead;
extern u32 LastLength;
extern OSTime LastReadIssued;
extern volatile OSTime LastReadFinished;
extern vu32 WorkAroundType;
extern u32 WorkAroundSeekLocation;
/* single write only (`= FALSE`) - matches pikmin2's `FirstRead = FALSE;`
 * here, but not independently confirmed as FirstRead since this .sdata
 * slot's neighbors don't obviously match pikmin2's dvdlow.c declaration
 * order (same caveat as dolphin/dvd/dvdlow_6.c's own use of this global -
 * see kero_undecompiled_leads memory). */
extern BOOL lbl_8029BE38;

/**
 * @note Address: 0x800D743C
 * @note Size: 0x110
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
        if (lbl_8029BE38) {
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
