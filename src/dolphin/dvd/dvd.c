#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* dvd.c's own state-machine globals. Only the subset touched by
 * AlarmHandler is declared here (as `extern`, not `static`) since the rest
 * of dvd.c isn't landed in this file yet. Real names/addresses/layout
 * confirmed via projectPiki/pikmin2 src/Dolphin/dvd/dvd.c (exact SDK build
 * match, see kero_pikmin2_sdk_match memory) cross-referenced field-by-field
 * against config/GKREB2/symbols.txt. */
extern DVDDiskID CurrDiskID;
extern DVDCommandBlock* executing;

typedef void (*DVDStateFunc)(DVDCommandBlock* block);
extern DVDStateFunc DVDLastState;

/* stateCoverClosed_CMD (0x800D96E0, size 0x30) - landed in dvd_8.c, real
 * name/behavior confirmed via m2c against pikmin2's real dvd.c. */
extern void stateCoverClosed_CMD(DVDCommandBlock* cmdBlock);

/**
 * @note Address: 0x800D95D0
 * @note Size: 0x44
 *
 * Real body diverges from pikmin2's literal AlarmHandler (which calls
 * stateCoverClosed_CMD directly): Kero's build stores the state-function
 * pointer through DVDLastState and calls stateCoverClosed_CMD via that
 * pointer instead of a direct call, even though the target is always the
 * same function. Structurally verbatim otherwise (confirmed via m2c).
 */
void AlarmHandler(OSAlarm* alarm, OSContext* context)
{
    DVDReset();
    DCInvalidateRange(&CurrDiskID, sizeof(DVDDiskID));
    DVDLastState = (DVDStateFunc)stateCoverClosed_CMD;
    stateCoverClosed_CMD(executing);
}
