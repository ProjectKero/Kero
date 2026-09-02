#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTransform.h>
#include <string.h>
#include "game/GameHeap.h"

/* real global, size 0x1420 - shared render/message-channel state blob (see
 * kero_message_channel_params memory: also holds MaybeSetChannelParams'
 * per-channel records far past the offsets used here). Raw-offset access
 * matches the existing convention for this same global in
 * MessageChannelParams.c/MessageTextureCache.c - not modeled as one single
 * struct since it's shared by unrelated subsystems. Layout confirmed by
 * this function's own disasm:
 *   0x140  void*  gpFifoBuffer          (GameHeapAlloc'd, 0x40000 bytes)
 *   0x144  s32    gxFifoObj             (GXInit's return value)
 *   0x148  GXRenderModeObjKero          (real render-mode data, adjusted
 *                                        for overscan - 0x3C bytes)
 *   0x184  void*[]                      framebuffer pointers (count below)
 *   0x194  void*  activeFramebuffer
 *   0x1A4  u8     framebufferCount
 *   0x1A5  u8     framebuffersReady
 *   0x1A6  u8     wideScreen             (checked, never set here)
 *   0x1A8-0x1BC   f32[6]                 viewport rect (see
 *                                        MaybeGetViewportRect/
 *                                        MaybeSetViewportRect)
 *   0x1C8  u32    dirtyFlags             (bit 0x20 set when a viewport
 *                                        change is deferred instead of
 *                                        applied immediately) */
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

    oldFbCount = *(u8 *) (base + 0x1A4);
    for (i = 0; i < oldFbCount; i++) {
        void **fb = (void **) (base + 0x184) + i;
        if (*fb != NULL) {
            GameHeapFree(*fb);
        }
        *fb = NULL;
    }
    *(s8 *) (base + 0x1A5) = 0;
    *(void **) (base + 0x194) = NULL;

    rm = (GXRenderModeObjKero *) (base + 0x148);
    GXAdjustForOverscan(srcMode, rm, 0, 0);
    *(u8 *) (base + 0x1A4) = 2;

    fbSize = ((rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    for (i = 0; i < *(u8 *) (base + 0x1A4); i++) {
        ((void **) (base + 0x184))[i] = GameHeapAlloc(fbSize);
    }
    *(s8 *) (base + 0x1A5) = 1;
    *(void **) (base + 0x194) = ((void **) (base + 0x184))[1];

    VIConfigure(rm);

    *(f32 *) (base + 0x1A8) = lbl_8029FDC0;
    *(f32 *) (base + 0x1AC) = lbl_8029FDC0;
    *(f32 *) (base + 0x1B0) = (f32) rm->fbWidth;
    *(f32 *) (base + 0x1B4) = (f32) rm->xfbHeight;
    *(f32 *) (base + 0x1B8) = lbl_8029FDC0;
    *(f32 *) (base + 0x1BC) = lbl_8029FDC8;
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
    if (*(u8 *) (base + 0x1A6)) {
        *(f32 *) (base + 0x1A8) = lbl_8029FDC0;
        *(f32 *) (base + 0x1AC) = lbl_8029FDC0;
        *(f32 *) (base + 0x1B0) = (f32) rm->fbWidth;
        *(f32 *) (base + 0x1B4) = (f32) rm->xfbHeight;
        *(f32 *) (base + 0x1B8) = lbl_8029FDC0;
        *(f32 *) (base + 0x1BC) = lbl_8029FDC8;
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

    GXCopyDisp(*(void **) (base + 0x194), GX_TRUE);
    GXSetDispCopyGamma(0);
    VISetNextFrameBuffer(*(void **) (base + 0x184));
    *(s8 *) (base + 0x1A5) = 1;
    *(void **) (base + 0x194) = ((void **) (base + 0x184))[1];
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
    if ((*(u8 *) (base + 0x1CD) != 3) || (*(u32 *) (base + 0x19C) != 0) ||
        (*(s32 *) (base + 0x1A0) != 0x00FEFFFF)) {
        *(u8 *) (base + 0x1CD) = 0x83;
        *(u32 *) (base + 0x19C) = 0;
        *(s32 *) (base + 0x1A0) = 0xFFFFFF;
    }

    g_pendingUnblack = 1;
    g_videoInitialized = 1;
}
