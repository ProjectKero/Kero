#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <string.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipeline.h"
#include "game/TexObjCache.h"
#include "game/RenderPipelineState.h"
#include "game/RenderEngine.h"
#include "game/CameraMatrices.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/MtxRowConcat.h"
#include "game/MtxTranspose44.h"
#include "game/GetReflectionAngle.h"
#include "game/TransformPoints.h"
#include "game/Vec3Math.h"
#include <stdarg.h>
#include "game/AlignedMtx44.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SceneCamera.h"
#include <dolphin/os.h>
#include "doom/z_zone.h"
#include "game/MathConstants.h"
#include "game/Message.h"

Mtx44 g_texIdentityMtx = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};

#define _var_arg_typeof(e) 1

/* The four color inputs of each TEV color preset (ApplyTevColorPreset). */
u8 g_tevColorPresets[27][4] = {
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x0F, 0x0F, 0x0F, 0x08},
    {0x0F, 0x0F, 0x0F, 0x00},
    {0x0F, 0x08, 0x00, 0x0F},
    {0x0F, 0x08, 0x00, 0x0F},
    {0x0F, 0x08, 0x00, 0x0F},
    {0x00, 0x0F, 0x0F, 0x08},
    {0x00, 0x0F, 0x0F, 0x08},
    {0x00, 0x0F, 0x0F, 0x08},
    {0x00, 0x0F, 0x0F, 0x08},
    {0x00, 0x0C, 0x08, 0x0F},
    {0x00, 0x08, 0x0B, 0x0F},
    {0x00, 0x08, 0x09, 0x0F},
    {0x00, 0x08, 0x03, 0x0F},
    {0x00, 0x0F, 0x09, 0x08},
    {0x00, 0x08, 0x01, 0x0F},
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x00, 0x0F, 0x09, 0x08},
    {0x0F, 0x00, 0x08, 0x09},
    {0x00, 0x0F, 0x09, 0x08},
    {0x00, 0x0F, 0x08, 0x09},
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x0F, 0x0F, 0x0F, 0x0F},
    {0x0F, 0x08, 0x00, 0x02},
    {0x00, 0x08, 0x02, 0x0F},
};

/* The four alpha inputs of each TEV alpha preset (ApplyTevAlphaPreset). */
u8 g_tevAlphaPresets[27][4] = {
    {0x07, 0x07, 0x07, 0x07},
    {0x07, 0x07, 0x07, 0x07},
    {0x07, 0x07, 0x07, 0x04},
    {0x07, 0x07, 0x07, 0x00},
    {0x07, 0x04, 0x00, 0x07},
    {0x07, 0x04, 0x00, 0x07},
    {0x07, 0x04, 0x00, 0x07},
    {0x00, 0x07, 0x07, 0x04},
    {0x00, 0x07, 0x07, 0x04},
    {0x00, 0x07, 0x07, 0x04},
    {0x00, 0x07, 0x07, 0x04},
    {0x00, 0x06, 0x04, 0x07},
    {0x00, 0x04, 0x05, 0x07},
    {0x00, 0x04, 0x04, 0x07},
    {0x00, 0x04, 0x01, 0x07},
    {0x00, 0x07, 0x04, 0x04},
    {0x00, 0x04, 0x00, 0x07},
    {0x07, 0x07, 0x07, 0x07},
    {0x00, 0x07, 0x00, 0x04},
    {0x07, 0x00, 0x00, 0x04},
    {0x00, 0x07, 0x00, 0x04},
    {0x00, 0x07, 0x00, 0x04},
    {0x07, 0x07, 0x07, 0x07},
    {0x07, 0x07, 0x07, 0x07},
    {0x07, 0x07, 0x07, 0x07},
    {0x07, 0x04, 0x00, 0x01},
    {0x00, 0x04, 0x01, 0x07},
};
/* The TEV color/alpha input each `param & 0xF` really selects. */
u8 g_tevColorInputRemap[8] = {0x0A, 0x00, 0x08, 0x02, 0x0A, 0x04, 0x00, 0x00};
u8 g_tevAlphaInputRemap[8] = {0x05, 0x00, 0x04, 0x01, 0x05, 0x02, 0x00, 0x00};

/* BuildOrthoMtx44's near/far-clip values (0.0f/10000.0f, confirmed via the
 * retail DOL's own .sdata2 constant pool) - was previously modeled as
 * private `static f32` locals (silently defaulting to 0.0f/0.0f, wrong
 * for the far value and only "working" for near by accident), when
 * retail actually references the same real shared 0.0f constant
 * (0.0f, already used this way by DrawEngineFlush.c/
 * DrawItemListSetup.c/RenderEngine.c) and a 10000.0f far-clip
 * constant. Fixing this, combined with `__attribute__((aligned(16)))` on
 * SetTextRenderState's own `Mtx44 box` local (matches retail's real
 * dynamic stack-realignment prologue, same fix as BindDrawItemTexture's/
 * OpAxisAngleToSceneRotation's `Mtx44`/`color[16]`
 * locals elsewhere), fixed SetTextRenderState. */
static u8 sSkipFrameCopy;
/* one-shot "screen un-black is pending" flag - real setter is
 * RenderEngine_init (src/game/RenderEngine.c), which sets it to 1 at boot
 * alongside g_videoInitialized (a separate, permanent init-done guard byte).
 * Consumed (read-and-cleared) below. Can't be `static` since the real
 * setter lives in a different TU. */
extern u8 g_pendingUnblack; /* sign never observable: only ever set to 1 (RenderEngine_init), cleared to 0, and compared != 0 - u8/s8 are codegen-identical here, u8 kept */

/* real global, size 0x1420 - shared render/message-channel state blob. Layout confirmed by
 * this function's own disasm:
 *   0x140  void*  gpFifoBuffer          (Z_Malloc'd, 0x40000 bytes)
 *   0x144  s32    gxFifoObj             (GXInit's return value)
 *   0x148  GXRenderModeObj          (real render-mode data, adjusted
 *                                        for overscan - 0x3C bytes)
 *   0x184  onward                       RenderState (include/game/
 *                                        RenderPipelineState.h) - xfbList/
 *                                        curXfb/xfbCount/xfbIndex/
 *                                        wideScreen/viewport fields/
 *                                        dirtyChannelMask, all confirmed
 *                                        via this function's own disasm
 *                                        and reconciled against that
 *                                        struct's other confirming files
 *                                        (RenderPipelineState's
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

/* render-mode data objects: same real globals GXInit.c's __GXInitGX selects
 * between (see its own comment for how the names/addresses were confirmed).
 * Declared in GXFrameBuf.h. */

extern s8 g_videoInitialized;
extern u8 g_pendingUnblack;


/* Both viewport-rect copies below are raw 32-bit word copies (6 contiguous
 * f32 fields = 24 bytes), not per-field f32 assignments and not a real
 * memcpy() call - confirmed against retail, which moves each field with
 * plain lwz/stw (integer load/store) rather than lfs/stfs (a genuine
 * per-field float assignment) or a `bl memcpy` (the compiler
 * config doesn't inline a 24-byte memcpy - it just calls the real libc
 * function, which retail's disasm does not do here). */
typedef struct ViewportWords {
    u32 w[6];
} ViewportWords;

static void ApplyDepthBias(void);
static void UpdateLightView(s32 index);

/* Caches GXSetTexCoordGen2(slot, func, src, mtx) with no post-transform
 * (mode 0xFF), dirtying texGenDirtyMask only when a field changes. */
static inline void SetTexCoordGenNoPostMtx(s32 slot, s32 func, s32 src, s32 mtx) {
    RenderState *rs = &g_renderState;
    TexCoordGenRecord *rec = &rs->texGens[slot];

    if (rec->compCode != func || rec->shapeCode != src || rec->value != mtx || rec->mode != 0xFF) {
        rec->compCode = (u8) func;
        rec->shapeCode = (u8) src;
        rec->value = (u8) mtx;
        rec->mode = 0xFF;
        rs->texGenDirtyMask |= 1 << slot;
    }
}

/* Caches GXSetTexCoordGen2(slot, func, src, mtx, normalize, postMtx);
 * `mode` packs normalize into bit 7 above the post-transform matrix. */
static inline void SetTexCoordGenPostMtx(s32 slot, s32 func, s32 src, s32 mtx, s32 normalize, s32 postMtx) {
    RenderState *rs = &g_renderState;
    TexCoordGenRecord *rec = &rs->texGens[slot];

    if (rec->compCode != func || rec->shapeCode != src || rec->value != mtx || (rec->mode & 0x7F) != postMtx || ((rec->mode >> 7) & 1) != normalize) {
        rec->compCode = (u8) func;
        rec->shapeCode = (u8) src;
        rec->value = (u8) mtx;
        rec->mode = (u8) (postMtx | (normalize << 7));
        rs->texGenDirtyMask |= 1 << slot;
    }
}

/* Caches GXSetNumTexGens(count). */
static inline void UpdateTexCoordGenCount(s32 count) {
    RenderState *rs = &g_renderState;

    if (rs->numTexGens != count) {
        rs->numTexGens = (u8) count;
        rs->pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
    }
}

/* Caches GXSetTevOrder(stage, texCoord, texMap, channel). */
static inline void UpdateTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->texCoord != texCoord || rec->texMap != texMap || rec->channel != channel) {
        rec->texCoord = (u8) texCoord;
        rec->texMap = (u8) texMap;
        rec->channel = (u8) channel;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x10;
    }
}

/* Caches GXSetTevDirect(stage): drops the stage's indirect stages. */
static inline void SetTevDirect(s32 stage) {
    TevStageRecord *rec = &g_renderState.tevStages[stage];

    if (rec->indMaskB != 0) {
        rec->indMaskA = rec->indMaskB;
        rec->indMaskB = 0;
    }
}

/* Caches GXSetTevIndirect for TEV stage `stage` reading indirect stage
 * `indStage`, and marks the indirect stage in use. */
static inline void UpdateTevIndirect(s32 stage, s32 indStage, s32 format, s32 bias, s32 mtx, s32 wrapS, s32 wrapT,
                                     s32 addPrev, s32 utcLod, s32 alphaSel) {
    RenderState *rs = &g_renderState;
    TevIndirectRecord *ind = &g_renderState.tevStages[stage].indirects[indStage];
    s32 bit = 1 << indStage;

    if (!(g_renderState.tevStages[stage].indMaskB & bit) || ind->format != format || ind->bias != bias || ind->mtxId != mtx || ind->sWrap != wrapS ||
        ind->tWrap != wrapT || ind->doAddPrev != addPrev || ind->isIndLOD != utcLod || ind->alphaSel != alphaSel) {
        rs->tevStages[stage].indMaskA |= bit;
        rs->tevStages[stage].indMaskB |= bit;
        ind->format = (u8) format;
        ind->bias = (u8) bias;
        ind->mtxId = (u8) mtx;
        ind->sWrap = (u8) wrapS;
        ind->tWrap = (u8) wrapT;
        ind->doAddPrev = (u8) addPrev;
        ind->isIndLOD = (u8) utcLod;
        ind->alphaSel = (u8) alphaSel;
    }
    rs->indStageMask |= bit;
}

/* Caches GXSetIndTexMtx(mtxId, {{m00, m01, 0}, {m10, m11, 0}}, scaleExp).
 * indMtx[] holds GX_ITM_0-2, GX_ITM_S0-2 and GX_ITM_T0-2 in that order;
 * indMtxDirtyMask bit n stands for matrix id n + 1. */
static inline void UpdateIndTexMtx(s32 mtxId, f32 m00, f32 m01, f32 m02, f32 m10, f32 m11, f32 m12, s32 scaleExp) {
    IndTexMtxRecord *rec;
    s32 bit = 1 << (mtxId - 1);

    switch (mtxId) {
    case GX_ITM_0:
    case GX_ITM_1:
    case GX_ITM_2:
        rec = &g_renderState.indMtx[mtxId - GX_ITM_0];
        break;
    case GX_ITM_S0:
    case GX_ITM_S1:
    case GX_ITM_S2:
        rec = &g_renderState.indMtx[mtxId - GX_ITM_S0 + 3];
        break;
    case GX_ITM_T0:
    case GX_ITM_T1:
    case GX_ITM_T2:
        rec = &g_renderState.indMtx[mtxId - GX_ITM_T0 + 6];
        break;
    case GX_ITM_OFF:
    default:
        return;
    }
    if (rec->scaleExp != scaleExp) {
        rec->scaleExp = (s8) scaleExp;
        g_renderState.indMtxDirtyMask |= bit;
    }
    if (rec->mtx[0][0] != m00 || rec->mtx[0][1] != m01 || rec->mtx[0][2] != m02 || rec->mtx[1][0] != m10 ||
        rec->mtx[1][1] != m11 || rec->mtx[1][2] != m12) {
        g_renderState.indMtxDirtyMask |= bit;
        rec->mtx[0][0] = m00;
        rec->mtx[0][1] = m01;
        rec->mtx[0][2] = m02;
        rec->mtx[1][0] = m10;
        rec->mtx[1][1] = m11;
        rec->mtx[1][2] = m12;
    }
}

/* Caches GXSetIndTexOrder(indStage, texCoord, texMap). */
static inline void UpdateIndTexOrder(s32 indStage, s32 texCoord, s32 texMap) {
    IndTexOrderRecord *rec = &g_renderState.indTexOrder[indStage];

    if (rec->texCoord != texCoord || rec->texMap != texMap) {
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_IND_TEX_ORDER0 << indStage;
        rec->texCoord = (u8) texCoord;
        rec->texMap = (u8) texMap;
    }
}

/* Caches GXSetIndTexCoordScale(indStage, sScale, tScale). */
static inline void UpdateIndTexCoordScale(s32 indStage, s32 sScale, s32 tScale) {
    IndTexOrderRecord *rec = &g_renderState.indTexOrder[indStage];

    if (rec->sScale != sScale || rec->tScale != tScale) {
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_IND_TEX_ORDER0 << indStage;
        rec->sScale = (u8) sScale;
        rec->tScale = (u8) tScale;
    }
}

/* The slot setup for drawing with no text texture bound. */
static inline void SetUntexturedSlots(void) {
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_RESET_OUTPUT_REGS, 1);
    SetSlotOption(0, 0xD, 0);
    SetSlotOption(0, 0xE, 0);
    SetSlotOption(0, SLOT_OPTION_TEX_COORD, 0);
    SetSlotOption(0, 0x18, 0);
    SetSlotOption(0, 0x10, 1);
    SetSlotOption(0, 0x11, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    if (g_renderState.tevStages[0].indMaskB != 0) {
        g_renderState.tevStages[0].indMaskA = g_renderState.tevStages[0].indMaskB;
        g_renderState.tevStages[0].indMaskB = 0;
    }
    g_renderState.indStageMask = 0;
}

static inline void DisableLight(s32 index) {
    RenderState *rs = &g_renderState;
    s32 bit = 1 << index;

    if (rs->lightEnableMask & bit) {
        rs->lightEnableMask &= ~bit;
        rs->lightRequestMask &= ~bit;
        rs->lightMaskDirty |= bit;
    }
}

/* Takes light `rec`'s position and direction into camera space
 * (channel 1's matrix; GX looks down -z) and loads them: a specular
 * light takes the direction as its half-angle direction, and a
 * directional light is also placed far away against it. */
static inline void LoadLightViewSpace(LightRecord *rec) {
    Vec v;

    if (rec->type == 1 || rec->type == 2) {
        TransformPoint(&v, &rec->pos, g_renderState.chanMtx[1]);
        GXInitLightPos(&rec->obj, v.x, v.y, -v.z);
    }
    RotatePoint(&v, &rec->dir, g_renderState.chanMtx[1]);
    v.z = -v.z;
    if (rec->type == 3) {
        Vec far;

        if (rec->flags & 4) {
            GXInitSpecularDir(&rec->obj, v.x, v.y, v.z);
            return;
        }
        ScaleVec(&far, &v, -1048576.0f);
        GXInitLightPos(&rec->obj, far.x, far.y, far.z);
    }
    GXInitLightDir(&rec->obj, v.x, v.y, v.z);
}

/* The alpha-input remap value for `param` from g_tevAlphaInputRemap; stage 0 maps
 * a 0 (GX_CA_APREV, which stage 0 has no previous stage for) to 5. */
static inline s32 RemapAlphaSel(u32 param, s32 stageIndex) {
    s32 lookup = g_tevAlphaInputRemap[param & 0xF];

    if (stageIndex == 0 && lookup == 0) lookup = 5;
    return lookup;
}

/* Frees every allocated XFB and resets the XFB cycle. Inlined into
 * RenderEngine_init (its own `rs` local is what retail's register use
 * shows there). */
static inline void FreeFrameBuffers(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    for (i = 0; i < rs->xfbCount; i++) {
        if (rs->xfbList[i] != NULL) {
            Z_Free(rs->xfbList[i]);
        }
        rs->xfbList[i] = NULL;
    }
    rs->xfbIndex = 0;
    rs->curXfb = NULL;
}

/**
 * @note Address: 0x80134584
 * @note Size: 0x544
 * @note Match: 99.30% (fuzzy) 16 (objcmp) 16 (rawdiff)
 *
 * One-shot GX/VI video init (name and file from its own OSPanic string,
 * "render.c"/"RenderEngine_init: invalid TV format"), guarded by
 * g_videoInitialized. Allocates the GP FIFO, picks the SDK render mode for
 * the TV format (PAL/EURGB60 use a copy of GXPal528IntDf cut to a 480-line
 * EFB), adjusts it for overscan, reallocates two XFBs, sets up the
 * viewport, scissor and display copy, shows the first frame, and resets
 * the TEV-stage/texgen caches and copy-clear state.
 *
 * Two retail quirks kept as-is: an unknown TV format only panics and then
 * falls through with srcMode unset, and GXSetDispCopyDst's height is an
 * uninitialized local (retail passes a never-written callee-saved
 * register; the SDK demo pattern would set it from GXSetDispCopyYScale).
 * `rm` and `mode` both point at g_renderState.renderMode: retail forms the
 * address once from the global (overscan adjust, the final viTVmode test)
 * and once from `rs` (VIConfigure).
 *
 * NonMatching: in the XFB allocation loop retail sets up the xfbList
 * pointer after `mode`'s address and swaps its register with the loop
 * counter's (r25/r27).
 */
/* xfbHeight is read uninitialised below, as in retail. With deferred
 * codegen MWCC checks every function at the end of the file, so this pragma
 * covers the whole file and is never reset; RenderEngine_init is the only
 * function in it with an uninitialised read. */
#pragma warn_uninitializedvar off
/**
 * @note Match: 99.30% (fuzzy) 16 (objcmp) 16 (rawdiff)
 */
void RenderEngine_init(void) {
    RenderState *rs;
    GXRenderModeObj *srcMode;
    GXRenderModeObj palMode;
    GXRenderModeObj *mode;
    ViewportRect rect;
    s32 i;
    u16 xfbHeight;
    GXRenderModeObj *rm;
    u32 fbSize;

    if (g_videoInitialized) {
        return;
    }

    memset(&g_renderState, 0, sizeof(g_renderState));
    g_renderState.gpFifoBuffer = Z_Malloc(0x40000);
    g_renderState.gxFifo = GXInit(g_renderState.gpFifoBuffer, 0x40000);

    switch (VIGetTvFormat()) {
    case VI_NTSC:
        srcMode = &GXNtsc480IntDf;
        break;
    case VI_PAL:
    case VI_EURGB60:
        palMode = GXPal528IntDf;
        palMode.efbHeight = 0x1E0;
        srcMode = &palMode;
        break;
    case VI_MPAL:
        srcMode = &GXMpal480IntDf;
        break;
    default:
        OSPanic("render.c", 0xC8, "RenderEngine_init: invalid TV format\n");
    }

    rs = &g_renderState;
    FreeFrameBuffers();

    rm = &g_renderState.renderMode;
    GXAdjustForOverscan(srcMode, rm, 0, 0);
    g_renderState.xfbCount = 2;
    mode = &rs->renderMode;

    fbSize = ((rs->renderMode.fbWidth + 0xF) & 0xFFF0) * rs->renderMode.xfbHeight * 2;
    for (i = 0; i < rs->xfbCount; i++) {
        rs->xfbList[i] = Z_Malloc(fbSize);
    }
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];

    VIConfigure(mode);

    rect.x = 0.0f;
    rect.y = 0.0f;
    rect.width = (f32) rs->renderMode.fbWidth;
    rect.height = (f32) rs->renderMode.efbHeight;
    rect.nearZ = 0.0f;
    rect.farZ = 1.0f;
    SetViewportRect(&rect, GX_TRUE);

    GXSetScissor(0, 0, rs->renderMode.fbWidth, rs->renderMode.efbHeight);
    GXGetYScaleFactor(rs->renderMode.efbHeight, rs->renderMode.xfbHeight);
    GXSetDispCopySrc(0, 0, rs->renderMode.fbWidth, rs->renderMode.efbHeight);
    /* xfbHeight is uninitialised, as in retail (see above); FinishFrameCopy's
     * GXSetDispCopyYScale sets the real copy height every frame. */
    GXSetDispCopyDst(rs->renderMode.fbWidth, xfbHeight);
    GXSetCopyFilter(rs->renderMode.aa, rs->renderMode.sample_pattern, GX_TRUE, rs->renderMode.vfilter);

    if (g_renderState.wideScreen) {
        rect.height = (f32) rs->renderMode.xfbHeight;
        SetViewportRect(&rect, GX_TRUE);
        GXSetDispCopyYScale(1.0f);
    }

    if (rs->renderMode.aa) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }

    GXCopyDisp(g_renderState.curXfb, GX_TRUE);
    GXSetDispCopyGamma(GX_GM_1_0);
    VISetNextFrameBuffer(g_renderState.xfbList[0]);
    g_renderState.curXfb = g_renderState.xfbList[1];
    g_renderState.xfbIndex = 1;
    VIFlush();
    VIWaitForRetrace();
    if (rm->viTVmode & 1) {
        VIWaitForRetrace();
    }

    g_renderState.blendType = 1;
    memset(g_renderState.tevStages, 0xFF, sizeof(g_renderState.tevStages));
    memset(g_renderState.texGens, 0xFF, sizeof(g_renderState.texGens));
    for (i = 0; i < sizeof(g_renderState.tevStages) / sizeof(g_renderState.tevStages[0]); i++) {
        g_renderState.tevStages[i].dirty = 0;
        g_renderState.tevStages[i].indMaskA = 0;
        g_renderState.tevStages[i].indMaskB = 0;
    }

    SetCopyClearParams(3, 0, 1.0f);

    g_pendingUnblack = 1;
    g_videoInitialized = 1;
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
void SetViewportRect(ViewportRect *rect, s32 apply) {
    RenderState *rs = &g_renderState;

    *(ViewportWords *) &rs->viewportX = *(ViewportWords *) rect;

    if (apply) {
        GXSetViewport(rect->x, rect->y, rect->width, rect->height, rect->nearZ, rect->farZ);
    } else {
        rs->dirtyChannelMask |= 0x20;
    }
}

/**
 * @note Address: 0x801344C0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Copies the 6-word viewport rect (viewportX and the 5 fields
 * immediately following it in RenderState) out to `dst`.
 */
void GetViewportRect(ViewportRect *dst) {
    RenderState *rs = &g_renderState;

    *(ViewportWords *) dst = *(ViewportWords *) &rs->viewportX;
}

/**
 * @note Address: 0x8013443C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Updates g_renderState's clearMode/clearColor/clearZValue fields
 * (clearMode gets bit 0x80 OR'd in) if any of the 3 computed values
 * differ from what's already cached - `clearZValue` is `16777215.0f * depth`
 * truncated to u32. MainLoop's argument evaluation order shows the color
 * comes before the depth.
 */
void SetCopyClearParams(u32 clearMode, s32 color, f32 depth) {
    u32 scaled = (u32) (16777215.0f * depth);
    if (g_renderState.clearMode != clearMode || g_renderState.clearColor != (u32) color || g_renderState.clearZValue != scaled) {
        g_renderState.clearMode = (u8) (clearMode | CLEAR_PARAM_DIRTY);
        g_renderState.clearColor = (u32) color;
        g_renderState.clearZValue = scaled;
    }
}

/**
 * @note Address: 0x80134124
 * @note Size: 0x318
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Resets g_renderState to the per-frame defaults every game state starts
 * drawing from: Z compare/update on, back-face culling, blending and alpha
 * compare off, all four channels cleared, all 16 TEV stages back to the
 * pass-through presets, indirect stages and matrices cleared, and any
 * texture matrix marked in unk6EB reset to identity. Clears a winding flip
 * (reapplying the cull mode) and forces the next light and stage-count
 * flushes. Always returns 1.
 */
s32 ResetRenderState(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    if ((s8) sSkipFrameCopy != 0) {
        GXSetDrawSync(0xFEEB);
        GXClearGPMetric();
    }
    rs->dirtyChannelMask |= 0x20;
    rs->lightMaskDirty = 0;
    rs->appliedLightMask = 0xFF;
    rs->orthoNear = 0.0f;
    rs->depthBiasRaw = 0;
    rs->vtxDescDirtyMask = 0;
    rs->numIndStages = 0xFF;
    rs->numTevStages = 0xFF;
    rs->cachedTextureId = 0xFFFF;
    rs->drawItemList = 0;
    SetWindingFlipped(0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 3);
    SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_OP, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP1, 7);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF1, 0);
    SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    SetChannelParams(0, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(1, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(3, 0x7F, 0, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < 0x10; i++) {
        TevStageRecord *stage;
        u8 flag;

        SetSlotOption(i, SLOT_OPTION_COLOR_PRESET, 1);
        SetSlotOption(i, SLOT_OPTION_ALPHA_PRESET, 1);
        SetSlotOption(i, SLOT_OPTION_K_COLOR_SEL, 0xC);
        SetSlotOption(i, SLOT_OPTION_K_ALPHA_SEL, 0x1C);

        stage = &g_renderState.tevStages[i];
        flag = stage->indMaskB;
        if (flag != 0) {
            stage->indMaskA = flag;
            stage->indMaskB = 0;
        }
    }

    rs->indTexOrder[0].texCoord = 0xFF;
    rs->indTexOrder[1].texCoord = 0xFF;
    rs->indTexOrder[2].texCoord = 0xFF;
    rs->indTexOrder[3].texCoord = 0xFF;
    rs->appliedIndStageMask = 0;
    rs->indMtxDirtyMask = 0;
    memset(rs->indMtx, 0, sizeof(rs->indMtx));

    if (rs->unk6EB != 0) {
        for (i = 0; i < 0x10; i++) {
            if (rs->unk6EB & (1 << i)) {
                SetChannelMtx(i + 6, g_texIdentityMtx);
                SetChannelMtx(i + 0x10, g_texIdentityMtx);
            }
        }
        rs->unk6EB = 0;
    }
    rs->unk6EC = 0;
    GXSetNumChans(0);
    return 1;
}

/**
 * @note Address: 0x80133FC4
 * @note Size: 0x160
 * @note Match: 100%
 *
 * Finishes a frame's copy-to-XFB: if the pending "clear" bit is set,
 * clears it and applies the cached clear color/depth via
 * GXSetCopyClear. Re-applies Z compare/update render options, and if the
 * render-flags dirty bit for Z state is set, sets the real GX Z mode
 * (GXSetZMode) accordingly. Sets the disp-copy Y-scale factor from the
 * EFB/XFB height ratio. If a texture-copy box (texCopyBox) is set, copies
 * to that texture via GXSetTexCopySrc/GXSetTexCopyDst/GXCopyTex instead
 * of the framebuffer; otherwise copies to the display framebuffer via
 * GXCopyDisp and calls GXDrawDone.
 */
void FinishFrameCopy(void) {
    BoxDims* box;

    if ((s8) sSkipFrameCopy != 0) {
        return;
    }

    if (g_renderState.clearMode & 0x80) {
        g_renderState.clearMode &= 0x7F;
        GXSetCopyClear(*(GXColor*)&g_renderState.clearColor, g_renderState.clearZValue);
    }
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (g_renderState.clearMode >> 1) & 1);

    if (g_renderState.pendingRenderFlags & RENDER_DIRTY_Z_MODE) {
        if (g_renderState.zCompareEnable == 0) {
            GXSetZMode(GX_FALSE, GX_ALWAYS, g_renderState.zUpdateEnable);
        } else {
            GXSetZMode(GX_TRUE, g_renderState.zCompareFunc, g_renderState.zUpdateEnable);
        }
        g_renderState.pendingRenderFlags &= ~RENDER_DIRTY_Z_MODE;
    }

    GXSetDispCopyYScale(GXGetYScaleFactor(g_renderState.renderMode.efbHeight, g_renderState.renderMode.xfbHeight));

    box = (BoxDims*) g_renderState.texCopyBox;
    if (box != NULL) {
        GXSetTexCopySrc(0, 0, box->width, box->height);
        GXSetTexCopyDst(box->width, box->height, box->format, 0);
        GXCopyTex((void *)box->texturePtr, g_renderState.clearMode != 0);
        return;
    }
    GXCopyDisp(g_renderState.curXfb, g_renderState.clearMode != 0);
    GXDrawDone();
}

/**
 * @note Address: 0x80133EDC
 * @note Size: 0xE8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Pure render-state setup (lighting channels, blend/Z render options, and
 * the orthographic projection matrix for the message box's viewport)
 * called right before the real per-line drawing (DrawTextLine) in
 * main.c - issues zero GX draw calls itself (no GXBegin/End, no vertex
 * writes).
 */
void SetTextRenderState(void) {
    AlignedMtx44 box;

    SetChannelMtx(0, g_texIdentityMtx);
    SetChannelMtx(1, g_texIdentityMtx);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    BuildOrthoMtx44(box.m, g_renderState.viewportY, g_renderState.viewportY + g_renderState.viewportHeight,
               g_renderState.viewportX, g_renderState.viewportX + g_renderState.viewportWidth, 0.0f, 10000.0f);
    SetChannelMtx(2, box.m);
}

/**
 * @note Address: 0x80133EA8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Re-enables Z compare and lighting via SetRenderOption.
 */
void RestoreRenderState(void) {
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x80133E14
 * @note Size: 0x94
 * @note Match: 100%
 *
 * A generic frame-buffer swap + vsync wait, not message-box specific.
 * Called once per real frame from MainLoop/RunBootSequence, cycling
 * xfbList[]/xfbCount/xfbIndex/curXfb (see their own struct comments).
 */
void SwapFrameBuffer(void) {
    VISetNextFrameBuffer(g_renderState.curXfb);
    if ((s8) g_pendingUnblack != 0) {
        VISetBlack(FALSE);
        g_pendingUnblack = 0;
    }
    VIFlush();
    VIWaitForRetrace();

    {
        void **xfbList;
        s32 next = g_renderState.xfbIndex + 1;
        if (next >= (s32) g_renderState.xfbCount) {
            next = 0;
        }
        xfbList = g_renderState.xfbList;
        g_renderState.curXfb = xfbList[next];
        g_renderState.xfbIndex = (u8) next;
    }
}

/**
 * @note Address: 0x8013375C
 * @note Size: 0x6B8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Stores render option `code` = `value` in g_renderState, marking the
 * matching pendingRenderFlags / dirtyChannelMask bits only when the value
 * changes (0x1D and 0x8B skip the dirty bits); FlushChannelState applies
 * them to GX later. The fog-Z codes reinterpret `value` as float bits.
 * Always returns 0.
 *
 * The empty cases (0x15, 0x80-0x87, 0x98, 0xA1, 0xA2) are the ones
 * GetRenderOption accepts too; they shape retail's compare tree.
 */
s32 SetRenderOption(RenderOptionCode code, u32 value) {
    /* Materialized once and kept live across every case, as retail does;
     * re-deriving `&g_renderState` per access re-emits lis/addi per case. */
    RenderState *rs = &g_renderState;
    s32 colorAlphaChanged; /* RENDER_OPTION_COLOR_ALPHA_UPDATE's old^new changed-bits mask */
    s32 tevColorIndex;     /* RENDER_OPTION_TEV_COLOR0..3's (arg0 - 0x104) */
    s32 tevKColorIndex;    /* RENDER_OPTION_TEV_KCOLOR0..3's (arg0 - 0x10B) */

    switch (code) {
    case RENDER_OPTION_Z_COMPARE_ENABLE:
        if (rs->zCompareEnable != value) {
            rs->zCompareEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_Z_UPDATE_ENABLE:
        if (rs->zUpdateEnable != value) {
            rs->zUpdateEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_Z_COMPARE_FUNC:
        if (rs->zCompareFunc != value) {
            rs->zCompareFunc = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_ENABLE:
        if (rs->alphaCompareEnable != value) {
            rs->alphaCompareEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF0:
        if (rs->alphaCompareRef0 != value) {
            rs->alphaCompareRef0 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF1:
        if (rs->alphaCompareRef1 != value) {
            rs->alphaCompareRef1 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP0:
        if (rs->alphaCompareComp0 != value) {
            rs->alphaCompareComp0 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP1:
        if (rs->alphaCompareComp1 != value) {
            rs->alphaCompareComp1 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_OP:
        if (rs->alphaCompareOp != value) {
            rs->alphaCompareOp = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_Z_COMP_LOC:
        if (rs->zCompLoc != value) {
            rs->zCompLoc = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_COMP_LOC;
        }
        break;
    case RENDER_OPTION_0x15:
        break;
    case RENDER_OPTION_CULL_MODE:
        /* A flipped winding swaps which GXCullMode literal means front vs back. */
        if (rs->windingFlipped == 1) {
            switch ((s32) value) {
            case GX_CULL_FRONT:
                value = GX_CULL_BACK;
                break;
            case GX_CULL_BACK:
                value = GX_CULL_FRONT;
                break;
            }
        }
        if (rs->cullModeValue != value) {
            rs->cullModeValue = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_CULL_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_ENABLE:
        if (rs->blendEnable != value) {
            rs->blendEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_TYPE:
        if (rs->blendType != value) {
            if ((u8) value == 2) {
                rs->blendType = 2;
                rs->blendLogicOp = (u8) (value >> 8);
            } else {
                rs->blendType = (u8) value;
            }
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_SRC_FACTOR:
        if (rs->blendSrcFactor != value) {
            rs->blendSrcFactor = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_DST_FACTOR:
        if (rs->blendDstFactor != value) {
            rs->blendDstFactor = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_LIGHTING_ENABLED:
        if (rs->lightingEnabled != value) {
            rs->lightingEnabled = (u8) value;
            rs->lightMaskDirty = rs->lightRequestMask;
        }
        break;
    case RENDER_OPTION_DITHER_ENABLE:
        if (rs->ditherEnable != value) {
            GXSetDither((u8) value);
            rs->ditherEnable = (u8) value;
        }
        break;
    case RENDER_OPTION_0x1D:
        rs->unk6B7 = (s8) value;
        break;
    case RENDER_OPTION_FOG_ENABLE_ALIAS:
    case RENDER_OPTION_FOG_ENABLE:
        if (rs->fogEnable != value) {
            rs->fogEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_COLOR:
        if (rs->fogColor != value) {
            rs->fogColor = value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_TYPE_ALIAS:
    case RENDER_OPTION_FOG_TYPE:
        if (rs->fogType != value) {
            rs->fogType = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_START_Z:
        if (rs->fogStartZ != *(f32 *) &value) {
            rs->fogStartZ = *(f32 *) &value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_END_Z:
        if (rs->fogEndZ != *(f32 *) &value) {
            rs->fogEndZ = *(f32 *) &value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_NEAR_Z:
        if (rs->fogNearZ != *(f32 *) &value) {
            rs->fogNearZ = *(f32 *) &value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_FAR_Z:
        if (rs->fogFarZ != *(f32 *) &value) {
            rs->fogFarZ = *(f32 *) &value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_DEPTH_BIAS:
        if (rs->depthBiasRaw != value) {
            rs->depthBiasRaw = (u8) value;
            rs->chanMtx[3][2][2] = rs->unk1C4 + (u8) value;
            rs->dirtyChannelMask |= 4;
        }
        break;
    case RENDER_OPTION_0x8B:
        if (rs->unk6AC != value) {
            rs->unk6AC = value;
        }
        break;
    case RENDER_OPTION_CLIP_MODE:
        if (rs->clipModeValue != value) {
            rs->clipModeValue = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_CLIP_MODE;
        }
        break;
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case RENDER_OPTION_NOP:
    case 0xA1:
    case 0xA2:
        break;
    case RENDER_OPTION_COLOR_ALPHA_UPDATE:
        if (rs->colorAlphaUpdate != value) {
            colorAlphaChanged = rs->colorAlphaUpdate ^ value;
            if (colorAlphaChanged & 7) {
                GXSetColorUpdate((value & 7) != 0);
            }
            if (colorAlphaChanged & 8) {
                GXSetAlphaUpdate((value >> 3) & 1);
            }
            rs->colorAlphaUpdate = (u8) value;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0_ALIAS:
        if (*(u32 *) &rs->tevColorCache[0] != value) {
            *(u32 *) &rs->tevColorCache[0] = value;
            rs->pendingRenderFlags |= RENDER_DIRTY_TEV_COLOR0;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0:
    case RENDER_OPTION_TEV_COLOR1:
    case RENDER_OPTION_TEV_COLOR2:
    case RENDER_OPTION_TEV_COLOR3:
        tevColorIndex = code - 0x104;
        if (*(u32 *) &rs->tevColorCache[tevColorIndex] != value) {
            *(u32 *) &rs->tevColorCache[tevColorIndex] = value;
            rs->pendingRenderFlags |= (RENDER_DIRTY_TEV_COLOR0 << tevColorIndex);
        }
        break;
    case RENDER_OPTION_TEV_KCOLOR0:
    case RENDER_OPTION_TEV_KCOLOR1:
    case RENDER_OPTION_TEV_KCOLOR2:
    case RENDER_OPTION_TEV_KCOLOR3:
        tevKColorIndex = code - 0x10B;
        if (*(u32 *) &rs->tevKColorCache[tevKColorIndex] != value) {
            *(u32 *) &rs->tevKColorCache[tevKColorIndex] = value;
            rs->pendingRenderFlags |= (RENDER_DIRTY_TEV_KCOLOR0 << tevKColorIndex);
        }
        break;

    case RENDER_OPTION_SCISSOR_OFFSET:
        if (rs->scissorOffsetX != (s16) value || rs->scissorOffsetY != (s16) ((s32) value >> 0x10)) {
            rs->scissorOffsetX = (s16) value;
            rs->scissorOffsetY = (s16) ((s32) value >> 0x10);
            rs->pendingRenderFlags |= RENDER_DIRTY_SCISSOR_OFFSET;
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x8013340C
 * @note Size: 0x350
 * @note Match: 100%
 *
 * Reads back the value SetRenderOption last stored for `code` into
 * `value`. Returns TRUE for a code SetRenderOption accepts (some of
 * which have nothing to read back), FALSE otherwise.
 */
BOOL GetRenderOption(RenderOptionCode code, s32 *value) {
    RenderState *rs = &g_renderState;
    s32 tevColorIndex;
    s32 tevKColorIndex;

    switch (code) {
    case RENDER_OPTION_Z_COMPARE_ENABLE:
        *value = rs->zCompareEnable;
        break;
    case RENDER_OPTION_Z_UPDATE_ENABLE:
        *value = rs->zUpdateEnable;
        break;
    case RENDER_OPTION_Z_COMPARE_FUNC:
        *value = rs->zCompareFunc;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_ENABLE:
        *value = rs->alphaCompareEnable;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF0:
        *value = rs->alphaCompareRef0;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF1:
        *value = rs->alphaCompareRef1;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP0:
        *value = rs->alphaCompareComp0;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP1:
        *value = rs->alphaCompareComp1;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_OP:
        *value = rs->alphaCompareOp;
        break;
    case RENDER_OPTION_Z_COMP_LOC:
        *value = rs->zCompLoc;
        break;
    case RENDER_OPTION_CULL_MODE:
        *value = rs->cullModeValue;
        break;
    case RENDER_OPTION_BLEND_ENABLE:
        *value = rs->blendEnable;
        break;
    case RENDER_OPTION_BLEND_TYPE:
        if (rs->blendType == 2) {
            *value = (rs->blendLogicOp << 8) | 2;
        } else {
            *value = rs->blendType;
        }
        break;
    case RENDER_OPTION_BLEND_SRC_FACTOR:
        *value = rs->blendSrcFactor;
        break;
    case RENDER_OPTION_BLEND_DST_FACTOR:
        *value = rs->blendDstFactor;
        break;
    case RENDER_OPTION_LIGHTING_ENABLED:
        *value = rs->lightingEnabled;
        break;
    case RENDER_OPTION_DITHER_ENABLE:
        *value = rs->ditherEnable;
        break;
    case RENDER_OPTION_0x1D:
        *value = rs->unk6B7;
        break;
    case RENDER_OPTION_FOG_ENABLE_ALIAS:
    case RENDER_OPTION_FOG_ENABLE:
        *value = rs->fogEnable;
        break;
    case RENDER_OPTION_FOG_COLOR:
        *value = rs->fogColor;
        break;
    case RENDER_OPTION_FOG_TYPE:
    case RENDER_OPTION_FOG_TYPE_ALIAS:
        *value = rs->fogType;
        break;
    case RENDER_OPTION_FOG_START_Z:
        *value = *(s32 *) &rs->fogStartZ;
        break;
    case RENDER_OPTION_FOG_END_Z:
        *value = *(s32 *) &rs->fogEndZ;
        break;
    case RENDER_OPTION_FOG_NEAR_Z:
        *value = *(s32 *) &rs->fogNearZ;
        break;
    case RENDER_OPTION_FOG_FAR_Z:
        *value = *(s32 *) &rs->fogFarZ;
        break;
    case RENDER_OPTION_DEPTH_BIAS:
        *value = rs->depthBiasRaw;
        break;
    case RENDER_OPTION_0x8B:
        *value = rs->unk6AC;
        break;
    case RENDER_OPTION_COLOR_ALPHA_UPDATE:
        *value = rs->colorAlphaUpdate;
        break;
    case RENDER_OPTION_TEV_COLOR0_ALIAS:
        *value = *(u32 *) &rs->tevColorCache[0];
        break;
    case RENDER_OPTION_TEV_COLOR0:
    case RENDER_OPTION_TEV_COLOR1:
    case RENDER_OPTION_TEV_COLOR2:
    case RENDER_OPTION_TEV_COLOR3:
        tevColorIndex = code - RENDER_OPTION_TEV_COLOR0;
        *value = *(u32 *) &rs->tevColorCache[tevColorIndex];
        break;
    case RENDER_OPTION_TEV_KCOLOR0:
    case RENDER_OPTION_TEV_KCOLOR1:
    case RENDER_OPTION_TEV_KCOLOR2:
    case RENDER_OPTION_TEV_KCOLOR3:
        tevKColorIndex = code - RENDER_OPTION_TEV_KCOLOR0;
        *value = *(u32 *) &rs->tevKColorCache[tevKColorIndex];
        break;
    case RENDER_OPTION_SCISSOR_OFFSET:
        *value = (rs->scissorOffsetY << 16) | (rs->scissorOffsetX & 0xFFFF);
        break;
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case RENDER_OPTION_CLIP_MODE:
    case RENDER_OPTION_NOP:
    case 0xA1:
    case 0xA2:
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

/* real body at 0x80132290 - see SetChannelMtx: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in SetChannelMtx. */

/**
 * @note Address: 0x8013338C
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Sets the render state's windingFlipped byte to 0 or 1 and, when it
 * changes, re-applies the cull mode so the front/back swap takes effect.
 * Any other value is ignored.
 */
void SetWindingFlipped(s32 flipped) {
    if (g_renderState.windingFlipped != flipped) {
        switch (flipped) {
        case 0:
            SetRenderOption(RENDER_OPTION_CULL_MODE, g_renderState.cullModeValue);
            g_renderState.windingFlipped = (u8) flipped;
            break;
        case 1:
            g_renderState.windingFlipped = (u8) flipped;
            SetRenderOption(RENDER_OPTION_CULL_MODE, g_renderState.cullModeValue);
            break;
        }
    }
}

/**
 * @note Address: 0x8013331C
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Sets one TevSwapModeRecord (`g_renderState+0x1150`, stride 4 - see
 * game/RenderPipeline.c's own TevSwapModeRecord, consumed there by a real
 * `GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha)` flush loop
 * over 4 slots), matches GXSetTevSwapModeTable(index, red, green, blue,
 * alpha)'s own argument shape exactly, dirtying pendingRenderFlags bit
 * `0x4000000 << index` (one of the 4 bits in the documented 0x3C000000 range)
 * only when a field actually changes. Called from thp/THPDraw.c.
 */
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    TevSwapModeRecord *p = &g_renderState.tevSwapTables[index];

    if (p->red != red || p->green != green || p->blue != blue || p->alpha != alpha) {
        p->red = (u8) red;
        p->green = (u8) green;
        p->blue = (u8) blue;
        p->alpha = (u8) alpha;
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEV_SWAP0 << index;
    }
}

/**
 * @note Address: 0x8013312C
 * @note Size: 0x1F0
 * @note Match: 100%
 *
 * A canned "TEV color-stage preset" installer, called from
 * game/sweep's still-unclaimed SetSlotOption (0x801328AC, its own
 * caller-computed `stage` pointer already includes the stage-index
 * offset - see that function's own disasm, `r31 = &g_renderState`,
 * `r3 = r31 + (stageIndex<<6) + 0x6F4`, matching
 * game/RenderPipeline.c's own TevStageRecord array shape exactly).
 * Unlike every SetTev* setter in TevStageSetters, writes
 * unconditionally (no old-value check) and does NOT touch `unk6E4`/
 * the record's own `dirty` field itself - confirmed via disasm that
 * SetSlotOption's caller does that uniformly after every case,
 * for every preset it installs.
 *
 * `presetId` indexes a 4-byte `g_tevColorPresets` table entry copied into
 * colorInA-D; at `stageIndex == 0` each raw table byte is remapped 0->0xA
 * (GX_CC_RASC)/1->0xB (GX_CC_RASA) instead of copied directly - real
 * behavior, not guessed. `presetId` also drives a small colorBias/colorScale
 * table (matching SetTevColorOp's own bias/scale param shape) and forces
 * colorClamp=1/ colorOutReg=0/texCoord=texMap=channel=0xFF, then sets
 * channel=4 instead if any of the 4 resolved colorIn fields is
 * GX_CC_RASC/RASA - i.e. this preset also picks which rasterized color
 * channel (if any) the stage reads from. Table contents (`g_tevColorPresets`)
 * are not decoded.
 * Not yet independently byte-diffed against retail.
 */
void ApplyTevColorPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex) {
    u8 *entry = g_tevColorPresets[presetId];
    s8 colorInFlag, colorBias, colorScale;
    u8 val;

    if (stageIndex == 0) {
        val = entry[0];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInA = val;

        val = entry[1];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInB = val;

        val = entry[2];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInC = val;

        val = entry[3];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInD = val;
    } else {
        stage->colorInA = entry[0];
        stage->colorInB = entry[1];
        stage->colorInC = entry[2];
        stage->colorInD = entry[3];
    }

    colorInFlag = 0;
    colorBias = 0;
    colorScale = 0;
    switch (presetId) {
    case 5:
        colorScale = 1;
        break;
    case 6:
        colorScale = 2;
        break;
    case 8:
        colorBias = 2;
        break;
    case 9:
        colorBias = 2;
        colorScale = 1;
        break;
    case 10:
        colorInFlag = 1;
        break;
    }

    stage->colorOp = colorInFlag;
    stage->colorBias = colorBias;
    stage->colorScale = colorScale;
    stage->colorClamp = 1;
    stage->colorOutReg = 0;
    stage->texCoord = 0xFF;
    stage->texMap = 0xFF;
    stage->channel = 0xFF;

    if ((stage->colorInA & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInB & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInC & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInD & ~1) == 0xA) {
        stage->channel = 4;
    }
}

/**
 * @note Address: 0x80133018
 * @note Size: 0x114
 * @note Match: 100%
 *
 * The alpha-stage sibling of ApplyTevColorPreset immediately above it in
 * retail (called from the same SetSlotOption, right after the color-preset
 * call, same `stage`/`presetId`/`stageIndex` args) - writes alphaInA-D from
 * `g_tevAlphaPresets`'s own 4-byte table entry, alphaOp/alphaBias/alphaScale
 * (same presetId-driven table as the color preset's own
 * colorBias/colorScale), forces alphaClamp=1/ alphaOutReg=0. At `stageIndex
 * == 0`, any table byte that's exactly 0 is substituted with 5 instead of
 * copied raw - real behavior, not guessed. Does not touch
 * texCoord/texMap/channel (those are the color preset's job). Same "no dirty
 * bits, no old-value check" shape as ApplyTevColorPreset; table contents (`g_tevAlphaPresets`)
 * are not decoded. Not yet independently byte-diffed against retail.
 */
void ApplyTevAlphaPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex) {
    u8 *entry = g_tevAlphaPresets[presetId];
    s8 alphaInFlag, alphaBias, alphaScale;
    s32 val;

    if (stageIndex == 0) {
        val = entry[0];
        if (val == 0) val = 5;
        stage->alphaInA = val;

        val = entry[1];
        if (val == 0) val = 5;
        stage->alphaInB = val;

        val = entry[2];
        if (val == 0) val = 5;
        stage->alphaInC = val;

        val = entry[3];
        if (val == 0) val = 5;
        stage->alphaInD = val;
    } else {
        stage->alphaInA = entry[0];
        stage->alphaInB = entry[1];
        stage->alphaInC = entry[2];
        stage->alphaInD = entry[3];
    }

    alphaInFlag = 0;
    alphaBias = 0;
    alphaScale = 0;
    switch (presetId) {
    case 5:
        alphaScale = 1;
        break;
    case 6:
        alphaScale = 2;
        break;
    case 8:
        alphaBias = 2;
        break;
    case 9:
        alphaBias = 2;
        alphaScale = 1;
        break;
    case 10:
        alphaInFlag = 1;
        break;
    }

    stage->alphaOp = alphaInFlag;
    stage->alphaBias = alphaBias;
    stage->alphaScale = alphaScale;
    stage->alphaClamp = 1;
    stage->alphaOutReg = 0;
}

/**
 * @note Address: 0x801328AC
 * @note Size: 0x76C
 * @note Match: 99.40% (fuzzy) 47 (objcmp) 47 (rawdiff)
 *
 * A generic "configure one TEV stage's slot option" dispatcher - `code`
 * (0-0x1E, dispatched via a real compiler-emitted jump table, confirmed
 * via disasm not an if-chain) selects which sub-field(s) of the
 * `stageIndex`th TevStageRecord to update from `param`; most `code`
 * values (7-10, 12-25) are real no-ops in retail. Every implemented case
 * follows the same dirty-check shape as TevStageSetters's own
 * setters (skip the write entirely if the value's already current) and,
 * when it does write, ORs tevStageDirtyMask's own `1<<stageIndex` bit afterward -
 * confirmed via disasm this is done by THIS function uniformly per case,
 * not by TevStagePresets's two preset installers it calls (cases
 * 1/4 call those directly, passing `param` through as `presetId`).
 *
 * Cases 1/4 also stash `param` itself into `terminator`/`pad0A`
 * respectively - a real, confirmed (not guessed) secondary use of those
 * two fields as a "last installed color/alpha presetId" scratch slot,
 * independent of `terminator`'s other documented role (stage-active
 * flag, see game/RenderPipeline.c) and `pad0A`'s (always forced to 0 by
 * SetTevAlphaOp specifically - a different call path touching the same
 * byte for a different reason). Cases 2/3/0x1A and 5/6/0x1B later read
 * that stashed value back to remap already-installed colorIn/alphaIn
 * fields matching one specific encoded category (colorIn: masked-to-
 * 8/0/2 i.e. TEXC-TEXA/CPREV-APREV/C0-A0; alphaIn: exactly 4/0/1)
 * through a small `g_tevColorInputRemap`/`g_tevAlphaInputRemap`-indexed correction
 * table - retail duplicates the whole remap loop 3x (once per category)
 * rather than parameterizing it, so this does too, to keep the source
 * shape close to what -O4 actually emitted.
 *
 * Case bodies are in retail's jump-table order (1,2,3,4,5,6,0x1A,0x1B,
 * 0x1C,0xB,0x1D,0x1E), since MWCC emits them in source order. `param` is
 * u32 (every compare is unsigned); case 0xB masks it with 0xFFFF rather
 * than casting, to keep that compare unsigned. The alpha cases compare
 * `(s32) entry[k]`, which gives retail's signed compare without an extsb.
 * The remap loops' `for (i = rascMask = 0; ...)` start hides the start
 * value from the unroller, which gives retail's counted ctr loop instead
 * of a 2x unroll.
 *
 * The alpha cases get their remap value from the RemapAlphaSel inline,
 * which schedules the stageIndex test after the table loads as retail does.
 *
 * NonMatching: register allocation only. In the color loop cases
 * `param & 0xF` and `i` have swapped registers, and so do `rascMask` and
 * the index temp.
 */
s32 SetSlotOption(s32 stageIndex, s32 code, u32 param) {
    RenderState *rs = &g_renderState;
    TevStageRecord *stage = &rs->tevStages[stageIndex];
    s32 chanMask = 1 << stageIndex;

    switch (code) {
    case SLOT_OPTION_COLOR_PRESET:
        if (stage->terminator != param) {
            stage->terminator = param;
            stage->dirty |= 0x13;
            ApplyTevColorPreset(stage, param, stageIndex);
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_REMAP_COLOR_TEXC_TEXA: {
        BOOL changed = FALSE;
        u8 *entry = g_tevColorPresets[stage->terminator & 0x7F];
        s32 lookup = g_tevColorInputRemap[param & 0xF];
        s32 rascMask;
        s32 i;

        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = rascMask = 0; i < 4; i++) {
            if ((entry[i] & ~1) == 8) {
                if ((&stage->colorInA)[i] != entry[i] - 8 + lookup) {
                    (&stage->colorInA)[i] = entry[i] - 8 + lookup;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_COLOR_CPREV_APREV: {
        BOOL changed = FALSE;
        u8 *entry = g_tevColorPresets[stage->terminator & 0x7F];
        s32 lookup = g_tevColorInputRemap[param & 0xF];
        s32 rascMask;
        s32 i;

        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = rascMask = 0; i < 4; i++) {
            if ((entry[i] & ~1) == 0) {
                if ((&stage->colorInA)[i] != entry[i] + lookup) {
                    (&stage->colorInA)[i] = entry[i] + lookup;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_ALPHA_PRESET:
        if (stage->alphaPreset != param) {
            stage->alphaPreset = param;
            stage->dirty |= 0xC;
            ApplyTevAlphaPreset(stage, param, stageIndex);
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_REMAP_ALPHA_TEXA: {
        u8 *entry = g_tevAlphaPresets[stage->alphaPreset & 0x7F];
        BOOL changed = FALSE;
        s32 lookup = RemapAlphaSel(param, stageIndex);

        if ((s32) entry[0] == 4 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s32) entry[1] == 4 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s32) entry[2] == 4 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s32) entry[3] == 4 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_ALPHA_APREV: {
        u8 *entry = g_tevAlphaPresets[stage->alphaPreset & 0x7F];
        BOOL changed = FALSE;
        s32 lookup = RemapAlphaSel(param, stageIndex);

        if ((s32) entry[0] == 0 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s32) entry[1] == 0 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s32) entry[2] == 0 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s32) entry[3] == 0 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_COLOR_C0_A0: {
        BOOL changed = FALSE;
        u8 *entry = g_tevColorPresets[stage->terminator & 0x7F];
        s32 lookup = g_tevColorInputRemap[param & 0xF];
        s32 rascMask;
        s32 i;

        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = rascMask = 0; i < 4; i++) {
            if ((entry[i] & ~1) == 2) {
                if ((&stage->colorInA)[i] != entry[i] - 2 + lookup) {
                    (&stage->colorInA)[i] = entry[i] - 2 + lookup;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_ALPHA_A0: {
        u8 *entry = g_tevAlphaPresets[stage->alphaPreset & 0x7F];
        BOOL changed = FALSE;
        s32 lookup = RemapAlphaSel(param, stageIndex);

        if ((s32) entry[0] == 1 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s32) entry[1] == 1 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s32) entry[2] == 1 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s32) entry[3] == 1 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_RESET_OUTPUT_REGS:
        stage->alphaOutReg = (stage->colorOutReg = 2);
        stage->terminator |= 0x80;
        stage->alphaPreset |= 0x80;
        stage->dirty |= 5;
        rs->tevStageDirtyMask |= chanMask;
        break;

    case SLOT_OPTION_TEX_COORD:
        if (stage->texCoord != (param & 0xFFFF)) {
            stage->texCoord = param;
            stage->dirty |= 0x10;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_K_COLOR_SEL:
        if (stage->kColorSel != param) {
            stage->kColorSel = param;
            stage->dirty |= 0x20;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_K_ALPHA_SEL:
        if (stage->kAlphaSel != param) {
            stage->kAlphaSel = param;
            stage->dirty |= 0x40;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    return 0;
}

/**
 * @note Address: 0x80132810
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `colorOp/colorBias/colorScale/
 * colorClamp/colorOutReg` fields (matches the real
 * GXSetTevColorOp(stage, op, bias, scale, clamp, outReg) API shape exactly),
 * always forcing `terminator` to 0 as part of the write - i.e. this call is
 * what marks a TEV stage "active" in the flush loop's own terminator scan.
 * Dirties tevStageDirtyMask bit `1<<stage` plus the record's own `dirty` bit 1.
 */
void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->terminator != 0 || rec->colorOp != op || rec->colorBias != bias || rec->colorScale != scale || rec->colorClamp != clamp || rec->colorOutReg != outReg) {
        rec->terminator = 0;
        rec->colorOp = (u8) op;
        rec->colorBias = (u8) bias;
        rec->colorScale = (u8) scale;
        rec->colorClamp = (u8) clamp;
        rec->colorOutReg = (u8) outReg;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 1;
    }
}

/**
 * @note Address: 0x80132798
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `colorInA/B/C/D` fields (matches the real
 * GXSetTevColorIn(stage, a, b, c, d) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's own
 * `dirty` bit 2 only when a field actually changes.
 */
void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->colorInA != a || rec->colorInB != b || rec->colorInC != c || rec->colorInD != d) {
        rec->colorInA = (u8) a;
        rec->colorInB = (u8) b;
        rec->colorInC = (u8) c;
        rec->colorInD = (u8) d;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 2;
    }
}

/**
 * @note Address: 0x801326FC
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `alphaOp/alphaBias/alphaScale/
 * alphaClamp/alphaOutReg` fields (matches the real
 * GXSetTevAlphaOp(stage, op, bias, scale, clamp, outReg) API shape exactly),
 * always forcing `pad0A` to 0 as part of the write (not pure padding: it's
 * read as a real "needs init" check here and explicitly cleared).
 * Dirties tevStageDirtyMask bit `1<<stage` plus the record's
 * own `dirty` bit 4.
 */
void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->alphaPreset != 0 || rec->alphaOp != op || rec->alphaBias != bias || rec->alphaScale != scale || rec->alphaClamp != clamp || rec->alphaOutReg != outReg) {
        rec->alphaPreset = 0;
        rec->alphaOp = (u8) op;
        rec->alphaBias = (u8) bias;
        rec->alphaScale = (u8) scale;
        rec->alphaClamp = (u8) clamp;
        rec->alphaOutReg = (u8) outReg;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 4;
    }
}

/**
 * @note Address: 0x80132684
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `alphaInA/B/C/D` fields (matches the real
 * GXSetTevAlphaIn(stage, a, b, c, d) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's own
 * `dirty` bit 8 only when a field actually changes.
 */
void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->alphaInA != a || rec->alphaInB != b || rec->alphaInC != c || rec->alphaInD != d) {
        rec->alphaInA = (u8) a;
        rec->alphaInB = (u8) b;
        rec->alphaInC = (u8) c;
        rec->alphaInD = (u8) d;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 8;
    }
}

/**
 * @note Address: 0x8013261C
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `texCoord`/`texMap`/`channel` fields
 * (matches the real GXSetTevOrder(stage, texCoord, texMap, channel) API
 * shape exactly; `0xFF` for texMap is the SDK's real GX_TEXMAP_NULL
 * sentinel, confirming the match), dirtying tevStageDirtyMask bit
 * `1<<stage` plus the record's own `dirty` bit 0x10 only when a field
 * actually changes. Called from DrawGradientQuad,
 * thp/THPDraw.c (4x), and SetTexturedBlendState.
 */
void SetTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel) {
    UpdateTevOrder(stage, texCoord, texMap, channel);
}

/**
 * @note Address: 0x801325D4
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `channel` field only (the same field
 * SetTevOrder's 4th argument writes), dirtying tevStageDirtyMask bit `1<<stage` plus
 * the record's own `dirty` bit 0x10 (same dirty bit as SetTevOrder) only when
 * the value actually changes. A single-field fast path, always called
 * immediately before FlushChannelState in its 3 real call sites.
 */
void SetTevOrderChannel(s32 stage, s32 channel) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->channel != channel) {
        rec->channel = (u8) channel;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x10;
    }
}

/**
 * @note Address: 0x8013257C
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Sets one TevStageRecord's `rasSwap`/`texSwap` fields (matches the real
 * GXSetTevSwapMode(stage, rasSwap, texSwap) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's
 * own `dirty` bit 0x80 only when a field actually changes.
 */
void SetTevSwapMode(s32 stage, s32 rasSwap, s32 texSwap) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->rasSwap != rasSwap || rec->texSwap != texSwap) {
        rec->rasSwap = (u8) rasSwap;
        rec->texSwap = (u8) texSwap;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x80;
    }
}

/**
 * @note Address: 0x80132510
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Sets a full TexCoordGenRecord (compCode/shapeCode/value, always
 * forcing `mode = 0xFF` - the struct's own documented "disabled"
 * sentinel), dirtying texGenDirtyMask bit `1<<slot` only when any field
 * actually changes. Called from thp/THPDraw.c (twice, slots
 * 0/1) and SetTexturedBlendState.
 */
void DisableTexCoordGen(s32 slot, s32 compCode, s32 shapeCode, s32 value) {
    SetTexCoordGenNoPostMtx(slot, compCode, shapeCode, value);
}

/**
 * @note Address: 0x801324D4
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Sets one TexCoordGenRecord's `value` field, dirtying texGenDirtyMask bit
 * `1<<slot` only when the value actually changes.
 */
void SetTexCoordGenValue(s32 slot, s32 value) {
    RenderState *rs = &g_renderState;
    TexCoordGenRecord *rec = &rs->texGens[slot];

    if (rec->value != value) {
        rec->value = (u8) value;
        rs->texGenDirtyMask |= 1 << slot;
    }
}

/**
 * @note Address: 0x801324AC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Sets the active TexCoordGen count (numTexGens, fed to GXSetNumTexGens by
 * FlushChannelState), dirtying RENDER_DIRTY_TEX_COORD_GEN only when the
 * value actually changes. Called from DrawGradientQuad,
 * thp/THPDraw.c, and SetTexturedBlendState.
 */
void SetTexCoordGenCount(s32 count) {
    UpdateTexCoordGenCount(count);
}

/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets g_renderState.texBindingCache, the base of the message-texture cache
 * (0x24-byte entries, see GetTextureCacheSlot).
 */
void SetTexBindingCacheBase(void *base) {
    g_renderState.texBindingCache = base;
}

/**
 * @note Address: 0x8013248C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets the loaded-texture table SetTexObjByIndex and the draw-item setup
 * look textures up in.
 */
void SetTexObjCache(TexObjCache *cache) {
    g_renderState.texObjCache = cache;
}

/**
 * @note Address: 0x80132290
 * @note Size: 0x1FC
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Stores `mtx` into channel `chan` if it differs from the current matrix,
 * marks the channel in dirtyChannelMask for FlushChannelState, and
 * returns whether it changed. Channels: 0 position (also clears
 * mirrorReflection), 1 normal, 2 projection (caches mtx[2][2] in unk1C4
 * for the depth bias), 3 chanMtx[4], 6-15 texMtx, 0x10-0x23 dttMtx (which
 * also sets its bit in dttMtxDirtyMask and share dirty bit 0x10). Other
 * channels leave `dst` NULL, as in retail.
 */
s32 SetChannelMtx(s32 chan, Mtx44 mtx) {
    f32 *dst = NULL;
    s32 i;

    switch (chan) {
    case 0:
        dst = &g_renderState.chanMtx[0][0][0];
        g_renderState.mirrorReflection = 0;
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                ApplyDepthBias();
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80132090
 * @note Size: 0x200
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * SetChannelMtx for objects that can render mirrored: the position
 * matrix (chan 0) also sets RenderState.mirrorReflection from
 * `mirrored`; every other channel clears it. All of its callers pass
 * chan 0.
 */
s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored) {
    f32 *dst = NULL;
    s32 i;

    g_renderState.mirrorReflection = 0;

    switch (chan) {
    case 0:
        if (mirrored != 0) {
            g_renderState.mirrorReflection = 1;
        }
        dst = &g_renderState.chanMtx[0][0][0];
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                ApplyDepthBias();
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80131F4C
 * @note Size: 0x144
 *
 * Copies channel `chan`'s current matrix (see SetChannelMtx) into `out`.
 * @note Match: 100%
 */
void GetChannelMtx(s32 chan, Mtx44 out) {
    Mtx44 *src = NULL;

    switch (chan) {
    case 0:
        src = &g_renderState.chanMtx[0];
        break;
    case 1:
        src = &g_renderState.chanMtx[1];
        break;
    case 2:
        src = &g_renderState.chanMtx[3];
        break;
    case 3:
        src = &g_renderState.chanMtx[4];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            src = &g_renderState.texMtx[chan - 6];
        } else if (chan >= 0x10 && chan <= 0x23) {
            src = &g_renderState.dttMtx[chan - 0x10];
        }
        break;
    }
    *(AlignedMtx44 *) out = *(AlignedMtx44 *) src;
}

/**
 * @note Address: 0x80131BFC
 * @note Size: 0x350
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 11 (rawdiff)
 *
 * Loads light `index` from `desc` and turns it on. Point lights get
 * GX distance attenuation from `range`, spot lights `desc`'s attenuation
 * and a cos^2 cone of `spotAngle`, and directional lights either act as a
 * specular light (flags bit 2) or sit 2^20 units back along their
 * direction. Then UpdateLightView takes it into camera space.
 */
void SetLight(s32 index, LightDesc *desc) {
    RenderState *rs = &g_renderState;
    s32 bit = 1 << index;
    LightRecord *rec;

    DisableLight(index);
    rs->lightEnableMask |= bit;
    rec = &rs->lights[index];
    rec->unk1C = 0;

    switch (desc->type) {
    case 1:
        rec->flags = desc->flags & 7;
        rec->pos = desc->pos;
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        NormalizeVec3Into(&rec->dir, &desc->dir);
        GXInitLightAttnA(&rec->obj, 0.0f, 0.0f, 1.0f);
        GXInitLightDistAttn(&rec->obj, desc->range / 2.0f, 0.25f, GX_DA_STEEP);
        rec->type = 1;
        break;
    case 2:
        rec->pos = desc->pos;
        NormalizeVec3Into(&rec->dir, &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        GXInitLightAttnK(&rec->obj, desc->attnK[0], desc->attnK[1], desc->attnK[2]);
        GXInitLightSpot(&rec->obj, 180.0f * desc->spotAngle / PI_F, GX_SP_COS2);
        rec->flags = desc->flags & 7;
        rec->type = 2;
        break;
    case 3:
        NormalizeVec3Into(&rec->dir, &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        if (!(desc->flags & 4)) {
            GXInitLightAttnK(&rec->obj, 1.0f, 0.0f, 0.0f);
            GXInitLightAttnA(&rec->obj, 1.0f, 0.0f, 0.0f);
        }
        rec->flags = desc->flags & 7;
        rec->type = 3;
        break;
    }

    GXInitLightColor(&rec->obj, desc->color);
    rs->lightRequestMask |= bit;
    UpdateLightView(index);
}

/**
 * @note Address: 0x80131B40
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Turns off all 8 hardware lights.
 */
void ClearLights(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (rs->lightEnableMask & (1 << i)) {
            DisableLight(i);
        }
    }
}

/* Takes light `index` into camera space and marks it for reloading. */
static void UpdateLightView(s32 index) {
    RenderState *rs = &g_renderState;
    LightRecord *rec = &rs->lights[index];
    s32 bit = 1 << index;

    LoadLightViewSpace(rec);
    rs->lightMaskDirty |= bit;
    rs->appliedLightMask &= ~bit;
}

/* real global, size 0x1420, confirmed via disasm (g_renderState) - shared by
 * BindTextTexture (0x801307D0) too, not yet independently landed */

/**
 * @note Address: 0x80131940
 * @note Size: 0x200
 * @note Match: 100%
 *
 * Genuine MWCC varargs function (real __va_arg runtime call, va_list's
 * initial gpr=2 matches the 2 named params). Selectively updates the
 * per-channel record for `chan` (a 13-byte-stride entry at
 * g_renderState+0x4D8+chan*0xD: 5 packed bytes at offsets 0-4, then 2
 * unaligned u32 words at offsets 5 and 9) - `fieldMask` bit N (N=0..6)
 * gates whether the Nth optional vararg is read and, if it differs from
 * the record's current value, written and OR'd into a per-channel dirty
 * bit (0x10 << chan). Any channel that actually changed has its dirty bit
 * OR'd into the shared RenderState.pendingRenderFlags word (+0x6B0).
 */
void SetChannelParams(s32 chan, u32 fieldMask, ...) {
    ChannelCtrlRecord *record = &g_renderState.channelCtrl[chan];
    u32 changed = 0;
    u32 chanBit = 0x10 << chan;
    va_list args;

    va_start(args, fieldMask);

    if (fieldMask & 1) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->enable) {
            record->enable = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 2) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->ambSrc) {
            record->ambSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 4) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->ambColor) {
            *(u32 *) &record->ambColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 8) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->matSrc) {
            record->matSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x10) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->matColor) {
            *(u32 *) &record->matColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x20) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->diffFn) {
            record->diffFn = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x40) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->attnFn) {
            record->attnFn = val;
            changed |= chanBit;
        }
    }

    g_renderState.pendingRenderFlags |= changed;
}

/**
 * @note Address: 0x8013148C
 * @note Size: 0x4B4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 5 (rawdiff)
 *
 * Binds draw item `item`'s texture to texture map `texSlot`: refreshes the
 * cached texture object's wrap/LOD settings and marks the slot dirty when
 * the binding changed, then sets up the slot's texgen by the high nibble of
 * item->texGenMode: 0x20 leaves it alone, 0 is a plain TEX0+n texgen, and
 * 0x10/0x30 build a view-space reflection texture matrix (rotated onto
 * g_texIdentityMtx's third row) with a normal-based texgen. Returns `texSlot`.
 * `itemIndex` is passed by both callers but unused.
 */
s32 BindDrawItemTexture(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s32 texSlot, DrawItemList *list) {
    TexObjCacheEntry *tex = GetTexCacheEntryPtr(g_renderState.texObjCache, item->unk8);
    s32 changed = 0;
    u8 mode;
    s32 hiNibble, loNibble;

    if (tex->wrapS != item->wrapS || tex->wrapT != item->wrapT) {
        tex->wrapS = item->wrapS;
        tex->wrapT = item->wrapT;
        GXInitTexObjWrapMode(&tex->texObj, item->wrapS, item->wrapT);
        changed = 1;
    }
    if (tex->minFilt != item->minFilt || tex->magFilt != item->magFilt || tex->lodBias != item->lodBias || tex->maxAniso != item->maxAniso) {
        tex->minFilt = item->minFilt;
        tex->magFilt = item->magFilt;
        tex->lodBias = item->lodBias;
        tex->maxAniso = item->maxAniso;
        GXInitTexObjLOD(&tex->texObj, item->minFilt, item->magFilt, tex->minLod, tex->maxLod, item->lodBias, tex->biasClamp, tex->doEdgeLod, item->maxAniso);
        changed = 1;
    }
    if (changed != 0 || rs->texObjs[texSlot] != tex) {
        rs->texObjDirtyMask |= 1 << texSlot;
        rs->texObjs[texSlot] = tex;
    }

    mode = item->texGenMode;
    hiNibble = mode & 0xF0;
    loNibble = mode & 0xF;
    switch (hiNibble) {
    case 0x20:
        break;
    case 0: {
        s32 bit = 1 << texSlot;

        if (rs->unk6EB & bit) {
            rs->unk6EB &= ~bit;
        }
        SetTexCoordGenNoPostMtx(texSlot, GX_TG_MTX3x4, GX_TG_TEX0 + loNibble, GX_IDENTITY);
        break;
    }
    case 0x30:
    case 0x10: {
        s32 bit = 1 << texSlot;
        AlignedMtx44 texMtx;

        rs->unk6EB |= bit;
        if (rs->dirtyChannelMask & 3) {
            ConcatMtx44(rs->chanMtx[2], rs->chanMtx[0], rs->chanMtx[1]);
        }
        texMtx = *(AlignedMtx44 *) rs->chanMtx[2];
        texMtx.m[3][0] = 0.0f;
        texMtx.m[3][1] = 0.0f;
        texMtx.m[3][2] = 0.0f;
        if (list->unk1C & 0x2000) {
            Vec axis;
            Vec dir;
            f32 gate;

            TransformPoint(&dir, &rs->unk1410, rs->chanMtx[2]);
            NormalizeVec3(&dir);
            gate = DotVec(&dir, (Vec *) g_texIdentityMtx[2]);
            if (gate < 1.0f) {
                AlignedMtx44 reflected;
                f32 angle;

                CrossVec(&dir, (Vec *) g_texIdentityMtx[2], &axis);
                angle = GetReflectionAngle(gate);
                AxisAngleToMtx44(reflected.m, &axis, angle);
                ConcatMtx44(texMtx.m, texMtx.m, reflected.m);
            }
        }
        SetChannelMtx(texSlot + 6, texMtx.m);

        memset(&texMtx, 0, sizeof(texMtx));
        texMtx.m[0][0] = 0.5f;
        texMtx.m[1][1] = -0.5f;
        texMtx.m[3][1] = 0.5f;
        texMtx.m[3][0] = 0.5f;
        texMtx.m[3][2] = 1.0f;
        texMtx.m[3][3] = 1.0f;
        SetChannelMtx(texSlot + 0x10, texMtx.m);

        SetTexCoordGenPostMtx(texSlot, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX0 + texSlot * 3, GX_TRUE, GX_PTTEXMTX0 + texSlot * 3);
        break;
    }
    }
    return texSlot;
}

/**
 * @note Address: 0x80130930
 * @note Size: 0xB5C
 * @note Match: 99.97% (fuzzy) 7 (objcmp) 7 (rawdiff)
 *
 * Configures the lighting channels, TEV stages, texture maps and blend state
 * for a draw-item list; called from SetDrawItemList and BindTextTexture when
 * the active list changes (rs is &g_renderState at every call site).
 * Lights pick GX_COLOR0/GX_COLOR1 channel masks; each item gets a TEV stage
 * (color/alpha presets from item->type/unk4 plus remaps), and items with a
 * texture a texture slot via BindDrawItemTexture. An item of type 0x16 is an
 * indirect-texture item: it sets up an indirect stage for the TEV stage the
 * next item uses. Texture maps past the last used slot are unbound.
 *
 * The cached-setter inlines above (UpdateTevOrder, UpdateTevIndirect, ...)
 * are what retail inlined here: their int params give the signed compares.
 * The chained zero assignments (`rs->indStageMask = itemIndex = maxTexSlot = 0`,
 * `indStage = regMatChans = 0`, `stage = itemIndex`) hide the loop's start
 * values, so its pointer inductions are set up from those registers.
 *
 * NonMatching: register numbering only. The zero-init'd maxTexSlot/itemIndex/
 * regMatChans rotate across r20/r26/r31 (retail r26/r31/r20) while the
 * free-register set matches retail, so it is a pure allocator preference;
 * declaration order, s32-vs-int, and init-at-declaration do not move it, and
 * the permuter's isolated compile re-homes `list` to r31 and diverges, so it
 * cannot target this.
 */
void ApplyDrawItemList(RenderState *rs, DrawItemList *list) {
    s32 bit;
    s32 lightMask;
    LightRecord *light;
    s32 color0Lights;
    s32 color1Lights;
    s32 ambient;
    s32 attnFn;
    u32 matSrc;
    s32 itemIndex;
    s32 stage;
    s32 regMatChans;
    s32 maxTexSlot;
    s32 texSlot;
    s32 indStage;
    s32 usesTevColor0;
    DrawItemRecord *item;
    s32 pendingTexMtx;
    s32 slot;

    attnFn = GX_AF_NONE;
    color0Lights = 0;
    ambient = 0;
    light = rs->lights;
    color1Lights = 0;
    rs->unk1CC = 1;
    matSrc = ((list->unk1C & 0x800) | 0x1000) != 0;
    if (rs->lightingEnabled != 0) {
        lightMask = rs->lightRequestMask;
    } else {
        lightMask = 0;
    }
    for (bit = 1; lightMask != 0 && bit < 0x100; bit <<= 1, light++) {
        if (lightMask & bit) {
            u16 flags = light->flags;

            if (flags & 1) {
                ambient += light->unk1C;
            }
            switch (light->type) {
            case 3:
                if (flags & 4) {
                    attnFn = GX_AF_SPEC;
                }
                color0Lights |= bit;
                break;
            case 1:
                color0Lights |= bit;
                attnFn = GX_AF_SPOT;
                break;
            case 2:
                color1Lights |= bit;
                break;
            }
            lightMask &= ~bit;
        }
    }
    if (color0Lights != 0) {
        SetChannelParams(GX_COLOR0, 0x7F, color0Lights, GX_SRC_REG, ambient, matSrc, list->defaultChanColor.packed, GX_DF_CLAMP, attnFn);
        if (color1Lights != 0) {
            SetChannelParams(GX_COLOR1, 0x7F, color1Lights, GX_SRC_REG, ambient, matSrc, list->defaultChanColor.packed, GX_DF_SIGN, GX_AF_SPOT);
        }
    } else if (color1Lights != 0) {
        SetChannelParams(GX_COLOR0, 0x7F, color1Lights, GX_SRC_REG, ambient, matSrc, list->defaultChanColor.packed, GX_DF_SIGN, GX_AF_SPOT);
    } else {
        SetChannelParams(GX_COLOR0, 1, FALSE);
        SetChannelParams(GX_ALPHA0, 1, FALSE);
        if (matSrc == GX_SRC_VTX) {
            SetChannelParams(GX_COLOR0, 8, GX_SRC_VTX);
        }
    }

    rs->indStageMask = itemIndex = maxTexSlot = 0;
    indStage = regMatChans = 0;
    texSlot = 0;
    usesTevColor0 = FALSE;
    if (list->itemCount == 0) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        UpdateTexCoordGenCount(0);
        rs->texObjs[0] = NULL;
        SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3);
        SetTevDirect(0);
        UpdateTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        if (!(list->unk1C & 0x1800)) {
            regMatChans |= 1;
        }
        stage = 1;
        rs->drawListNumTexGens = 0;
    } else {
        item = list->items;
        for (stage = itemIndex; itemIndex < list->itemCount; stage++, itemIndex++, item++) {
            s32 channel = GX_COLOR_NULL;

            if (item->type == 0x16) {
                s32 usedSlot;

                UpdateTevIndirect(stage, indStage, GX_ITF_8, GX_ITB_STU, GX_ITM_0 + indStage, GX_ITW_OFF, GX_ITW_OFF, FALSE, FALSE,
                                  GX_ITBA_OFF);
                {
                    f32 m00 = item->unk18;
                    f32 m01 = item->unk20;
                    f32 m10 = item->unk1C;
                    f32 m11 = -item->unk24;

                    UpdateIndTexMtx(GX_ITM_0 + indStage, m00, m01, 0.0f, m10, m11, 0.0f, 0);
                }
                usedSlot = BindDrawItemTexture(rs, itemIndex, item, texSlot, list);
                UpdateIndTexOrder(indStage, texSlot, texSlot);
                UpdateIndTexCoordScale(indStage, GX_ITS_1, GX_ITS_1);
                if (maxTexSlot < usedSlot) {
                    maxTexSlot = usedSlot;
                }
                itemIndex++;
                texSlot++;
                indStage++;
                if (itemIndex >= list->itemCount) {
                    break;
                }
                item++;
            } else {
                SetTevDirect(stage);
            }

            if (item->type == 0) {
                SetSlotOption(stage, SLOT_OPTION_COLOR_PRESET, 4);
                SetSlotOption(stage, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
                SetSlotOption(stage, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 1);
                if (stage == 0) {
                    channel = GX_COLOR0A0;
                    if (!(list->unk1C & 0x1800)) {
                        regMatChans |= 1;
                    }
                }
            } else {
                u8 texcSel;

                SetSlotOption(stage, SLOT_OPTION_COLOR_PRESET, item->type);
                SetSlotOption(stage, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, item->unk1);
                SetSlotOption(stage, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, item->unk2);
                texcSel = item->unk1;
                if (texcSel == 0 || item->unk2 == 0 || (stage == 0 && (texcSel == 1 || item->unk2 == 1))) {
                    channel = GX_COLOR0A0;
                    if (!(list->unk1C & 0x1800)) {
                        regMatChans |= 1;
                    }
                }
                if (texcSel == 3 || item->unk2 == 3) {
                    usesTevColor0 = TRUE;
                }
            }
            if (item->unk4 == 0) {
                SetSlotOption(stage, SLOT_OPTION_ALPHA_PRESET, 2);
                SetSlotOption(stage, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
            } else {
                u8 texaSel;

                SetSlotOption(stage, SLOT_OPTION_ALPHA_PRESET, item->unk4);
                SetSlotOption(stage, SLOT_OPTION_REMAP_ALPHA_TEXA, item->unk5);
                SetSlotOption(stage, SLOT_OPTION_REMAP_ALPHA_APREV, item->unk6);
                texaSel = item->unk5;
                if (texaSel == 0 || item->unk6 == 0 || (stage == 0 && (texaSel == 1 || item->unk6 == 1))) {
                    channel = GX_COLOR0A0;
                    if (!(list->unk1C & 0x1800)) {
                        regMatChans |= 2;
                    }
                }
                if (texaSel == 3 || item->unk6 == 3) {
                    usesTevColor0 = TRUE;
                }
            }
            if (item->unk8 >= 0) {
                s32 usedSlot = BindDrawItemTexture(rs, itemIndex, item, texSlot, list);

                UpdateTevOrder(stage, texSlot, texSlot, channel);
                if (maxTexSlot < usedSlot) {
                    maxTexSlot = usedSlot;
                }
                texSlot++;
            } else {
                UpdateTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, channel);
            }
        }
        UpdateTexCoordGenCount(texSlot);
        rs->drawListNumTexGens = maxTexSlot + 1;
    }
    if (stage < 0x10) {
        SetSlotOption(stage, SLOT_OPTION_COLOR_PRESET, 1);
        SetSlotOption(stage, SLOT_OPTION_ALPHA_PRESET, 1);
    }

    /* Unbind the texture maps past the last one used, resetting the
     * texture matrix and texgen of each that BindDrawItemTexture gave one. */
    pendingTexMtx = g_renderState.unk6EB;
    for (slot = texSlot; slot < 8; slot++) {
        if (g_renderState.texObjs[slot] != NULL) {
            SetTexObj(slot, NULL);
            bit = 1 << slot;
            if (pendingTexMtx & bit) {
                SetChannelMtx(slot + 6, g_texIdentityMtx);
                SetChannelMtx(slot + 0x10, g_texIdentityMtx);
                SetTexCoordGenNoPostMtx(slot, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY);
                pendingTexMtx &= ~bit;
            }
        }
    }
    g_renderState.unk6EB = pendingTexMtx;

    if (usesTevColor0 != FALSE) {
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, list->unk18);
    }
    if (list->unk1C & 0x10) {
        s32 factor;

        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        factor = list->blendFactors >> 4;
        if (factor == 0) {
            factor = GX_BL_SRCALPHA;
        }
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, factor);
        factor = list->blendFactors & 0xF;
        if (factor == 0) {
            factor = GX_BL_INVSRCALPHA;
        }
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, factor);
        if (!(list->unk1C & 0x400)) {
            regMatChans |= 2;
        }
    } else {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    }
    if (list->unk1C & 0x20) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (!(list->unk1C & 0x400)) {
            regMatChans |= 2;
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 0);
    } else {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    }
    if (regMatChans & 1) {
        SetChannelParams(GX_COLOR0, 0x18, GX_SRC_REG, list->defaultChanColor.packed);
    }
    if (regMatChans & 2) {
        SetChannelParams(GX_ALPHA0, 0x18, GX_SRC_REG, list->defaultChanColor.packed);
    }
}

/**
 * @note Address: 0x801307D0
 * @note Size: 0x160
 * @note Match: 100%
 *
 * Binds text texture `texId` for drawing, unless it's already bound. A
 * negative id unbinds it and restores the untextured slot setup;
 * otherwise the id's draw-item list is looked up in the texture binding
 * cache and, if present, set up with ApplyDrawItemList.
 */
void BindTextTexture(s32 texId) {
    RenderState *rs = &g_renderState;

    if (rs->cachedTextureId == texId) {
        return;
    }

    if (texId < 0) {
        rs->cachedTextureId = (u16) -1;
        rs->drawItemList = NULL;
        SetUntexturedSlots();
    } else {
        void *slot;

        rs->cachedTextureId = (u16) texId;
        slot = GetTextureCacheSlot(rs->texBindingCache, texId);
        rs->drawItemList = slot;
        if (slot != NULL) {
            ApplyDrawItemList(rs, slot);
        }
    }
}

/**
 * @note Address: 0x8013069C
 * @note Match: 100%
 *
 * A "draw item list changed" handler: when RenderState.drawItemList
 * actually changes, invalidates the cached bound text-texture ID
 * (cachedTextureId = 0xFFFF) and either re-runs the draw-item-list setup
 * (ApplyDrawItemList) for a non-NULL list, or resets a fixed default slot
 * configuration (11 SetSlotOption calls) when cleared to NULL.
 */
void SetDrawItemList(void *list) {
    if (g_renderState.drawItemList != list) {
        g_renderState.drawItemList = list;
        g_renderState.cachedTextureId = 0xFFFF;
        if (list != NULL) {
            ApplyDrawItemList(&g_renderState, list);
            return;
        }
        SetUntexturedSlots();
    }
}

/* Re-applies the depth bias to the projection matrix's z-scale. */
static void ApplyDepthBias(void) {
    g_renderState.chanMtx[3][2][2] = g_renderState.unk1C4 + g_renderState.depthBiasRaw;
}

/**
 * @note Address: 0x80130614
 * @note Match: 100%
 *
 * Binds texObjCache entry `texCacheIndex` to texture map `slot`, or
 * unbinds the slot for a negative index. Like SetTexObj it returns the
 * bound entry, but the unbind path has no return statement (an oversight
 * in the original; no caller reads the result). Retail's codegen shows
 * both: it keeps r3 free for a return value through the unbind path, and
 * `return texObj` costs nothing because the entry is already in r3.
 */
TexObjCacheEntry *SetTexObjByIndex(s32 slot, s32 texCacheIndex) {
    RenderState *rs = &g_renderState;

    if (texCacheIndex >= 0) {
        TexObjCacheEntry *texObj = GetTexCacheEntryPtr(g_renderState.texObjCache, texCacheIndex);

        if (rs->texObjs[slot] != texObj) {
            rs->texObjs[slot] = texObj;
            rs->texObjDirtyMask |= (1 << slot);
        }
        return texObj;
    } else {
        g_renderState.texObjs[slot] = NULL;
    }
}

/**
 * @note Address: 0x801305D8
 * @note Match: 100%
 *
 * Binds `texObj` to texture map `slot` (loaded by FlushChannelState),
 * marking the slot dirty if the binding changed.
 */
TexObjCacheEntry *SetTexObj(s32 slot, TexObjCacheEntry *texObj) {
    RenderState *rs = &g_renderState;

    if (rs->texObjs[slot] != texObj) {
        TexObjCacheEntry **texObjs = rs->texObjs;

        texObjs[slot] = texObj;
        rs->texObjDirtyMask |= 1 << slot;
    }
    return texObj;
}

/**
 * @note Address: 0x80130504
 * @note Match: 100%
 *
 * The cached GXSetVtxDesc + GXSetVtxAttrFmt: records vertex format
 * `fmt`'s type and format for `attr`, and marks the format dirty for
 * FlushChannelState if anything changed. GX_NONE disables the attribute.
 */
void SetVtxAttr(s32 fmt, GXAttr attr, GXAttrType type, GXCompCnt compCnt, GXCompType compType, u8 frac) {
    VtxAttrRecord *attrRecord = &g_renderState.vtxDescs[fmt].attrs[attr - GX_VA_POS];

    if (attrRecord->type != (u8) type || attrRecord->compCnt != (u8) compCnt || attrRecord->compType != (u8) compType || attrRecord->frac != frac) {
        s32 bit = 1 << (attr - GX_VA_POS);

        g_renderState.vtxDescs[fmt].dirtyMask |= bit;
        if (type == GX_NONE) {
            g_renderState.vtxDescs[fmt].enableMask &= ~bit;
        } else {
            g_renderState.vtxDescs[fmt].enableMask |= bit;
        }
        attrRecord->type = type;
        attrRecord->compCnt = compCnt;
        attrRecord->compType = compType;
        attrRecord->frac = frac;
        g_renderState.vtxDescDirtyMask |= (1 << fmt);
    }
}

/**
 * @note Address: 0x8013048C
 * @note Match: 100%
 *
 * The cached GXClearVtxDesc: disables every attribute of vertex format
 * `fmt` and marks it dirty for FlushChannelState.
 */
void ClearVtxDesc(s32 fmt) {
    VtxDescRecord *record = &g_renderState.vtxDescs[fmt];

    record->enableMask = 0;
    record->dirtyMask = 0xFFF;
    memset(record->attrs, 0, sizeof(record->attrs));
    g_renderState.vtxDescDirtyMask |= (1 << fmt);
}

/**
 * @note Address: 0x8012F734
 * @note Size: 0xD58 (real ~975-instruction function)
 * @note Match: 99.84% (fuzzy) 32 (objcmp) 32 (rawdiff)
 *
 * The real "apply every pending GX state change" pass - called right
 * before actual draw calls throughout the message/UI rendering path.
 * Walks every dirty mask SetRenderOption/SetChannelParams/
 * SetVtxAttr/ClearVtxDesc queue up and issues the
 * matching real GX call, clearing each dirty bit as it's consumed:
 *
 *  - dirtyChannelMask: bits 1-2 -> position/normal matrix reload (with a
 *    mirror-reflection variant gated by mirrorReflection); bit 4 ->
 *    GXSetProjection (the SAME bit RenderOptionCode 0x2F/DEPTH_BIAS ORs
 *    in - depth bias is implemented as part of the projection setup);
 *    bits 0x40-0x2000 -> GXLoadTexMtxImm over texMtx[] (GX_TEXMTX0-9);
 *    bit 0x10000 -> GXLoadTexMtxImm over dttMtx[] (GX_PTTEXMTX0-19) driven
 *    by its own dttMtxDirtyMask; bit 0x20 -> viewport (jittered when
 *    renderMode.field_rendering is set).
 *  - indMtxDirtyMask -> GXSetIndTexMtx over indMtx[].
 *  - lightMaskDirty -> GXLoadLightObjImm loop: appliedLightMask =
 *    lightingEnabled ? (lightEnableMask & lightRequestMask) : 0, only
 *    re-flushed if that differs from the previous appliedLightMask.
 *  - pendingRenderFlags (RENDER_DIRTY_* bits); its bits 0x10-0x80 (one
 *    per channel) drive GXSetChanCtrl/AmbColor/MatColor from
 *    channelCtrl[] once the TEV stages are flushed.
 *  - texGenDirtyMask -> per-texgen GXSetTexCoordGen2 partial update.
 *  - indStageMask vs appliedIndStageMask -> GXSetNumIndStages(popcount).
 *  - texObjDirtyMask -> GXLoadTexObj over texObjs[].
 *  - tevStageDirtyMask -> the tevStages[] table, each with its own dirty
 *    sub-bits driving GXSetTevColorOp/ColorIn/AlphaOp/AlphaIn/Order/
 *    KColorSel/KAlphaSel/SwapMode plus up to 4 GXSetTevIndirect calls;
 *    GXSetNumTevStages only when numTevStages changes.
 *  - vtxDescDirtyMask -> the vtxDescs[] table.
 *
 * Takes no arguments, confirmed via every real call site.
 *
 * Most loops keep their own block-scoped counter; `i` (texture matrices,
 * texture objects, vertex formats), `bits` (the texture-matrix bit, then
 * pendingRenderFlags) and texObjMask are function-scope, which is what
 * retail's register assignment shows.
 *
 * NonMatching: register allocation only (chanFlags swaps registers with
 * stageCount and the swap-table bit).
 */
void FlushChannelState(void) {
    u32 chanFlags;
    RenderState *rs = &g_renderState;
    s32 i;
    u32 dirty;
    u32 bits;
    AlignedMtx44 mtx;
    u32 texObjMask;

    dirty = rs->dirtyChannelMask;
    if (dirty != 0) {
        if (dirty & 3) {
            ConcatMtx44(rs->chanMtx[2], rs->chanMtx[0], rs->chanMtx[1]);
            TransposeMtx44(mtx.m, rs->chanMtx[2]);
            mtx.m[2][0] = -mtx.m[2][0];
            mtx.m[2][1] = -mtx.m[2][1];
            mtx.m[2][2] = -mtx.m[2][2];
            mtx.m[2][3] = -mtx.m[2][3];
            GXLoadPosMtxImm(mtx.m, 0);
            if (rs->mirrorReflection != 0) {
                InverseAffineMtx44(mtx.m, rs->chanMtx[2]);
                mtx.m[2][0] = -mtx.m[2][0];
                mtx.m[2][1] = -mtx.m[2][1];
                mtx.m[2][2] = -mtx.m[2][2];
                mtx.m[2][3] = -mtx.m[2][3];
                mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = mtx.m[3][3] = 0.0f;
            }
            GXLoadNrmMtxImm(mtx.m, 0);
            GXSetCurrentMtx(0);
            dirty &= ~3;
        }
        if (dirty & 4) {
            if (-1.0f == rs->chanMtx[3][3][2]) {
                GXSetProjection(rs->chanMtx[3], 0);
            } else {
                GXSetProjection(rs->chanMtx[3], 1);
            }
            dirty &= ~4;
        }
        {
            u32 texMtxFlags = dirty & 0x7FC0;

            if (texMtxFlags != 0) {
                dirty ^= texMtxFlags;
                for (i = 0; texMtxFlags != 0 && i < 0xA; i++) {
                    bits = 1 << (i + 6);
                    if (texMtxFlags & bits) {
                        TransposeMtx44(mtx.m, rs->texMtx[i]);
                        GXLoadTexMtxImm(mtx.m, GX_TEXMTX0 + i * 3, 0);
                        texMtxFlags &= ~bits;
                    }
                }
            }
        }
        if (dirty & 0x10000) {
            s32 dttIdx;
            u32 dttFlags = rs->dttMtxDirtyMask;

            dirty &= ~0x10000;
            rs->dttMtxDirtyMask = dttIdx = 0;
            for (; dttFlags != 0 && dttIdx < 0x14; dttIdx++) {
                if (dttFlags & 1) {
                    TransposeMtx44(mtx.m, rs->dttMtx[dttIdx]);
                    GXLoadTexMtxImm(mtx.m, GX_PTTEXMTX0 + dttIdx * 3, 0);
                }
                dttFlags >>= 1U;
            }
        }
        if (dirty & 0x20) {
            /* GXSetViewportJitter vertically offsets the projection per
             * VIGetNextField()'s odd/even field for interlaced output. */
            if (rs->renderMode.field_rendering != 0) {
                u32 field = VIGetNextField();
                GXSetViewportJitter(rs->viewportX, rs->viewportY, rs->viewportWidth, rs->viewportHeight, rs->viewportNear, rs->viewportFar, field);
            } else {
                GXSetViewport(rs->viewportX, rs->viewportY, rs->viewportWidth, rs->viewportHeight, rs->viewportNear, rs->viewportFar);
            }
        }
        rs->dirtyChannelMask = 0;
    }

    {
        s32 mtxIdx;
        u32 indMtxFlags = rs->indMtxDirtyMask;

        if (indMtxFlags != 0) {
            IndTexMtxRecord *indMtx = rs->indMtx;

            mtxIdx = 1;
            while (indMtxFlags != 0) {
                if (indMtxFlags & 1) {
                    s32 scaleExp = indMtx->scaleExp;

                    GXSetIndTexMtx(mtxIdx, indMtx->mtx, scaleExp);
                }
                if (mtxIdx & 3) {
                    indMtx += 1;
                }
                indMtxFlags >>= 1;
                mtxIdx += 1;
            }
            rs->indMtxDirtyMask = 0;
        }
    }

    if (rs->lightMaskDirty != 0) {
        s32 light;
        u32 bit;
        u32 appliedMask;

        if (rs->lightingEnabled != 0) {
            appliedMask = rs->lightEnableMask & rs->lightRequestMask;
        } else {
            appliedMask = 0;
        }
        if (appliedMask != rs->appliedLightMask) {
            rs->appliedLightMask = appliedMask;
            if (appliedMask != 0) {
                bit = 1;
                for (light = 0; appliedMask != 0 && light < 8; light++) {
                    if (appliedMask & bit) {
                        GXLoadLightObjImm(&rs->lights[light].obj, (GXLightID) bit);
                        appliedMask &= ~bit;
                    }
                    bit *= 2;
                }
            }
        }
        rs->lightMaskDirty = 0;
    }

    bits = rs->pendingRenderFlags;
    chanFlags = bits & 0xF0;
    if (bits & 0xFFFFFF0F) {
        if (bits & RENDER_DIRTY_Z_MODE) {
            if (rs->zCompareEnable == 0) {
                GXSetZMode(GX_FALSE, GX_ALWAYS, rs->zUpdateEnable);
            } else {
                GXSetZMode(GX_TRUE, rs->zCompareFunc, rs->zUpdateEnable);
            }
        }
        if (bits & RENDER_DIRTY_CULL_MODE) {
            GXSetCullMode(rs->cullModeValue);
        }
        if (bits & RENDER_DIRTY_CLIP_MODE) {
            GXSetClipMode(rs->clipModeValue);
        }
        if (bits & RENDER_DIRTY_ALPHA_COMPARE) {
            if (rs->alphaCompareEnable != 0) {
                GXSetAlphaCompare(rs->alphaCompareComp0, rs->alphaCompareRef0, rs->alphaCompareOp, rs->alphaCompareComp1, rs->alphaCompareRef1);
            } else {
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            }
        }
        if (bits & RENDER_DIRTY_BLEND_MODE) {
            if (rs->blendEnable == 0) {
                GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
            } else {
                GXSetBlendMode(rs->blendType, rs->blendSrcFactor & 7, rs->blendDstFactor & 7, rs->blendLogicOp);
            }
        }
        if (bits & RENDER_DIRTY_Z_COMP_LOC) {
            GXSetZCompLoc(rs->zCompLoc);
        }
        if (bits & RENDER_DIRTY_FOG) {
            if (rs->fogEnable != 0) {
                GXSetFog(rs->fogType, rs->fogStartZ, rs->fogEndZ, rs->fogNearZ, rs->fogFarZ, *(GXColor *) &rs->fogColor);
            } else {
                GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, *(GXColor *) &rs->fogColor);
            }
        }
        if (bits & 0x1E00) {
            if (bits & RENDER_DIRTY_TEV_COLOR0) {
                GXSetTevColor(GX_TEVREG0, rs->tevColorCache[0]);
            }
            if (bits & (RENDER_DIRTY_TEV_COLOR0 << 1)) {
                GXSetTevColor(GX_TEVREG1, rs->tevColorCache[1]);
            }
            if (bits & (RENDER_DIRTY_TEV_COLOR0 << 2)) {
                GXSetTevColor(GX_TEVREG2, rs->tevColorCache[2]);
            }
            if (bits & (RENDER_DIRTY_TEV_COLOR0 << 3)) {
                GXSetTevColor(GX_TEVPREV, rs->tevColorCache[3]);
            }
        }
        if (bits & 0x1E000) {
            if (bits & RENDER_DIRTY_TEV_KCOLOR0) {
                GXSetTevKColor(GX_KCOLOR0, rs->tevKColorCache[0]);
            }
            if (bits & (RENDER_DIRTY_TEV_KCOLOR0 << 1)) {
                GXSetTevKColor(GX_KCOLOR1, rs->tevKColorCache[1]);
            }
            if (bits & (RENDER_DIRTY_TEV_KCOLOR0 << 2)) {
                GXSetTevKColor(GX_KCOLOR2, rs->tevKColorCache[2]);
            }
            if (bits & (RENDER_DIRTY_TEV_KCOLOR0 << 3)) {
                GXSetTevKColor(GX_KCOLOR3, rs->tevKColorCache[3]);
            }
        }
        if (bits & RENDER_DIRTY_SCISSOR_OFFSET) {
            GXSetScissorBoxOffset(rs->scissorOffsetX, rs->scissorOffsetY);
        }
        if (bits & RENDER_DIRTY_TEX_COORD_GEN) {
            s32 gen;
            TexCoordGenRecord *p = rs->texGens;

            for (gen = 0; gen < rs->numTexGens; gen++, p++) {
                if (p->mode == 0xFF) {
                    GXSetTexCoordGen2(gen, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                } else {
                    GXSetTexCoordGen2(gen, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                }
            }
            rs->texGenDirtyMask = 0;
            GXSetNumTexGens(rs->numTexGens);
        }
        if (bits & RENDER_DIRTY_Z_TEXTURE) {
            GXSetZTexture(rs->zTexFmt, rs->zTexOp, rs->zTexBias);
        }
        {
            s32 table;
            u32 swapMask = bits & 0x3C000000;

            if (swapMask != 0) {
                for (table = 0; table < 4 && swapMask != 0; table++) {
                    u32 bit = RENDER_DIRTY_TEV_SWAP0 << table;

                    if (swapMask & bit) {
                        GXSetTevSwapModeTable(table, rs->tevSwapTables[table].red, rs->tevSwapTables[table].green,
                                              rs->tevSwapTables[table].blue, rs->tevSwapTables[table].alpha);
                        swapMask &= ~bit;
                    }
                }
            }
        }
        {
            IndTexOrderRecord *order;
            u32 orderMask;
            s32 indStage;

            if ((orderMask = bits & 0x03C00000) != 0) {
                orderMask >>= 0x16;
                for (indStage = 0; indStage < 4 && orderMask != 0; indStage++) {
                    if (orderMask & 1) {
                        order = &rs->indTexOrder[indStage];
                        GXSetIndTexOrder(indStage, order->texCoord, order->texMap);
                        GXSetIndTexCoordScale(indStage, order->sScale, order->tScale);
                    }
                    orderMask >>= 1;
                }
            }
        }
        rs->pendingRenderFlags = 0;
    }

    /* TexCoordGen partial-update path - separate from the
     * RENDER_DIRTY_TEX_COORD_GEN full reload above, driven by its own
     * persistent texGenDirtyMask rather than a one-shot dirty bit. */
    {
        TexCoordGenRecord *p;
        s32 gen;
        u32 bit;
        u32 texGenMask = rs->texGenDirtyMask;

        if (texGenMask != 0) {
            p = rs->texGens;
            for (gen = 0; texGenMask != 0 && gen < rs->numTexGens; gen++, p++) {
                bit = 1 << gen;
                if (texGenMask & bit) {
                    if (p->mode == 0xFF) {
                        GXSetTexCoordGen2(gen, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                    } else {
                        GXSetTexCoordGen2(gen, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                    }
                    texGenMask &= ~bit;
                }
            }
            rs->texGenDirtyMask = texGenMask;
        }
    }

    {
        u32 indStageMask = rs->indStageMask;

        if (indStageMask != rs->appliedIndStageMask) {
            rs->appliedIndStageMask = indStageMask;
            if (indStageMask == 0) {
                rs->numIndStages = 0;
            } else {
                s32 count = 0;

                while (indStageMask != 0) {
                    if (indStageMask & 1) {
                        count += 1;
                    }
                    indStageMask >>= 1;
                }
                rs->numIndStages = count;
            }
            GXSetNumIndStages(rs->numIndStages);
        }
    }

    {
        texObjMask = rs->texObjDirtyMask;

        for (i = 0; texObjMask != 0 && i < 8; i++) {
            if (texObjMask & 1) {
                TexObjCacheEntry *texObj = rs->texObjs[i];

                if (texObj != NULL) {
                    GXLoadTexObj(&texObj->texObj, i);
                }
            }
            texObjMask >>= 1;
        }
    }

    {
        u32 stageMask = rs->tevStageDirtyMask;
        s32 stageCount = 0;
        u32 chanTypeMask = 0;
        TevStageRecord *stage = rs->tevStages;

        for (stageCount = 0; stageCount < 0x10; stageCount++) {
            if (stage->terminator == 1) {
                break;
            }
            if (stageMask & (1 << stageCount)) {
                u8 subDirty = stage->dirty;

                if (subDirty & 1) {
                    GXSetTevColorOp(stageCount, stage->colorOp, stage->colorBias, stage->colorScale, stage->colorClamp, stage->colorOutReg);
                }
                if (subDirty & 2) {
                    GXSetTevColorIn(stageCount, stage->colorInA, stage->colorInB, stage->colorInC, stage->colorInD);
                }
                if (subDirty & 4) {
                    GXSetTevAlphaOp(stageCount, stage->alphaOp, stage->alphaBias, stage->alphaScale, stage->alphaClamp, stage->alphaOutReg);
                }
                if (subDirty & 8) {
                    GXSetTevAlphaIn(stageCount, stage->alphaInA, stage->alphaInB, stage->alphaInC, stage->alphaInD);
                }
                if (subDirty & 0x10) {
                    GXSetTevOrder(stageCount, stage->texCoord, stage->texMap, stage->channel);
                }
                if (subDirty & 0x20) {
                    GXSetTevKColorSel(stageCount, stage->kColorSel);
                }
                if (subDirty & 0x40) {
                    GXSetTevKAlphaSel(stageCount, stage->kAlphaSel);
                }
                if (subDirty & 0x80) {
                    GXSetTevSwapMode(stageCount, stage->rasSwap, stage->texSwap);
                }
                stage->dirty = 0;
            }
            if (rs->numIndStages != 0) {
                TevIndirectRecord *ind;
                u32 indMask = stage->indMaskA & stage->indMaskB;
                s32 indStage;

                if (indMask != 0) {
                    ind = stage->indirects;

                    for (indStage = 0; indMask != 0 && indStage < 4; indStage++, ind++) {
                        if (indMask & 1) {
                            GXSetTevIndirect(stageCount, indStage, ind->format, ind->bias, ind->mtxId, ind->sWrap, ind->tWrap, ind->doAddPrev, ind->isIndLOD, ind->alphaSel);
                        }
                        indMask >>= 1U;
                    }
                } else if (stage->indMaskA != 0) {
                    GXSetTevDirect(stageCount);
                }
            } else if (stage->indMaskB != 0 || stage->indMaskA != 0) {
                GXSetTevDirect(stageCount);
                stage->indMaskB = 0;
            }
            stage->indMaskA = 0;
            switch (stage->channel) {
            case GX_COLOR0:
            case GX_ALPHA0:
            case GX_COLOR0A0:
                chanTypeMask |= 1;
                break;
            case GX_COLOR1:
            case GX_ALPHA1:
            case GX_COLOR1A1:
                chanTypeMask |= 2;
                break;
            }
            stage += 1;
        }
        rs->tevStageDirtyMask = 0;
        rs->texObjDirtyMask = 0;
        if (stageCount != rs->numTevStages) {
            rs->numTevStages = (u8) stageCount;
            GXSetNumTevStages((u8) stageCount);
        }

        /* Real literal values, not rationalized into "clean" per-channel
         * IDs: GXSetChanCtrl only ever targets GX_COLOR0(0) for records
         * 0/1 and GX_ALPHA0(2) for records 2/3, while GXSetChanAmbColor/
         * MatColor use channel ids 0,1,2,3 for records 0,1,2,3. */
        if (chanFlags != 0) {
            if (chanFlags & 0x10) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[0];

                GXSetChanCtrl(GX_COLOR0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_COLOR0, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_COLOR0, rec->matColor);
                }
            }
            if (chanFlags & 0x40) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[2];

                GXSetChanCtrl(GX_ALPHA0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_ALPHA0, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_ALPHA0, rec->matColor);
                }
            }
            if (chanFlags & 0x20) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[1];

                GXSetChanCtrl(GX_COLOR0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_COLOR1, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_COLOR1, rec->matColor);
                }
            }
            if (chanFlags & 0x80) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[3];

                GXSetChanCtrl(GX_ALPHA0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_ALPHA1, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_ALPHA1, rec->matColor);
                }
            }
        }
        GXSetNumChans((u8) (((chanTypeMask >> 1U) & 1) + (chanTypeMask & 1)));
    }

    if (rs->vtxDescDirtyMask != 0) {
        VtxDescRecord *rec = rs->vtxDescs;
        s32 va;
        s32 attrMask;
        s32 slotMask = rs->vtxDescDirtyMask;
        VtxAttrRecord *attr;

        for (i = 0; slotMask != 0 && i < 8; i++, rec++) {
            if ((slotMask & 1) && rec->dirtyMask != 0) {
                GXClearVtxDesc();
                attrMask = rec->enableMask;
                attr = rec->attrs;
                for (va = 9; attrMask != 0 && va <= 0x14; attr++, va++) {
                    if (attrMask & 1) {
                        GXSetVtxDesc(va, attr->type);
                        if (attr->type != 0) {
                            GXSetVtxAttrFmt(i, va, attr->compCnt, attr->compType, attr->frac);
                        }
                    }
                    attrMask >>= 1;
                }
                rec->dirtyMask = 0;
            }
            slotMask >>= 1;
        }
        rs->vtxDescDirtyMask = 0;
    }
}

/* FlushChannelState (the real "apply everything SetRenderOption
 * queued up" pass, called right before real GX draw calls throughout the
 * message/UI rendering path - see its own top comment) plus its setters:
 * ClearVtxDesc/SetVtxAttr (vtxDescs), SetTexObj/
 * SetTexObjByIndex (texObjs) and SetDrawItemList (drawItemList). */

/* Fog-off defaults, confirmed via FlushChannelState's own real
 * GXSetFog fallback call. */

/**
 * @note Address: 0x8012F710
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Sets the point DrawItemListSetup's reflection texgen transforms by
 * chanMtx[2] (RenderState.unk1410); DrawShapePrimitive centers it on a
 * primitive's bounding box.
 */
void SetReflectionCenter(Vec *center) {
    g_renderState.unk1410 = *center;
}
