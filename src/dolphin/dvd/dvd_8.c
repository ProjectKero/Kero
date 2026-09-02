#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDDiskID CurrDiskID;
extern DVDCommandBlock *executing;
extern vs32 NumInternalRetry;
extern DVDBB2 BB2;
extern vu32 CurrCommand;
extern void AlarmHandler(OSAlarm* alarm, OSContext* context); /* dvd.c */
extern void stateReady(void); /* dvd_2.c */

#define TheDummyCommandBlock(base) (*(DVDCommandBlock*)((u8*)(base) + 0x40))
#define TheResetAlarm(base) (*(OSAlarm*)((u8*)(base) + 0x70))

extern void cbForStateError(u32 intType);
extern void stateCheckID(void);
extern void cbForStateGettingError(u32 intType);

void cbForStateCoverClosed(u32 intType);

/* Real, genuinely standalone global function (0x800D9614, size 0xCC) -
 * confirmed via fresh disasm, NOT the same as dvd_2.c's own `static void
 * stateCoverClosed(void)` (which independently confirmed matches retail's
 * literal inlined body at cbForStateMotorStopped/stateReady, its own two
 * same-TU call sites). Both coexist because MWCC -O4 inlines a small
 * function at its own TU's call sites while still emitting a real
 * out-of-line body for cross-TU callers - dvd_6.c's cbForStateGettingError
 * already declares this exact function `extern` and calls it directly
 * (a genuine `bl`, confirmed can't be the same symbol as dvd_2.c's
 * internal-linkage static copy). Address range is exactly contiguous with
 * this file's existing stateCoverClosed_CMD claim (0x800D9614+0xCC ==
 * 0x800D96E0) - extended backward rather than creating a separate file. */
void stateCoverClosed(void) {
    DVDBB2 *bb2 = &BB2;
    DVDCommandBlock *cmdBlock;

    switch (CurrCommand) {
    case 4:
    case 5:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        cmdBlock = executing;
        executing = &TheDummyCommandBlock(bb2);
        if (cmdBlock->callback) {
            (cmdBlock->callback)(-4, cmdBlock);
        }
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&TheResetAlarm(bb2));
        OSSetAlarm(&TheResetAlarm(bb2), OSMillisecondsToTicks(1150), AlarmHandler);
        break;
    }
}

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateCoverClosed_CMD (0x800DDBE0, size 0x30 - exact size match). Already
 * referenced (as fn_800D96E0) from AlarmHandler in dvd.c, itself called
 * both directly there and indirectly through DVDLastState. */
void stateCoverClosed_CMD(DVDCommandBlock *cmdBlock) {
    DVDLowReadDiskID(&CurrDiskID, cbForStateCoverClosed);
}

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * cbForStateCoverClosed (0x800DDC10, size 0x70 - exact size match).
 * DVDLowReadDiskID's callback: fatal-reset on intType==0x10 (stateTimeout's
 * body inlined here, same pattern as cbForStateGettingError/
 * cbForUnrecoveredError/cbForUnrecoveredErrorRetry - MWCC inlines
 * stateTimeout at some call sites and not others, not source-fixable, see
 * dvd_3.c's own stateTimeout), otherwise resets the internal-retry counter
 * and moves on to stateCheckID, or (intType==0, i.e. a real DI error) falls
 * through to stateGettingError's own work via a direct
 * DVDLowRequestError(cbForStateGettingError) call - stateGettingError
 * itself (real name, confirmed via m2c: fn_800D8AF8, a 1-line
 * DVDLowRequestError(cbForStateGettingError) wrapper matching pikmin2's own
 * 0x28-byte stateGettingError exactly) is inlined here rather than called,
 * same inlining pattern as stateTimeout above. */
void cbForStateCoverClosed(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        NumInternalRetry = 0;
        stateCheckID();
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}
