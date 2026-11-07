/* VI for the port: each retrace is one browser animation frame. The game's
 * GX work between two VISetNextFrameBuffer calls is one Aurora frame. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <stdlib.h>

#include "port.h"

extern s16 g_gameStateIndex;
extern u32 g_auroraDrawPrims; /* debug counter in the Aurora patch */
static u32 sRetraceCount;
static VIRetraceCallback sPreRetrace;
static VIRetraceCallback sPostRetrace;
static BOOL sFrameOpen;
static const void *const sRetraceWaiters = &sRetraceWaiters;

/* Hands control to the browser until its next animation frame and handles
 * window events. */
static void WaitAnimationFrame(void) {
    const AuroraEvent *event = aurora_update();

    for (; event != NULL && event->type != AURORA_NONE; event++) {
        if (event->type == AURORA_EXIT) {
            exit(0);
        }
    }
}

void PortBeginFrame(void) {
    while (!sFrameOpen) {
        sFrameOpen = aurora_begin_frame();
        if (!sFrameOpen) {
            WaitAnimationFrame();
        }
    }
}

/* The game shows a finished frame: submit Aurora's frame and start the
 * next. */
static void PresentFrame(void) {
    if (sFrameOpen) {
        aurora_end_frame();
        sFrameOpen = FALSE;
    }
    PortBeginFrame();
}

/* One vertical retrace: one browser animation frame. */
void PortIdleTick(void) {
    if (sPreRetrace != NULL) {
        sPreRetrace(sRetraceCount + 1);
    }
    /* ?turbo=N runs N retraces per browser frame. */
    static s32 sTurbo;

    if (sTurbo == 0) {
        sTurbo = (s32) PortQueryNumber("turbo", 1.0);
        if (sTurbo < 1) {
            sTurbo = 1;
        }
    }
    if (sRetraceCount % sTurbo == 0) {
        WaitAnimationFrame();
    }
    sRetraceCount++;
    if (sRetraceCount % 120 == 0) {
        const AuroraStats *stats = aurora_get_stats();

        PortLog("retrace %u (state %d): %u prims total, %u draws, %u pipelines queued, %u created", sRetraceCount, g_gameStateIndex, g_auroraDrawPrims, stats->drawCallCount,
                stats->queuedPipelines, stats->createdPipelines);
    }
    PortAiRetrace();
    if (sPostRetrace != NULL) {
        sPostRetrace(sRetraceCount);
    }
    PortWakeAll(sRetraceWaiters);
    PortWakePollers();
}

void VIWaitForRetrace(void) {
    u32 target = sRetraceCount + 1;

    while (sRetraceCount < target) {
        PortBlockOn(sRetraceWaiters);
    }
}

/* The game also waits for a retrace by spinning on the count. Many reads
 * in a row with no change is a spin, so let the retrace happen. */
#define PORT_SPIN_READS 64

u32 VIGetRetraceCount(void) {
    static u32 sLastCount;
    static u32 sSameReads;

    if (sRetraceCount != sLastCount) {
        sLastCount = sRetraceCount;
        sSameReads = 0;
    } else if (++sSameReads >= PORT_SPIN_READS) {
        sSameReads = 0;
        if (PortOnMainThread()) {
            VIWaitForRetrace();
        } else {
            PortPollPoint();
        }
    }
    return sRetraceCount;
}
u32 VIGetNextField(void) { return sRetraceCount & 1; }
void VISetNextFrameBuffer(void *fb) {
    (void) fb;
    PresentFrame();
}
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
