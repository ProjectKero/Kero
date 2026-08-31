#include <dolphin/types.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/dvd/dvdlow.h>

extern u32 StopAtNextInt;
extern DVDLowCallback Callback;
extern OSAlarm AlarmForTimeout;
extern void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context);

/* SetTimeoutAlarm (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it here, matching the InitMetroTRK/
 * TRKInitializeEndian pattern elsewhere in this project. */
static void SetTimeoutAlarm(OSTime timeout) {
    OSCreateAlarm(&AlarmForTimeout);
    OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}

BOOL DVDLowStopMotor(DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe3000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}
