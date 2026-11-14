/* VI for the port: retraces come at 60Hz. The game's GX work between two VISetNextFrameBuffer calls is one
 * Aurora frame. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <stdlib.h>

#include "game/GameState.h"
#include "game/main.h"
#include "kero_port.h"
#include "port.h"

extern u32 g_auroraDrawPrims; /* debug counter in the Aurora patch */
static u32 sRetraceCount;
static VIRetraceCallback sPreRetrace;
static VIRetraceCallback sPostRetrace;
static BOOL sFrameOpen;
static const void *const sRetraceWaiters = &sRetraceWaiters;

/* Handles window events. */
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
/* The game ticks once every two retraces. */
#define TICK_MS (2.0 * RETRACE_MS)

/* Whether frames are drawn between ticks (KERO_FPS above 30, or unset), and
 * the shortest time between frames KERO_FPS allows (0 for none: the display
 * paces them). */
static BOOL sSubframes;
static double sMinFrameMs;
/* Set once the game's frame loop runs: before it, there are no game states
 * to draw. */
static BOOL sFrameLoop;
/* From when the game shows a tick's frame until it starts the next tick:
 * the frames in between are drawn then. */
static BOOL sBetweenTicks;
static BOOL sInSubframe;
/* The game state that drew this tick's frame, if any did. */
static s16 sDrawnState = -1;
static BOOL sTickDrawn;
/* When the current tick is due, on the PortNowMs clock: ticks are due one
 * TICK_MS apart, and a frame drawn at time t shows the world (t - due) /
 * TICK_MS of the way from the last tick to this one. */
static double sTickDue;
/* When the next retrace is due, for the retraces that are paced by time
 * (outside the game's frame loop, and while nothing is drawn). */
static double sDue;
/* When the last frame was shown. */
static double sShownMs;
/* How far between the last tick and this one the frame being drawn is, and
 * where the last frame shown was on the same scale. */
static f32 sFrameAlpha = 1.0f;
static f32 sShownAlpha;

static void InitFrameRate(void) {
    double fps = PortQueryNumber("fps", 0.0);

    sSubframes = fps == 0.0 || fps > 30.0;
    sMinFrameMs = fps > 30.0 ? 1000.0 / fps : 0.0;
}

void PortStartFrameLoop(void) { sFrameLoop = TRUE; }

BOOL PortTickFrame(void) { return !sInSubframe; }

f32 PortFrameShare(void) {
    f32 share = sFrameAlpha - sShownAlpha;

    return share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
}

/* How far from the last tick to the current one a frame drawn now is. */
static f32 AlphaNow(void) {
    double alpha = (PortNowMs() - sTickDue) / TICK_MS;

    return alpha < 0.0 ? 0.0f : alpha > 1.0 ? 1.0f : (f32) alpha;
}

void PortBeginFrameDraw(void) {
    if (!sInSubframe) {
        if (g_gameStateIndex != sDrawnState) {
            sDrawnState = g_gameStateIndex;
            PortInterpForget();
        }
        if (!sTickDrawn) {
            sTickDrawn = TRUE;
            sFrameAlpha = sSubframes ? AlphaNow() : 1.0f;
            PortInterpSetAlpha(sFrameAlpha);
        }
    }
    PortInterpBlend();
}

/* Waits until `due`, or `early` milliseconds before it, handling window
 * events meanwhile. */
static void WaitUntil(double due, double early) {
    double now;

    do {
        PortSleepUntil(due - early);
        WaitAnimationFrame();
        now = PortNowMs();
    } while (now < due - early);
}

/* Whether a frame between ticks can be drawn now: the game has shown its
 * tick's frame and is about to step the next tick, and the state that drew
 * it is still the one running. */
static BOOL CanDrawSubframe(void) {
    return sSubframes && sTickDrawn && !sInSubframe && !g_frameUpdateSuspended &&
           g_gameStateIndex == sDrawnState && !(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING);
}

static void PresentFrame(void);

/* Draws the game state again, as far between the last tick and this one as
 * the time now, and shows it. */
static void DrawSubframe(void) {
    sInSubframe = TRUE;
    sFrameAlpha = AlphaNow();
    PortInterpSetAlpha(sFrameAlpha);
    g_gameStates[g_gameStateIndex].update(0);
    PortInterpRestore();
    sInSubframe = FALSE;
    PresentFrame();
}

/* Waits for the next retrace. The game has no clock of its own: it counts
 * retraces, which come at 60Hz on the console, and ticks once every two.
 *
 * In the game's frame loop, its ticks are paced by the clock instead: the
 * first retrace after a tick's frame is shown comes when the next tick is
 * due, and until then the game state is drawn again as often as the display
 * takes frames (presenting waits for a free swap chain image, so the
 * display's refresh paces this). The tick's second retrace comes at once.
 *
 * Elsewhere, and while nothing is drawn, retraces are paced at 60Hz. One
 * may come up to a few milliseconds early, so a 60Hz display's jitter
 * doesn't skip frames. */
static void WaitRetraceTime(void) {
    double now = PortNowMs();

    if (sFrameLoop && sBetweenTicks && sTickDrawn) {
        double next = sTickDue + TICK_MS;

        if (next < now - TICK_MS) {
            /* Fell behind (a long load or a stall): start again from now. */
            next = now;
        }
        while ((now = PortNowMs()) < next && CanDrawSubframe()) {
            if (now < sShownMs + sMinFrameMs) {
                WaitUntil(sShownMs + sMinFrameMs < next ? sShownMs + sMinFrameMs : next, 0.0);
                continue;
            }
            DrawSubframe();
            WaitAnimationFrame();
        }
        if (PortNowMs() < next) {
            WaitUntil(next, 0.0);
        } else {
            WaitAnimationFrame();
        }
        sTickDue = next;
        return;
    }
    if (sFrameLoop && !sBetweenTicks && sTickDrawn) {
        return;
    }
    if (sDue < now - RETRACE_MS) {
        sDue = now;
    }
    WaitUntil(sDue, 4.0);
    sDue += RETRACE_MS;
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
static u32 sFramesShown;

static void PresentFrame(void) {
    sFramesShown++;
    sShownAlpha = sFrameAlpha;
    sShownMs = PortNowMs();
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
    /* KERO_TURBO=N runs N retraces per frame, unpaced. */
    static s32 sTurbo;

    if (sTurbo == 0) {
        sTurbo = (s32) PortQueryNumber("turbo", 1.0);
        if (sTurbo < 1) {
            sTurbo = 1;
        }
        InitFrameRate();
        if (sTurbo > 1) {
            sSubframes = FALSE;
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

        PortLog("%.0fms: retrace %u, frame %u (state %d): %u prims total, %u draws, %u pipelines queued, %u created", PortNowMs(), sRetraceCount, sFramesShown, g_gameStateIndex, g_auroraDrawPrims, stats->drawCallCount,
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
    if (sBetweenTicks) {
        /* The game starts its next tick: what this one left is where the
         * next tick's frames blend from. */
        sBetweenTicks = FALSE;
        sTickDrawn = FALSE;
        PortInterpRecordTick();
        sShownAlpha -= 1.0f;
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
    PortInterpRestore();
    PresentFrame();
    sBetweenTicks = TRUE;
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
