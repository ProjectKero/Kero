#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>

extern DVDLowCallback Callback;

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
