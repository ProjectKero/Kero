#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

TRKEventQueue gTRKEventQueue;

void TRKDestructEvent(TRKEvent *arg0) {
    TRKReleaseBuffer(arg0->msgBufID);
}

void TRKConstructEvent(TRKEvent *arg0, s8 arg1) {
    arg0->eventType = arg1;
    arg0->eventID = 0;
    arg0->msgBufID = -1;
}

DSError TRKPostEvent(TRKEvent *event) {
    u32 eventID;
    DSError ret = DS_NoError;
    s32 nextEventID;

    TRKAcquireMutex(&gTRKEventQueue);

    if (gTRKEventQueue.count == 2) {
        ret = DS_EventQueueFull;
    } else {
        nextEventID = (gTRKEventQueue.next + gTRKEventQueue.count) % 2;
        TRK_memcpy(&gTRKEventQueue.events[nextEventID], event, sizeof(TRKEvent));
        eventID = gTRKEventQueue.eventID;
        gTRKEventQueue.events[nextEventID].eventID = eventID;

        eventID = ++gTRKEventQueue.eventID;
        if (eventID < 0x100) {
            gTRKEventQueue.eventID = 0x100;
        }

        gTRKEventQueue.count++;
    }

    TRKReleaseMutex(&gTRKEventQueue);
    return ret;
}

BOOL TRKGetNextEvent(TRKEvent *ev) {
    BOOL ret = FALSE;

    TRKAcquireMutex(&gTRKEventQueue);

    if (gTRKEventQueue.count > 0) {
        TRK_memcpy(ev, &gTRKEventQueue.events[gTRKEventQueue.next], sizeof(TRKEvent));
        gTRKEventQueue.count--;

        if (++gTRKEventQueue.next == 2) {
            gTRKEventQueue.next = 0;
        }

        ret = TRUE;
    }

    TRKReleaseMutex(&gTRKEventQueue);
    return ret;
}

DSError TRKInitializeEventQueue(void) {
    TRKInitializeMutex(&gTRKEventQueue);
    TRKAcquireMutex(&gTRKEventQueue);
    gTRKEventQueue.count = 0;
    gTRKEventQueue.next = 0;
    gTRKEventQueue.eventID = 0x100;
    TRKReleaseMutex(&gTRKEventQueue);
    return DS_NoError;
}
