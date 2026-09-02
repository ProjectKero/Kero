#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <string.h>

extern vu32 CurrCommand;
extern DVDBB2 BB2;
extern DVDDiskID CurrDiskID;
extern DVDDiskID *IDShouldBe;
extern DVDCommandBlock *executing;

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDStateFunc DVDLastState;

extern BOOL DVDCompareDiskID(DVDDiskID *id1, DVDDiskID *id2);
extern void stateCheckID2a(DVDCommandBlock *cmdBlock);
extern void stateCheckID3(DVDCommandBlock *cmdBlock);
extern void cbForStateCheckID1(u32 intType);

/* Real memcmp - unclaimed real address (0x800F9B30, immediately before
 * MSL/mem.c's own claimed range at 0x800F9B7C) rather than the plain
 * library call, matching this project's convention for a confirmed-but-
 * not-yet-claimed real function (see kero_dvd_recovery-style OSReboot.c
 * comment for the same pattern with DVDResume etc.). */
extern s32 fn_800F9B30(const void *lhs, const void *rhs, u32 count);

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateCheckID (0x800DD5E8, size 0xE0 - exact size match). Verifies the
 * just-read boot-info disk ID (CurrDiskID) against what's expected -
 * DVDCompareDiskID for a fresh ID-read command (CurrCommand==3), a plain
 * memcmp against the previously-accepted IDShouldBe otherwise - and either
 * advances to the next check state or aborts the current command via
 * DVDLowStopMotor(cbForStateCheckID1). stateCheckID2a/stateCheckID3/
 * cbForStateCheckID1 (real names, confirmed via m2c+pikmin2 cross-check,
 * see kero_undecompiled_leads memory) aren't independently landed yet -
 * referenced here by real name/address only (symbols.txt renamed, no C
 * body written). */
void stateCheckID(void) {
    if (CurrCommand == 3) {
        if (DVDCompareDiskID(&CurrDiskID, executing->disk_id)) {
            memcpy(IDShouldBe, &CurrDiskID, sizeof(DVDDiskID));
            executing->state = 1;
            DCInvalidateRange(&BB2, sizeof(DVDBB2));
            DVDLastState = stateCheckID2a;
            stateCheckID2a(executing);
        } else {
            DVDLowStopMotor(cbForStateCheckID1);
        }
        return;
    }

    if (fn_800F9B30(&CurrDiskID, IDShouldBe, sizeof(DVDDiskID)) != 0) {
        DVDLowStopMotor(cbForStateCheckID1);
    } else {
        DVDLastState = stateCheckID3;
        stateCheckID3(executing);
    }
}
