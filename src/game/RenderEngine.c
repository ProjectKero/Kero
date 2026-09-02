#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTransform.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/UIMessageUpdate.h"

/* real global, size 0x1420 - shared render/message-channel state blob (see
 * kero_message_channel_params memory: also holds MaybeSetChannelParams'
 * per-channel records far past the offsets used here). Layout confirmed by
 * this function's own disasm:
 *   0x140  void*  gpFifoBuffer          (GameHeapAlloc'd, 0x40000 bytes)
 *   0x144  s32    gxFifoObj             (GXInit's return value)
 *   0x148  GXRenderModeObjKero          (real render-mode data, adjusted
 *                                        for overscan - 0x3C bytes)
 *   0x184  onward                       RenderState (include/game/
 *                                        UIMessageUpdate.h) - xfbList/
 *                                        curXfb/xfbCount/xfbIndex/
 *                                        wideScreen/viewport fields/
 *                                        dirtyChannelMask, all confirmed
 *                                        via this function's own disasm
 *                                        and reconciled against that
 *                                        struct's other confirming files
 *                                        (game/UIMessageUpdate.c's
 *                                        MaybeSwapFrameBuffer in
 *                                        particular - this function's
 *                                        own earlier-pass names
 *                                        "activeFramebuffer"/
 *                                        "framebuffersReady" for the
 *                                        same 2 fields are stale, kept
 *                                        only in history/commit logs).
 * The 0x140-0x184 span (GP FIFO / GXInit / render-mode data) stays a raw
 * offset cast - genuinely separate GX-init-only data, never touched by
 * RenderState's other confirming files, so not part of that struct. */
extern u8 lbl_8029A810[0x1420];

/* render-mode data objects: same real globals GXInit.c's __GXInitGX selects
 * between (see its own comment for how the names/addresses were confirmed).
 * Declared in GXFrameBuf.h. */

extern u8 g_videoInitialized;
extern u8 g_pendingUnblack;

extern f32 lbl_8029FDC0; /* 0.0f */
extern f32 lbl_8029FDC8; /* 1.0f */

/* real SDK name, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * confirmed via an OSPanic call inside it embedding "vi.c"/"VIConfigure()"
 * verbatim (see src/dolphin/vi/vi_5.c). Configures the VI encoder from a
 * render-mode object, right before the viewport/scissor/copy setup below.
 * Declared in dolphin/vi.h. */

void MaybeGetViewportRect(f32 *dst) {
    u8 *base = lbl_8029A810;

    dst[0] = *(f32 *) (base + 0x1A8);
    dst[1] = *(f32 *) (base + 0x1AC);
    dst[2] = *(f32 *) (base + 0x1B0);
    dst[3] = *(f32 *) (base + 0x1B4);
    dst[4] = *(f32 *) (base + 0x1B8);
    dst[5] = *(f32 *) (base + 0x1BC);
}

void MaybeSetViewportRect(f32 *rect, s32 apply) {
    u8 *base = lbl_8029A810;

    *(f32 *) (base + 0x1A8) = rect[0];
    *(f32 *) (base + 0x1AC) = rect[1];
    *(f32 *) (base + 0x1B0) = rect[2];
    *(f32 *) (base + 0x1B4) = rect[3];
    *(f32 *) (base + 0x1B8) = rect[4];
    *(f32 *) (base + 0x1BC) = rect[5];

    if (apply) {
        GXSetViewport(rect[0], rect[1], rect[2], rect[3], rect[4], rect[5]);
    } else {
        *(u32 *) (base + 0x1C8) |= 0x20;
    }
}

/* Real confirmed name (was the placeholder "InitVideo") - an OSPanic call
 * inside embeds its own real file+function name verbatim ("render.c",
 * "RenderEngine_init: invalid TV format\n"). One-shot GX/VI video init:
 * guarded by g_videoInitialized so it only ever runs once, allocates the
 * GP FIFO + double-buffered framebuffers out of the game heap, selects a
 * real SDK render-mode table by TV format, adjusts it for overscan, and
 * runs the standard GX display-copy/viewport/scissor setup before showing
 * the first frame. */
void RenderEngine_init(void) {
    u8 *base = lbl_8029A810;
    /* xfbList/curXfb/xfbCount/xfbIndex/wideScreen/viewport fields
     * below are RenderState's own confirmed fields (see this file's top
     * comment) - accessed via a local RenderState* cast, not a global
     * retype, matching this project's established convention for reusing
     * RenderState from a file that doesn't declare lbl_8029A810 itself as
     * that type (see kero_message_channel_params memory on why the GLOBAL
     * stays u8[0x1420] everywhere). */
    RenderState *rs = (RenderState *) base;
    GXRenderModeObjKero *srcMode;
    GXRenderModeObjKero palMode;
    GXRenderModeObjKero *rm;
    s32 oldFbCount;
    s32 fbSize;
    s32 i;

    if (g_videoInitialized) {
        return;
    }

    memset(base, 0, 0x1420);
    *(void **) (base + 0x140) = GameHeapAlloc(0x40000);
    *(void **) (base + 0x144) = GXInit(*(void **) (base + 0x140), 0x40000);

    switch (VIGetTvFormat()) {
    case 0: /* VI_NTSC */
        srcMode = &GXNtsc480IntDf;
        break;
    case 1: /* VI_PAL */
    case 5: /* VI_EURGB60 */
        palMode = GXPal528IntDf;
        palMode.efbHeight = 0x1E0;
        srcMode = &palMode;
        break;
    case 2: /* VI_MPAL */
        srcMode = &GXMpal480IntDf;
        break;
    default:
        OSPanic("render.c", 0xC8, "RenderEngine_init: invalid TV format\n");
        return;
    }

    oldFbCount = rs->xfbCount;
    for (i = 0; i < oldFbCount; i++) {
        s32 *fb = &rs->xfbList[i];
        if (*fb != 0) {
            GameHeapFree((void *) *fb);
        }
        *fb = 0;
    }
    rs->xfbIndex = 0;
    rs->curXfb = 0;

    rm = (GXRenderModeObjKero *) (base + 0x148);
    GXAdjustForOverscan(srcMode, rm, 0, 0);
    rs->xfbCount = 2;

    fbSize = ((rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    for (i = 0; i < rs->xfbCount; i++) {
        rs->xfbList[i] = (s32) GameHeapAlloc(fbSize);
    }
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];

    VIConfigure(rm);

    rs->viewportX = lbl_8029FDC0;
    rs->viewportY = lbl_8029FDC0;
    rs->viewportWidth = (f32) rm->fbWidth;
    rs->viewportHeight = (f32) rm->xfbHeight;
    rs->viewportNear = lbl_8029FDC0;
    rs->viewportFar = lbl_8029FDC8;
    GXSetViewport(lbl_8029FDC0, lbl_8029FDC0, (f32) rm->fbWidth,
                  (f32) rm->xfbHeight, lbl_8029FDC0, lbl_8029FDC8);
    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXGetYScaleFactor(rm->efbHeight, rm->xfbHeight);
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopyDst(rm->fbWidth, rm->viHeight);
    GXSetCopyFilter(rm->aa, rm->sample_pattern, 1, rm->vfilter);

    /* widescreen re-adjust - re-reads rm->fbWidth/xfbHeight fresh (rather
     * than reusing the values above) since VIConfigure may have mutated
     * them in place; matches the real disasm's redundant-looking re-read. */
    if (rs->wideScreen) {
        rs->viewportX = lbl_8029FDC0;
        rs->viewportY = lbl_8029FDC0;
        rs->viewportWidth = (f32) rm->fbWidth;
        rs->viewportHeight = (f32) rm->xfbHeight;
        rs->viewportNear = lbl_8029FDC0;
        rs->viewportFar = lbl_8029FDC8;
        GXSetViewport(lbl_8029FDC0, lbl_8029FDC0, (f32) rm->fbWidth,
                      (f32) rm->xfbHeight, lbl_8029FDC0, lbl_8029FDC8);
        GXSetDispCopyYScale(lbl_8029FDC8);
    }

    /* pixel format codes 2/0 - not yet confirmed against named GX_PF_*
     * constants (none landed in the GX headers yet), kept as the real raw
     * values from disasm. */
    if (rm->field_rendering) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(0, 0);
    }

    GXCopyDisp((void *) rs->curXfb, GX_TRUE);
    GXSetDispCopyGamma(0);
    VISetNextFrameBuffer((void *) rs->xfbList[0]);
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];
    VIFlush();
    VIWaitForRetrace();
    if (rm->viTVmode & 1) {
        VIWaitForRetrace();
    }

    *(s8 *) (base + 0x6C5) = 1;
    memset(base + 0x6F4, 0xFF, 0x400);
    memset(base + 0xB14, 0xFF, 0x20);
    for (i = 0; i < 2; i++) {
        u8 *rec = base + i * 0x200;
        rec[0x708] = 0;
        rec[0x70C] = 0;
        rec[0x70D] = 0;
        rec[0x748] = 0;
        rec[0x74C] = 0;
        rec[0x74D] = 0;
        rec[0x788] = 0;
        rec[0x78C] = 0;
        rec[0x78D] = 0;
        rec[0x7C8] = 0;
        rec[0x7CC] = 0;
        rec[0x7CD] = 0;
        rec[0x808] = 0;
        rec[0x80C] = 0;
        rec[0x80D] = 0;
        rec[0x848] = 0;
        rec[0x84C] = 0;
        rec[0x84D] = 0;
        rec[0x888] = 0;
        rec[0x88C] = 0;
        rec[0x88D] = 0;
        rec[0x8C8] = 0;
        rec[0x8CC] = 0;
        rec[0x8CD] = 0;
    }

    /* RESOLVED (was "copy-clear-color validation, real meaning
     * unconfirmed"): these 3 offsets are game/UIMessageUpdate.c's own
     * RenderState.clearMode (+0x1CD)/clearColor (+0x19C)/clearZValue
     * (+0x1A0) - confirmed by direct offset arithmetic against that
     * struct (texCopyBox ends exactly at 0x19C). Resets the clear state
     * to black/far-Z defaults (clearMode=0x83 - bit7 "needs GXSetCopyClear
     * reapply" pending flag set, clearColor=0, clearZValue=0xFFFFFF) if
     * it isn't already at that combination - GXSetCopyClear itself is
     * issued later by MaybeUpdateTextDisplay once the pending flag is
     * seen, not here. */
    if ((rs->clearMode != 3) || (rs->clearColor != 0) ||
        ((s32) rs->clearZValue != 0x00FEFFFF)) {
        rs->clearMode = 0x83;
        rs->clearColor = 0;
        rs->clearZValue = 0xFFFFFF;
    }

    g_pendingUnblack = 1;
    g_videoInitialized = 1;
}
