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
 * speed whether or not an in-between frame fits. But a tick whose
 * in-between frame misses its retrace shows its own frame for two retraces,
 * and the picture stutters. Keeping every frame inside its retrace is the
 * dynamic resolution's job (UpdateResScale). */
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

/* With the fpslog option, how evenly the picture moves: where in game time
 * each frame handed to the VI shows the game, in half ticks (a tick's own
 * frame is drawn halfway to it, an in-between frame at it), and the retrace
 * it was handed over before. Each retrace shows the last one handed over
 * before it, so between retraces the picture should move half a tick. */
#define PACE_FRAMES 512
static struct {
    u32 retrace;
    s32 position;
} sPaceFrames[PACE_FRAMES];
static u32 sPaceCount;
/* Ticks started so far. */
static s32 sTickCount;

static void RecordPace(s32 position) {
    sPaceFrames[sPaceCount % PACE_FRAMES].retrace = WiiVideoRetraceCount();
    sPaceFrames[sPaceCount % PACE_FRAMES].position = position;
    sPaceCount++;
}

/* Where the frame being drawn shows the game, on the same scale. */
static s32 PacePosition(void) { return (sTickCount - 1) * 2 + (s32) (sFrameAlpha * 2.0f + 0.5f); }
/* The last in-between frame's, and the width scale it was drawn at. */
static s32 sSubframePosition;
static f32 sSubframeScale = 1.0f;

/* Logs, for the retraces since `from`, how far the picture moved at each:
 * half a tick is even motion; none or a whole tick or more is judder. */
static void LogPace(u32 from, u32 to) {
    u32 steps[4] = {0, 0, 0, 0}; /* none, half a tick, a tick, more or backwards */
    u32 i = sPaceCount > PACE_FRAMES ? sPaceCount - PACE_FRAMES : 0;
    s32 shown = 0;
    BOOL known = FALSE;
    u32 r;

    for (r = from; r != to; r++) {
        s32 position;

        /* The last frame handed over before retrace r is the one it shows. */
        while (i + 1 < sPaceCount && (s32) (sPaceFrames[(i + 1) % PACE_FRAMES].retrace - r) < 0) {
            i++;
        }
        if (i >= sPaceCount || (s32) (sPaceFrames[i % PACE_FRAMES].retrace - r) >= 0) {
            continue;
        }
        position = sPaceFrames[i % PACE_FRAMES].position;
        if (known) {
            s32 step = position - shown;
            steps[step >= 0 && step <= 2 ? step : 3]++;
        }
        shown = position;
        known = TRUE;
    }
    PortLog("pace: in %u retraces, moved half a tick %u, none %u, a whole tick %u, other %u", (unsigned) (to - from),
            (unsigned) steps[1], (unsigned) steps[0], (unsigned) steps[2], (unsigned) steps[3]);
}

/* The drawing resolution (WiiSetRenderWidthScale), as a share of the
 * width; the VI stretches a narrower frame back out to the screen's width.
 * It follows what the GPU's raster side (the per-pixel work, which a
 * narrower frame cuts) costs a frame, as the GPU's own counters measure it,
 * against what a retrace gives: each frame should leave RES_HEADROOM of a
 * retrace spare. It goes down at once when the frames of the last
 * RES_HISTORY would not fit, and up only when there has been room for a
 * while, and a block at a time. A frame that misses its retrace anyway
 * drops it a step more. The resscale option fixes it instead (dynres=0
 * keeps it at 1). */
#define RES_SCALE_MIN 0.6f
#define RES_HEADROOM 0.15f
#define RES_HISTORY 4
/* Ticks with room for more before going up. */
#define RES_UP_TICKS 15
static BOOL sDynamicRes;
static f32 sResScale = 1.0f;
/* Raster-busy clocks of the last frames the GPU finished, each as if drawn
 * at full width. */
static f32 sFrameCosts[RES_HISTORY];
static u32 sFrameCostCount;
static u32 sResRoomTicks;
static BOOL sFrameLate;
/* The counters when the GPU finished the last frame, and the retrace count
 * then: to work out its clocks a retrace. */
static u32 sLastRasBusy;
static u32 sLastClocks;
static u32 sClockRetrace;
static u32 sClockStart;
static f32 sClocksPerRetrace;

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

/* The GPU finished a frame drawn at `scale`: notes what its raster side
 * cost, as if at full width. */
static void NoteFrameCost(f32 scale) {
    u32 xfWaitIn, xfWaitOut, rasBusy, clocks;
    u32 retrace = WiiVideoRetraceCount();

    if (!sGpuCountersOn) {
        return;
    }
    GXReadXfRasMetric(&xfWaitIn, &xfWaitOut, &rasBusy, &clocks);
    /* Busy can't exceed the clocks that passed; skip a pair of reads
     * that says otherwise (the counters were reset in between). */
    if (sLastClocks != 0 && rasBusy - sLastRasBusy <= clocks - sLastClocks) {
        sFrameCosts[sFrameCostCount % RES_HISTORY] = (f32) (rasBusy - sLastRasBusy) / scale;
        sFrameCostCount++;
    }
    sLastRasBusy = rasBusy;
    sLastClocks = clocks;
    if (sClockStart == 0) {
        sClockStart = clocks;
        sClockRetrace = retrace;
    } else if (retrace - sClockRetrace >= 120) {
        sClocksPerRetrace = (f32) (clocks - sClockStart) / (f32) (retrace - sClockRetrace);
        sClockStart = clocks;
        sClockRetrace = retrace;
    }
}

/* A frame missed its retrace. */
static void FrameLate(void) { sFrameLate = TRUE; }

/* The width scale a share of the width rounds down to: whole 16-pixel
 * blocks of the 640 the frame buffers are. */
#define RES_BLOCK (16.0f / 640.0f)
static f32 FloorBlocks(f32 scale) { return (f32) (s32) (scale / RES_BLOCK + 0.001f) * RES_BLOCK; }

/* Called as each tick starts, so a tick's frame and its in-between one are
 * the same width. */
static void UpdateResScale(void) {
    f32 worst = 0.0f;
    f32 target, want, scale = sResScale;
    BOOL late = sFrameLate;
    u32 i;

    sFrameLate = FALSE;
    if (!sDynamicRes) {
        if (sResScale != 1.0f) {
            WiiSetRenderWidthScale(sResScale);
        }
        return;
    }
    if (!sGpuCountersOn) {
        sGpuCountersOn = TRUE;
        GXInitXfRasMetric();
        GXClearPixMetric();
        return;
    }
    if (sClocksPerRetrace == 0.0f || sFrameCostCount < RES_HISTORY) {
        return;
    }
    for (i = 0; i < RES_HISTORY; i++) {
        worst = sFrameCosts[i] > worst ? sFrameCosts[i] : worst;
    }
    if (worst == 0.0f) {
        return; /* no counters (an emulator) */
    }
    target = sClocksPerRetrace * (1.0f - RES_HEADROOM);
    want = target / worst;
    /* Late with the raster side the likely cause: a step under that. */
    if (late && sFrameCosts[(sFrameCostCount - 1) % RES_HISTORY] * sResScale > target * 0.75f) {
        want = want < sResScale - RES_BLOCK ? want : sResScale - RES_BLOCK;
    }
    want = want < RES_SCALE_MIN ? RES_SCALE_MIN : want > 1.0f ? 1.0f : want;
    if (want < sResScale) {
        scale = FloorBlocks(want);
        scale = scale < RES_SCALE_MIN ? RES_SCALE_MIN : scale;
        sResRoomTicks = 0;
    } else if (want >= sResScale + RES_BLOCK) {
        if (++sResRoomTicks >= RES_UP_TICKS) {
            scale = FloorBlocks(sResScale + RES_BLOCK);
            sResRoomTicks = 0;
        }
    } else {
        sResRoomTicks = 0;
    }
    if (scale != sResScale) {
        sResScale = scale;
        WiiSetRenderWidthScale(sResScale);
    }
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
                "drawn at %u%% width",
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
    LogPace(sStatsStart, retrace);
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
    sSubframePosition = PacePosition();
    sSubframeScale = sResScale;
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
        RecordPace(sSubframePosition);
        WiiVideoFlush();
        sSubframesShown++;
        sFramesShown++;
    } else {
        sSubframesLate++;
        FrameLate();
    }
    sSubframeState = SUBFRAME_NONE;
}

/* The GPU finished everything sent before the last GXDrawDone. */
static void GpuDone(void) {
    NoteFrameCost(sSubframeScale);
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
    /* A tick's frame comes two retraces after the last one: later, and the
     * picture has stood still for a retrace. */
    if (sTicksShown + sSubframesShown != 0 && WiiVideoRetraceCount() - sSwapRetrace > 2) {
        FrameLate();
    }
    sSwapRetrace = WiiVideoRetraceCount();
    WiiVideoSetFrameWidth(WiiRenderFrameWidth());
    Present(fb);
    RecordPace(PacePosition());
    sTicksShown++;
    sFramesShown++;
    LogFrameStats(sSwapRetrace);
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
        sTickCount++;
        sShownAlpha -= 1.0f;
        /* A new resolution starts with a tick, so a tick's frame and its
         * in-between one are the same width. */
        UpdateResScale();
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
    {
        BOOL enabled = OSDisableInterrupts();

        NoteFrameCost(sResScale);
        OSRestoreInterrupts(enabled);
    }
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
