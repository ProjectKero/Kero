#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>
#include "m2c_macros.h"

TRKEventQueue gTRKEventQueue;

DSError TRKPostEvent(TRKEvent *event) {
    u32 new_var;
    DSError ret = DS_NoError;
    s32 nextEventID;

    TRKAcquireMutex(&gTRKEventQueue);

    if (gTRKEventQueue.count == 2) {
        ret = DS_EventQueueFull;
    } else {
        nextEventID = (gTRKEventQueue.next + gTRKEventQueue.count) % 2;
        TRK_memcpy(&gTRKEventQueue.events[nextEventID], event, sizeof(TRKEvent));
        new_var = gTRKEventQueue.eventID;
        gTRKEventQueue.events[nextEventID].eventID = new_var;

        new_var = ++gTRKEventQueue.eventID;
        if (new_var < 0x100) {
            gTRKEventQueue.eventID = 0x100;
        }

        gTRKEventQueue.count++;
    }

    TRKReleaseMutex(&gTRKEventQueue);
    return ret;
}

void TRKDestructEvent(TRKEvent *arg0) {
    TRKReleaseBuffer(arg0->msgBufID);
}

void TRKConstructEvent(TRKEvent *arg0, s8 arg1) {
    arg0->eventType = arg1;
    arg0->eventID = 0;
    arg0->msgBufID = -1;
}
