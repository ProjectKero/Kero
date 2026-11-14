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

/* Frames shown per game tick: KERO_FPS / 30, so 4 for 120Hz. */
static s32 sFramesPerTick;
/* Set once the game's frame loop runs: before it, there are no game states
 * to draw. */
static BOOL sFrameLoop;
/* From when the game shows a tick's frame until it starts the next tick:
 * the frames in between are drawn then. */
static BOOL sBetweenTicks;
/* The in-between frames of this tick shown so far. */
static s32 sSubframesShown;
static BOOL sInSubframe;
/* The game state that drew the last tick's frame, if any did. */
static s16 sDrawnState = -1;
static BOOL sTickDrawn;
/* When the last retrace was due, and when the next is. */
static double sLastDue;
static double sDue;
/* About how long drawing a frame between ticks takes. */
static double sSubframeMs;
/* How far between the last tick and this one the frame being drawn is, and
 * where the last frame shown was on the same scale. */
static f32 sFrameAlpha = 1.0f;
static f32 sShownAlpha;

static void InitFrameRate(void) {
    s32 fps = (s32) PortQueryNumber("fps", 120.0);

    sFramesPerTick = fps / 30;
    if (sFramesPerTick < 1) {
        sFramesPerTick = 1;
    } else if (sFramesPerTick > 8) {
        sFramesPerTick = 8;
    }
}

void PortStartFrameLoop(void) { sFrameLoop = TRUE; }

BOOL PortTickFrame(void) { return !sInSubframe; }

f32 PortFrameShare(void) {
    f32 share = sFrameAlpha - sShownAlpha;

    return share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
}

void PortBeginFrameDraw(void) {
    if (sInSubframe) {
        PortInterpBlend();
        return;
    }
    if (g_gameStateIndex != sDrawnState) {
        sDrawnState = g_gameStateIndex;
        PortInterpForget();
    }
    sTickDrawn = TRUE;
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
    return sFrameLoop && sFramesPerTick > 1 && sBetweenTicks && sTickDrawn && !sInSubframe &&
           !g_frameUpdateSuspended && g_gameStateIndex == sDrawnState &&
           !(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING);
}

static void PresentFrame(void);

/* Draws the game state again, `alpha` of the way from the last tick to this
 * one, and shows it. */
static void DrawSubframe(f32 alpha) {
    sInSubframe = TRUE;
    sFrameAlpha = alpha;
    PortInterpSetAlpha(alpha);
    g_gameStates[g_gameStateIndex].update(0);
    PortInterpRestore();
    sInSubframe = FALSE;
    PresentFrame();
}

/* Waits until the next retrace is due. The game has no clock of its own: it
 * counts retraces, which come at 60Hz on the console. A retrace
 * may come up to a few milliseconds early, so a 60Hz display's jitter
 * doesn't skip frames. While the game waits out the first retrace after a
 * tick's frame, the frames between ticks are drawn, and that retrace comes
 * with the last of them, so the next tick's frame is still due one tick
 * after the last. */
static void WaitRetraceTime(void) {
    double now = PortNowMs();

    if (CanDrawSubframe() && now < sLastDue + TICK_MS) {
        double base = sLastDue;
        s32 i;

        for (i = sSubframesShown + 1; i < sFramesPerTick && CanDrawSubframe(); i++) {
            double due = base + TICK_MS * i / sFramesPerTick;
            double start;

            /* A frame that would make the next tick late is left out, so a
             * slow machine shows fewer frames instead of slowing the game. */
            if (PortNowMs() + sSubframeMs > base + TICK_MS) {
                break;
            }
            WaitUntil(due, 1.0);
            start = PortNowMs();
            DrawSubframe((f32) (i + 1) / (f32) sFramesPerTick);
            sSubframeMs = sSubframeMs * 0.75 + (PortNowMs() - start) * 0.25;
            sSubframesShown = i;
        }
        sLastDue = base + TICK_MS * (sFramesPerTick - 1) / sFramesPerTick;
        sDue = base + TICK_MS;
        return;
    }
    if (sDue < now - RETRACE_MS) {
        sDue = now;
    }
    WaitUntil(sDue, sFramesPerTick > 1 ? 1.0 : 4.0);
    sLastDue = sDue;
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
            sFramesPerTick = 1;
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

        PortLog("retrace %u, frame %u (state %d): %u prims total, %u draws, %u pipelines queued, %u created", sRetraceCount, sFramesShown, g_gameStateIndex, g_auroraDrawPrims, stats->drawCallCount,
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
        sFrameAlpha = 1.0f / (f32) sFramesPerTick;
        PortInterpSetAlpha(sFrameAlpha);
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
    sSubframesShown = 0;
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
