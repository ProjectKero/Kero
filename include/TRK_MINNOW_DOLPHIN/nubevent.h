#ifndef _METROTRK_NUBEVENT_H
#define _METROTRK_NUBEVENT_H

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>

/* real struct per the reference decomps' TRK_MINNOW_DOLPHIN/MetroTRK/Portable/
 * nubevent.h, except eventType - confirmed via Kero's own disasm to be
 * written as a single byte (not an int-sized NubEventType enum like the
 * reference decomps have), so this project's build must actually differ
 * there rather than share that exact field type. */
typedef struct TRKEvent {
    u8 eventType;   /* 0x0 - NUBEVENT_Null=0/Shutdown=1/Request=2/Breakpoint=3/Exception=4/Support=5 in the reference decomps */
    u32 eventID;    /* 0x4 */
    s32 msgBufID;   /* 0x8 */
} TRKEvent;

/* real struct per the reference decomps - offsets confirmed against Kero's
 * own disasm (count@0x4, next@0x8, events[]@0xC, eventID@0x24). */
typedef struct TRKEventQueue {
    s32 _00;
    s32 count;
    s32 next;
    TRKEvent events[2];
    u32 eventID;
} TRKEventQueue;

DSError TRKPostEvent(TRKEvent *event);
BOOL TRKGetNextEvent(TRKEvent *ev);
DSError TRKInitializeEventQueue(void);
void TRKDestructEvent(TRKEvent *arg0);
void TRKConstructEvent(TRKEvent *arg0, s8 arg1);

#endif
