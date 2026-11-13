/* VI for the port: retraces come at 60Hz, each on a browser animation
 * frame. The game's GX work between two VISetNextFrameBuffer calls is one
 * Aurora frame. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>
#include <dolphin/gx/GXAurora.h>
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

/* Handles window events. In the browser this also hands control to the page
 * until its next animation frame. */
static void WaitAnimationFrame(void) {
    const AuroraEvent *event = aurora_update();

    for (; event != NULL && event->type != AURORA_NONE; event++) {
        if (event->type == AURORA_EXIT) {
            /* The window was closed. Stop Aurora's threads first: exiting
             * with them still running aborts. */
            aurora_shutdown();
            exit(0);
        }
    }
    PortUpdateKeySticks();
}

#define RETRACE_MS (1000.0 / 60.0)

/* Waits for the browser frame the next retrace belongs on. The game has no
 * clock of its own: it counts retraces, which come at 60Hz on the console.
 * On a faster display some browser frames pass with no retrace. A retrace
 * may come up to a few milliseconds early, so a 60Hz display's jitter
 * doesn't skip frames. */
static void WaitRetraceTime(void) {
    static double sDue;
    double now;

    do {
        PortSleepUntil(sDue - 4.0);
        WaitAnimationFrame();
        now = PortNowMs();
    } while (now < sDue - 4.0);
    sDue = sDue < now - RETRACE_MS ? now + RETRACE_MS : sDue + RETRACE_MS;
}

void PortBeginFrame(void) {
    while (!sFrameOpen) {
        sFrameOpen = aurora_begin_frame();
        if (!sFrameOpen) {
            WaitAnimationFrame();
        }
    }
    /* Build every pipeline a draw needs before drawing it. Otherwise Aurora
     * builds a few a frame and skips the draws still waiting, so a new
     * screen comes in piece by piece over its first frames. */
    AuroraSetDrawsBlocking(true);
    PortUpdateWidescreen();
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

/* One vertical retrace. */
void PortIdleTick(void) {
    if (sPreRetrace != NULL) {
        sPreRetrace(sRetraceCount + 1);
    }
    /* ?turbo=N runs N retraces per browser frame, unpaced. */
    static s32 sTurbo;

    if (sTurbo == 0) {
        sTurbo = (s32) PortQueryNumber("turbo", 1.0);
        if (sTurbo < 1) {
            sTurbo = 1;
        }
    }
    if (sTurbo > 1) {
        if (sRetraceCount % sTurbo == 0) {
            WaitAnimationFrame();
        }
    } else {
        WaitRetraceTime();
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
