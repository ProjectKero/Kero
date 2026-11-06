/* VI for the port: each retrace is one browser animation frame. The game's
 * GX work between retraces is one Aurora frame. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <dolphin/vi.h>
#include <stdlib.h>

#include "port.h"

static u32 sRetraceCount;
static VIRetraceCallback sPreRetrace;
static VIRetraceCallback sPostRetrace;
static BOOL sFrameOpen;
static const void *const sRetraceWaiters = &sRetraceWaiters;

void PortBeginFrame(void) {
    while (!sFrameOpen) {
        const AuroraEvent *event = aurora_update();

        for (; event != NULL && event->type != AURORA_NONE; event++) {
            if (event->type == AURORA_EXIT) {
                exit(0);
            }
        }
        sFrameOpen = aurora_begin_frame();
    }
}

void PortIdleTick(void) {
    if (sFrameOpen) {
        aurora_end_frame();
        sFrameOpen = FALSE;
    }
    if (sPreRetrace != NULL) {
        sPreRetrace(sRetraceCount + 1);
    }
    PortBeginFrame(); /* yields to the browser until the next animation frame */
    sRetraceCount++;
    if (sPostRetrace != NULL) {
        sPostRetrace(sRetraceCount);
    }
    PortWakeAll(sRetraceWaiters);
}

void VIWaitForRetrace(void) {
    u32 target = sRetraceCount + 1;

    while (sRetraceCount < target) {
        PortBlockOn(sRetraceWaiters);
    }
}

u32 VIGetRetraceCount(void) { return sRetraceCount; }
u32 VIGetNextField(void) { return sRetraceCount & 1; }
void VISetNextFrameBuffer(void *fb) { (void) fb; }
void VISetBlack(BOOL black) { (void) black; }

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) {
    VIRetraceCallback prev = sPreRetrace;

    sPreRetrace = cb;
    return prev;
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) {
    VIRetraceCallback prev = sPostRetrace;

    sPostRetrace = cb;
    return prev;
}
