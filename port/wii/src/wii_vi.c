/* The SDK's VI library for the Wii build, and its 60 frames a second.
 *
 * The game ticks 30 times a second: it draws a tick's frame, shows it, and
 * waits two retraces. Between the two, the Wii build draws one frame more
 * with port_interp.c (the 120Hz desktop build's in-between frames, at one
 * per tick): while the tick's frame waits for its retrace, it draws the
 * game state again with the cameras, actors and animations moved to where
 * the tick left them, and shows that at the retrace after. The CPU goes on
 * to the next tick while the GPU finishes that frame. The tick's own frame
 * is drawn halfway from the last tick to this one, so the two frames are
 * evenly spaced.
 *
 * The game still counts retraces to pace itself, so it runs at the same
 * speed whether or not an in-between frame fits. One is drawn only while the
 * game keeps up: if the tick's frame was late, or the in-between frame
 * misses its retrace, that tick shows its one frame, as at 30 frames a
 * second. */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>

#include "game/GameState.h"
#include "game/RenderPipelineState.h"
#include "game/main.h"
#include "kero_port.h"
#include "port.h"
#include "wii_sys.h"
#include "wii.h"

/* Whether frames are drawn between ticks (the fps option: 60, the default,
 * or 30). */
static BOOL sSubframes = TRUE;
/* Set once the game's frame loop runs: before it, there are no game states
 * to draw. */
static BOOL sFrameLoop;
/* From when the game shows a tick's frame until it starts the next tick. */
static BOOL sBetweenTicks;
static BOOL sInSubframe;
/* The game state that drew this tick's frame, if any did. */
static s16 sDrawnState = -1;
static BOOL sTickDrawn;
/* How far between the last tick and this one the frame being drawn is, and
 * where the last frame shown was on the same scale. */
static f32 sFrameAlpha = 1.0f;
static f32 sShownAlpha;
/* The retrace count when the game last asked for the next frame buffer. */
static u32 sSwapRetrace;

/* The frame buffers in-between frames are drawn to: neither of the game's
 * two, which hold the tick frame on screen and the next one being drawn.
 * There are two, since the next in-between frame is drawn while the last
 * one may still be on screen. Big enough for PAL's 640x574. They must be in
 * MEM1, where the VI reads. */
static u8 sSubframeXfbs[2][640 * 576 * VI_DISPLAY_PIX_SZ] ATTRIBUTE_ALIGN(32);
static u32 sSubframeXfbIndex;

/* Where the last in-between frame is. The CPU doesn't wait for the GPU to
 * finish one: it goes on to the next tick while the GPU draws, and the frame
 * is shown when the GPU is done. */
typedef enum SubframeState {
    SUBFRAME_NONE,  /* none pending */
    SUBFRAME_GPU,   /* sent to the GPU, the tick's frame not on screen yet */
    SUBFRAME_READY, /* drawn, the tick's frame not on screen yet */
    SUBFRAME_SHOW,  /* the tick's frame on screen; shown once the GPU is done */
} SubframeState;
static volatile SubframeState sSubframeState;
static void WaitForSubframe(void);

/* With the fpslog option, how many frames were shown each few seconds:
 * the ticks' own and the in-between ones, and in-between ones dropped. */
static u32 sStatsEvery;
static u32 sStatsStart;
static u32 sTicksShown;
static u32 sSubframesShown;
static u32 sSubframesLate;
/* Where the time went, in timer ticks: the game's ticks (update and draw),
 * the in-between draws, and the part of both spent waiting for the GPU to
 * finish once everything was sent. */
static OSTime sTickStart;
static OSTime sTickWaits;
static OSTime sTickTime;
static OSTime sTickMax;
static OSTime sSubframeTime;
static OSTime sSubframeMax;
static OSTime sGpuWait;
static u32 sTicksTimed;

/* Frames shown so far, ticks' and in-between ones. */
static u32 sFramesShown;

/* The drawing resolution (WiiSetRenderHeightScale): lowered while the GPU
 * can't keep up because of the pixels it draws, and raised again once it
 * can. The resscale option fixes it instead (dynres=0 keeps it at 1). */
#define RES_SCALE_MIN 0.7f
#define RES_SCALE_STEP 0.05f
/* Retraces between looks at whether to change it. */
#define RES_WINDOW 30
static BOOL sDynamicRes;
static f32 sResScale = 1.0f;
static u32 sResStart;
static u32 sResShown;
static u32 sResClocks;
static u32 sResRasBusy;

void WiiInitFrameRate(void) {
    sSubframes = PortQueryNumber("fps", 60.0) > 30.0;
    sStatsEvery = (u32) (PortQueryNumber("fpslog", 0.0) * 60.0);
    sResScale = (f32) PortQueryNumber("resscale", 1.0);
    sResScale = sResScale < RES_SCALE_MIN ? RES_SCALE_MIN : sResScale > 1.0f ? 1.0f : sResScale;
    sDynamicRes = sSubframes && sResScale == 1.0f && PortQueryNumber("dynres", 1.0) != 0.0;
}

/* Reads the GPU's clock counter and how many of those clocks its raster
 * side (rasterizing, texturing, blending: the per-pixel work) was busy. */
static BOOL sGpuCountersOn;

static void ReadGpuCounters(u32 *clocks, u32 *rasBusy) {
    u32 xfWaitIn, xfWaitOut;

    if (!sGpuCountersOn) {
        sGpuCountersOn = TRUE;
        GXInitXfRasMetric();
        GXClearPixMetric();
    }
    GXReadXfRasMetric(&xfWaitIn, &xfWaitOut, rasBusy, clocks);
}

/* Called between frames. Lowers the resolution a step when frames are
 * missing their retraces while the raster side is busy nearly all the
 * time, and raises it a step when frames keep up and a step bigger would
 * still leave it room. If the GPU is waiting on anything else, a smaller
 * picture wouldn't help, so it is left alone. */
static void UpdateResScale(u32 retrace) {
    u32 clocks, rasBusy;
    f32 shown, busy;

    if (!sDynamicRes) {
        if (sResScale != 1.0f) {
            WiiSetRenderHeightScale(sResScale);
        }
        return;
    }
    if (retrace - sResStart < RES_WINDOW) {
        return;
    }
    ReadGpuCounters(&clocks, &rasBusy);
    if (sResClocks != 0 && clocks != sResClocks) {
        shown = (f32) (sFramesShown - sResShown) / (f32) (retrace - sResStart);
        busy = (f32) (rasBusy - sResRasBusy) / (f32) (clocks - sResClocks);
        if (shown < 0.97f && busy > 0.9f && sResScale > RES_SCALE_MIN) {
            sResScale -= RES_SCALE_STEP;
        } else if (shown > 0.99f && sResScale < 1.0f &&
                   busy * (sResScale + RES_SCALE_STEP) / sResScale < 0.85f) {
            sResScale += RES_SCALE_STEP;
        }
        sResScale = sResScale < RES_SCALE_MIN ? RES_SCALE_MIN : sResScale > 1.0f ? 1.0f : sResScale;
        WiiSetRenderHeightScale(sResScale);
    }
    sResStart = retrace;
    sResShown = sFramesShown;
    sResClocks = clocks;
    sResRasBusy = rasBusy;
}

/* The GPU's own counters, as of the last log: clocks, clocks the raster
 * side was busy, clocks the transform unit waited for input (the CPU
 * hadn't sent enough) and for the raster side, and pixels drawn. */
static u32 sGpuClocks, sGpuRasBusy, sGpuXfWaitIn, sGpuXfWaitOut, sGpuPixels;

static u32 Percent(u32 part, u32 whole) { return whole != 0 ? (u32) ((f32) part * 100.0f / (f32) whole) : 0; }

static void LogGpuStats(u32 frames) {
    u32 xfWaitIn, xfWaitOut, rasBusy, clocks;
    u32 topIn, topOut, botIn, botOut, clearIn, copyClocks;

    ReadGpuCounters(&clocks, &rasBusy);
    GXReadXfRasMetric(&xfWaitIn, &xfWaitOut, &rasBusy, &clocks);
    GXReadPixMetric(&topIn, &topOut, &botIn, &botOut, &clearIn, &copyClocks);
    if (frames != 0 && sGpuClocks != 0) {
        PortLog("gpu: raster busy %u%%, vertex unit starved %u%%, waiting on raster %u%%, %u pixels a frame, "
                "drawn at %u%% height",
                (unsigned) Percent(rasBusy - sGpuRasBusy, clocks - sGpuClocks),
                (unsigned) Percent(xfWaitIn - sGpuXfWaitIn, clocks - sGpuClocks),
                (unsigned) Percent(xfWaitOut - sGpuXfWaitOut, clocks - sGpuClocks),
                (unsigned) ((topIn + botIn - sGpuPixels) / frames), (unsigned) (sResScale * 100.0f + 0.5f));
    }
    sGpuClocks = clocks;
    sGpuRasBusy = rasBusy;
    sGpuXfWaitIn = xfWaitIn;
    sGpuXfWaitOut = xfWaitOut;
    sGpuPixels = topIn + botIn;
}

static void LogFrameStats(u32 retrace) {
    if (sStatsEvery == 0 || retrace - sStatsStart < sStatsEvery) {
        return;
    }
    LogGpuStats(sTicksShown + sSubframesShown + sSubframesLate);
    PortLog("frames: %u ticks + %u between (%u late) in %u retraces", (unsigned) sTicksShown,
            (unsigned) sSubframesShown, (unsigned) sSubframesLate, (unsigned) (retrace - sStatsStart));
    if (sTicksTimed != 0) {
        u32 drawn = sSubframesShown + sSubframesLate;

        PortLog("time: tick %u us (max %u), between %u us (max %u), GPU wait %u us a frame",
                (unsigned) OSTicksToMicroseconds(sTickTime / sTicksTimed), (unsigned) OSTicksToMicroseconds(sTickMax),
                (unsigned) (drawn != 0 ? OSTicksToMicroseconds(sSubframeTime / drawn) : 0),
                (unsigned) OSTicksToMicroseconds(sSubframeMax),
                (unsigned) OSTicksToMicroseconds(sGpuWait / (sTicksTimed + drawn)));
    }
    sStatsStart = retrace;
    sTicksShown = sSubframesShown = sSubframesLate = 0;
    sTickTime = sTickMax = sSubframeTime = sSubframeMax = sGpuWait = 0;
    sTicksTimed = 0;
}

void PortStartFrameLoop(void) { sFrameLoop = TRUE; }

BOOL PortTickFrame(void) { return !sInSubframe; }

f32 PortFrameTicks(void) {
    f32 ticks = sFrameAlpha - sShownAlpha;

    return ticks < 0.0f ? 0.0f : ticks > 1.0f ? 1.0f : ticks;
}

void PortBeginFrameDraw(void) {
    WaitForSubframe();
    if (!sInSubframe) {
        if (g_gameStateIndex != sDrawnState) {
            sDrawnState = g_gameStateIndex;
            PortInterpForget();
        }
        if (!sTickDrawn) {
            sTickDrawn = TRUE;
            sFrameAlpha = sSubframes ? 0.5f : 1.0f;
            PortInterpSetAlpha(sFrameAlpha);
        }
    }
    PortInterpBlend();
}

/* Hands the VI the next frame to show. */
static void Present(void *xfb) { WiiVideoSetNextFramebuffer(xfb); }

/* Whether a frame between ticks can be drawn now: the game has shown its
 * tick's frame and is about to step the next tick, and the state that drew
 * it is still the one running. */
static BOOL CanDrawSubframe(void) {
    return sSubframes && sFrameLoop && sTickDrawn && !g_frameUpdateSuspended && g_gameStateIndex == sDrawnState &&
           !(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING);
}

/* Draws the game state again as the tick left it, into its own frame
 * buffer. It is drawn while the tick's frame waits for its retrace, so it
 * has that wait as well as the retrace after it to be ready in. */
static void DrawSubframe(void) {
    void *tickXfb = g_renderState.curXfb;
    OSTime start = OSGetTime();
    OSTime spent;

    sSubframeXfbIndex ^= 1;
    sInSubframe = TRUE;
    sFrameAlpha = 1.0f;
    PortInterpSetAlpha(sFrameAlpha);
    g_renderState.curXfb = sSubframeXfbs[sSubframeXfbIndex];
    g_gameStates[g_gameStateIndex].update(0);
    g_renderState.curXfb = tickXfb;
    PortInterpRestore();
    sInSubframe = FALSE;
    /* Its steps (fades, spins) were taken whether or not it is shown in
     * time. */
    sShownAlpha = sFrameAlpha;
    spent = OSGetTime() - start;
    sSubframeTime += spent;
    sSubframeMax = spent > sSubframeMax ? spent : sSubframeMax;
}

/* Shows the in-between frame at the retrace after the tick's, if that one
 * hasn't come yet. Runs with interrupts off, or in the GPU's interrupt. */
static void ShowSubframe(void) {
    if (WiiVideoRetraceCount() == sSwapRetrace + 1) {
        Present(sSubframeXfbs[sSubframeXfbIndex]);
        WiiVideoFlush();
        sSubframesShown++;
        sFramesShown++;
    } else {
        sSubframesLate++;
    }
    sSubframeState = SUBFRAME_NONE;
}

/* The GPU finished everything sent before the last GXDrawDone. */
static void GpuDone(void) {
    if (sSubframeState == SUBFRAME_GPU) {
        sSubframeState = SUBFRAME_READY;
    } else if (sSubframeState == SUBFRAME_SHOW) {
        ShowSubframe();
    }
}

/* The tick's frame is on screen: the in-between frame goes up now if it is
 * drawn, or when the GPU finishes it. */
static void SubframeAfterTick(void) {
    BOOL enabled = OSDisableInterrupts();

    if (sSubframeState == SUBFRAME_READY) {
        ShowSubframe();
    } else if (sSubframeState == SUBFRAME_GPU) {
        sSubframeState = SUBFRAME_SHOW;
    }
    OSRestoreInterrupts(enabled);
}

/* Waits for the GPU to finish the in-between frame, before the CPU writes
 * anything the GPU may still read for it: the next frame's vertices, or
 * the frame buffers. */
static void WaitForSubframe(void) {
    if (sSubframeState == SUBFRAME_GPU || sSubframeState == SUBFRAME_SHOW) {
        OSTime start = OSGetTime();

        GXWaitDrawDone();
        sGpuWait += OSGetTime() - start;
    }
}

/* With progressive scan on, the game's interlaced NTSC mode becomes the
 * progressive one: the same frame, sent whole every retrace. */
GXRenderModeObj *PortRenderMode(GXRenderModeObj *mode) {
    return WiiVideoProgressive() && mode->viTVmode == VI_TVMODE_NTSC_INT ? &GXNtsc480Prog : mode;
}

void VIInit(void) {}

void VIConfigure(const GXRenderModeObj *rm) {
    WiiVideoConfigure(rm);
    PortUpdateWidescreen();
}

void VIFlush(void) { WiiVideoFlush(); }

void VISetNextFrameBuffer(void *fb) {
    WaitForSubframe();
    if (sTickStart != 0) {
        OSTime spent = OSGetTime() - sTickStart - sTickWaits;

        sTickTime += spent;
        sTickMax = spent > sTickMax ? spent : sTickMax;
        sTicksTimed++;
        sTickStart = 0;
    }
    PortInterpRestore();
    sShownAlpha = sFrameAlpha;
    sSwapRetrace = WiiVideoRetraceCount();
    Present(fb);
    sTicksShown++;
    sFramesShown++;
    LogFrameStats(sSwapRetrace);
    UpdateResScale(sSwapRetrace);
    sBetweenTicks = TRUE;
    PortUpdateWidescreen();
}

void VISetBlack(BOOL black) { WiiVideoSetBlack(black); }

void VIWaitForRetrace(void) {
    OSTime start = OSGetTime();
    BOOL subframe = FALSE;

    if (sBetweenTicks && WiiVideoRetraceCount() == sSwapRetrace && CanDrawSubframe()) {
        DrawSubframe();
        subframe = TRUE;
    }
    /* The retrace the game is waiting for may have come while the in-between
     * frame was drawn. */
    if (!subframe || WiiVideoRetraceCount() == sSwapRetrace) {
        WiiVideoWaitVSync();
    }
    /* A retrace the game waits for in the middle of a tick isn't work. */
    if (sTickStart != 0) {
        sTickWaits += OSGetTime() - start;
    }
    if (sBetweenTicks) {
        sBetweenTicks = FALSE;
        if (subframe) {
            SubframeAfterTick();
        }
        /* The game starts its next tick: what this one left is where the
         * next tick's frames blend from. */
        sTickDrawn = FALSE;
        PortInterpRecordTick();
        sShownAlpha -= 1.0f;
        sTickStart = OSGetTime();
        sTickWaits = 0;
    }
}

/* Counts the time the CPU waits on the GPU at the end of a frame. An
 * in-between frame isn't waited for here: GpuDone shows it. */
void __real_GXDrawDone(void);

void __wrap_GXDrawDone(void) {
    OSTime start;

    if (sInSubframe) {
        GXSetDrawDoneCallback(GpuDone);
        sSubframeState = SUBFRAME_GPU;
        GXSetDrawDone();
        return;
    }
    start = OSGetTime();
    __real_GXDrawDone();
    sGpuWait += OSGetTime() - start;
}

u32 VIGetRetraceCount(void) { return WiiVideoRetraceCount(); }
u32 VIGetNextField(void) { return WiiVideoNextField(); }
u32 VIGetTvFormat(void) { return WiiVideoTvFormat(); }

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) {
    static VIRetraceCallback sPostRetrace;
    VIRetraceCallback previous = sPostRetrace;

    sPostRetrace = cb;
    WiiVideoSetRetraceCallback(cb);
    return previous;
}
