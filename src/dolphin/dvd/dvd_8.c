#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDDiskID CurrDiskID;
extern DVDCommandBlock *executing;
extern vs32 NumInternalRetry;

extern void cbForStateError(u32 intType);
extern void stateCheckID(void);
extern void cbForStateGettingError(u32 intType);

void cbForStateCoverClosed(u32 intType);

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
