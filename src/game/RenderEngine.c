#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTransform.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"

/* real global, size 0x1420 - shared render/message-channel state blob (see
 * kero_message_channel_params memory: also holds MaybeSetChannelParams'
 * per-channel records far past the offsets used here). Layout confirmed by
 * this function's own disasm:
 *   0x140  void*  gpFifoBuffer          (GameHeapAlloc'd, 0x40000 bytes)
 *   0x144  s32    gxFifoObj             (GXInit's return value)
 *   0x148  GXRenderModeObjKero          (real render-mode data, adjusted
 *                                        for overscan - 0x3C bytes)
 *   0x184  onward                       RenderState (include/game/
 *                                        RenderPipelineState.h) - xfbList/
 *                                        curXfb/xfbCount/xfbIndex/
 *                                        wideScreen/viewport fields/
 *                                        dirtyChannelMask, all confirmed
 *                                        via this function's own disasm
 *                                        and reconciled against that
 *                                        struct's other confirming files
 *                                        (game/RenderPipelineState.c's
 *                                        SwapFrameBuffer in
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

extern s8 g_videoInitialized;
extern u8 g_pendingUnblack;

extern f32 lbl_8029FDC0; /* 0.0f */
extern f32 lbl_8029FDC8; /* 1.0f */

/* Both viewport-rect copies below are raw 32-bit word copies (6 contiguous
 * f32 fields = 24 bytes), not per-field f32 assignments and not a real
 * memcpy() call - confirmed via real disasm, which moves each field with
 * plain lwz/stw (integer load/store) rather than lfs/stfs (a genuine
 * per-field float assignment) or a `bl memcpy` (this project's compiler
 * config doesn't inline a 24-byte memcpy - it just calls the real libc
 * function, which retail's disasm does not do here). */
typedef struct ViewportWords {
    u32 w[6];
} ViewportWords;

/**
 * @note Address: 0x801344C0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Copies the 6-word viewport rect (viewportX and the 5 fields
 * immediately following it in RenderState) out to `dst`.
 */
void MaybeGetViewportRect(f32 *dst) {
    RenderState *rs = (RenderState *) lbl_8029A810;

    *(ViewportWords *) dst = *(ViewportWords *) &rs->viewportX;
}

/**
 * @note Address: 0x801344FC
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Copies the 6-word `rect` into RenderState's viewport fields. If
 * `apply` is set, immediately applies it via GXSetViewport; otherwise
 * just marks the render state dirty (bit 0x20) for a later flush.
 */
void MaybeSetViewportRect(f32 *rect, s32 apply) {
    RenderState *rs = (RenderState *) lbl_8029A810;

    *(ViewportWords *) &rs->viewportX = *(ViewportWords *) rect;

    if (apply) {
        GXSetViewport(rect[0], rect[1], rect[2], rect[3], rect[4], rect[5]);
    } else {
        rs->dirtyChannelMask |= 0x20;
    }
}

/**
 * @note Address: 0x80134584
 * @note Size: 0x544
 * @note Match: 83.74%
 *
 * Real confirmed name (was the placeholder "InitVideo") - an OSPanic call
 * inside embeds its own real file+function name verbatim ("render.c",
 * "RenderEngine_init: invalid TV format\n"). One-shot GX/VI video init:
 * guarded by g_videoInitialized so it only ever runs once, allocates the
 * GP FIFO + double-buffered framebuffers out of the game heap, selects a
 * real SDK render-mode table by TV format, adjusts it for overscan, and
 * runs the standard GX display-copy/viewport/scissor setup before showing
 * the first frame.
 *
 * BYTE-LEVEL PASS (2026-09-05, via tools/elfutil.py diff_symbol/
 * raw_bytes_match against the real extracted object - the first one this
 * function has ever had): fuzzy match 65.1% -> 83.7%, raw_bytes_match diff
 * count 310 -> 149 words, real/ours length gap 100 -> 16 bytes. Concrete
 * fixes landed along the way:
 *   - g_videoInitialized is signed (s8) - real disasm sign-extends it
 *     (`extsb.`) rather than zero-extending, for the init-guard check.
 *   - No `oldFbCount` local - real re-reads rs->xfbCount fresh as the
 *     xfbList-clear loop's own bound each iteration instead of hoisting it.
 *   - `base`/`rs` are NOT computed eagerly at function entry - real only
 *     materializes lbl_8029A810's address the first time it's actually
 *     needed (right after the g_videoInitialized early-return check, and
 *     again fresh at several later points) rather than caching it in one
 *     register across the whole function; most single-use raw casts below
 *     reference the global directly rather than through a hoisted `base`.
 *   - The xfbList null check compares as a pointer (`(void*)*fb != NULL`,
 *     -> cmplwi) not a signed int (`*fb != 0` -> cmpwi).
 *   - REAL BUG (was gated on rm->field_rendering): the pixel-format
 *     selection actually reads rm->aa (absolute offset 0x161, not 0x160) -
 *     confirmed via pikmin2's JFWDisplay::preGX, which picks the same
 *     GX_PF_RGB565_Z16/GX_PF_RGB8_Z24 pair by `isAntiAliasing()`.
 *   - REAL BUG: the clear-state guard compared rs->clearZValue against
 *     0x00FEFFFF but the assignment 3 lines below sets it to 0x00FFFFFF -
 *     the guard's constant was simply wrong; fixed to match.
 *   - Both viewport-rect writes call this file's own MaybeSetViewportRect
 *     (rather than duplicating its 6 field writes + GXSetViewport call
 *     inline) - matches real disasm exactly for the first occurrence.
 *
 * Residual (149 mismatched words, all register/scheduling permutations,
 * no more identified logic differences): real disasm folds
 * rm (GXRenderModeObjKero*, = lbl_8029A810+0x148) field reads through
 * whichever register already holds `rs` (rs+0x14c == rm->fbWidth, etc.)
 * at many call sites, and independently recomputes lbl_8029A810's address
 * fresh (rather than reusing an already-live register) at several other
 * points (the GXCopyDisp/VISetNextFrameBuffer area, the final clearMode
 * check). This looks like a register-pressure-driven rematerialization
 * decision specific to MWCC's allocator for this exact 90-line function
 * shape; every plausible source restructuring tried here (deferring rm's
 * derivation to rs instead of a separate cast, folding vs. not folding)
 * shifted registers without closing the gap, and reproducing it exactly
 * would need either a shared RenderPipelineState.h change (nesting a real
 * GXRenderModeObjKero member into RenderState) or continued trial-and-
 * error - left as an honest open residual rather than force-fit further. */
void RenderEngine_init(void) {
    /* xfbList/curXfb/xfbCount/xfbIndex/wideScreen/viewport fields
     * below are RenderState's own confirmed fields (see this file's top
     * comment) - accessed via a local RenderState* cast, not a global
     * retype, matching this project's established convention for reusing
     * RenderState from a file that doesn't declare lbl_8029A810 itself as
     * that type (see kero_message_channel_params memory on why the GLOBAL
     * stays u8[0x1420] everywhere). Deliberately re-cast from the global
     * at each of the few points below rather than threaded through one
     * hoisted variable - matches retail's own disasm, which recomputes
     * lbl_8029A810's SDA-relative address fresh at nearly every site
     * instead of pinning it in a nonvolatile register across calls. */
    RenderState *rs;
    GXRenderModeObjKero *srcMode;
    GXRenderModeObjKero palMode;
    GXRenderModeObjKero *rm;
    f32 rect[6];
    s32 fbSize;
    s32 i;

    if (g_videoInitialized) {
        return;
    }

    memset(lbl_8029A810, 0, 0x1420);
    *(void **) (lbl_8029A810 + 0x140) = GameHeapAlloc(0x40000);
    *(void **) (lbl_8029A810 + 0x144) =
        GXInit(*(void **) (lbl_8029A810 + 0x140), 0x40000);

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

    rs = (RenderState *) lbl_8029A810;
    for (i = 0; i < rs->xfbCount; i++) {
        s32 *fb = &rs->xfbList[i];
        if ((void *) *fb != NULL) {
            GameHeapFree((void *) *fb);
        }
        *fb = 0;
    }
    rs->xfbIndex = 0;
    rs->curXfb = 0;

    rm = (GXRenderModeObjKero *) (lbl_8029A810 + 0x148);
    GXAdjustForOverscan(srcMode, rm, 0, 0);
    rs->xfbCount = 2;

    fbSize = ((rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    for (i = 0; i < rs->xfbCount; i++) {
        rs->xfbList[i] = (s32) GameHeapAlloc(fbSize);
    }
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];

    VIConfigure(rm);

    /* Both viewport-rect writes below build a real stack rect[6] array and
     * hand it to this file's own MaybeSetViewportRect (apply=GX_TRUE)
     * rather than writing straight into RenderState's fields and
     * GXSetViewport's argument registers from freshly-computed values -
     * real disasm stages the 6 floats through stack slots and copies them
     * into RenderState with plain word copies (see MaybeSetViewportRect's
     * own comment), exactly like reading back a real rect[] array. */
    rect[0] = lbl_8029FDC0;
    rect[1] = lbl_8029FDC0;
    rect[2] = (f32) rm->fbWidth;
    rect[3] = (f32) rm->xfbHeight;
    rect[4] = lbl_8029FDC0;
    rect[5] = lbl_8029FDC8;
    MaybeSetViewportRect(rect, GX_TRUE);

    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXGetYScaleFactor(rm->efbHeight, rm->xfbHeight);
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopyDst(rm->fbWidth, rm->viHeight);
    GXSetCopyFilter(rm->aa, rm->sample_pattern, 1, rm->vfilter);

    /* widescreen re-adjust - re-reads rm->fbWidth/xfbHeight fresh (rather
     * than reusing the values above) since VIConfigure may have mutated
     * them in place; matches the real disasm's redundant-looking re-read. */
    if (rs->wideScreen) {
        rect[0] = lbl_8029FDC0;
        rect[1] = lbl_8029FDC0;
        rect[2] = (f32) rm->fbWidth;
        rect[3] = (f32) rm->xfbHeight;
        rect[4] = lbl_8029FDC0;
        rect[5] = lbl_8029FDC8;
        MaybeSetViewportRect(rect, GX_TRUE);
        GXSetDispCopyYScale(lbl_8029FDC8);
    }

    /* RESOLVED (was gated on the wrong field, rm->field_rendering): real
     * disasm reads absolute offset 0x161 here, i.e. rm->aa, not
     * rm->field_rendering (0x160) - confirmed both by the offset itself and
     * by pikmin2's own JFWDisplay::preGX, which selects the exact same pair
     * of pixel formats (GX_PF_RGB565_Z16 / GX_PF_RGB8_Z24, values 2/0) by
     * `isAntiAliasing()`, not a field-rendering flag. Pixel format codes 2/0
     * kept as the real raw values from disasm since GX_PF_* constants
     * haven't landed in the GX headers yet. */
    if (rm->aa) {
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

    *(s8 *) (lbl_8029A810 + 0x6C5) = 1;
    memset(lbl_8029A810 + 0x6F4, 0xFF, 0x400);
    memset(lbl_8029A810 + 0xB14, 0xFF, 0x20);
    for (i = 0; i < 2; i++) {
        u8 *rec = lbl_8029A810 + i * 0x200;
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
     * unconfirmed"): these 3 offsets are game/RenderPipelineState.c's own
     * RenderState.clearMode (+0x1CD)/clearColor (+0x19C)/clearZValue
     * (+0x1A0) - confirmed by direct offset arithmetic against that
     * struct (texCopyBox ends exactly at 0x19C). Resets the clear state
     * to black/far-Z defaults (clearMode=0x83 - bit7 "needs GXSetCopyClear
     * reapply" pending flag set, clearColor=0, clearZValue=0xFFFFFF) if
     * it isn't already at that combination - GXSetCopyClear itself is
     * issued later by MaybeFinishFrameCopy once the pending flag is
     * seen, not here. */
    if ((rs->clearMode != 3) || (rs->clearColor != 0) ||
        ((s32) rs->clearZValue != 0x00FFFFFF)) {
        rs->clearMode = 0x83;
        rs->clearColor = 0;
        rs->clearZValue = 0xFFFFFF;
    }

    g_pendingUnblack = 1;
    g_videoInitialized = 1;
}
