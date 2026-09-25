#ifndef _GAME_UIMESSAGEUPDATE
#define _GAME_UIMESSAGEUPDATE

#include <dolphin/types.h>

/* TEV-stage record (g_renderState+0x6F4, stride sizeof(this), 16 stages,
 * GX_MAX_TEVSTAGE) - field layout confirmed via MaybeFlushChannelState's
 * own GXSetTevColorOp/ColorIn/AlphaOp/AlphaIn/Order/KColorSel/KAlphaSel/
 * SwapMode/Indirect call sites. */
typedef struct TevIndirectRecord {
    u8 format;    /* GXIndTexFormat */
    u8 bias;      /* GXIndTexBiasSel */
    u8 mtxId;     /* GXIndTexMtxID */
    u8 sWrap;     /* GXIndTexWrap */
    u8 tWrap;     /* GXIndTexWrap */
    u8 doAddPrev; /* GXBool */
    u8 isIndLOD;  /* GXBool */
    u8 alphaSel;  /* GXIndTexAlphaSel */
} TevIndirectRecord;

typedef struct TevStageRecord {
    u8 terminator;    /* +0x0 - the flush loop stops (real stage count reached) once this == 1 */
    u8 colorOp;       /* +0x1 GXTevOp */
    u8 colorBias;     /* +0x2 GXTevBias */
    u8 colorScale;    /* +0x3 GXTevScale */
    u8 colorClamp;    /* +0x4 GXBool */
    u8 colorOutReg;   /* +0x5 GXTevRegID */
    u8 colorInA;      /* +0x6 GXTevColorArg */
    u8 colorInB;      /* +0x7 */
    u8 colorInC;      /* +0x8 */
    u8 colorInD;      /* +0x9 */
    u8 pad0A;         /* +0xA - real gap, confirmed via disasm (alphaOp starts at +0xB not +0xA) */
    u8 alphaOp;       /* +0xB GXTevOp */
    u8 alphaBias;     /* +0xC GXTevBias */
    u8 alphaScale;    /* +0xD GXTevScale */
    u8 alphaClamp;    /* +0xE GXBool */
    u8 alphaOutReg;   /* +0xF GXTevRegID */
    u8 alphaInA;      /* +0x10 GXTevAlphaArg */
    u8 alphaInB;      /* +0x11 */
    u8 alphaInC;      /* +0x12 */
    u8 alphaInD;      /* +0x13 */
    u8 dirty;         /* +0x14 - bits 1/2/4/8/0x10/0x20/0x40/0x80, see MaybeFlushChannelState's own comment */
    u8 texCoord;      /* +0x15 GXTexCoordID */
    u8 texMap;        /* +0x16 GXTexMapID */
    u8 channel;       /* +0x17 GXChannelID - ALSO fed into MaybeFlushChannelState's own channel-type-mask switch (case 4 / 1,3,5) */
    u8 indMaskA;      /* +0x18 - ANDed with indMaskB to get the active indirect count for this stage */
    u8 indMaskB;      /* +0x19 */
    u8 kColorSel;     /* +0x1A GXTevKColorSel */
    u8 kAlphaSel;     /* +0x1B GXTevKAlphaSel */
    u8 rasSwap;       /* +0x1C GXTevSwapSel */
    u8 texSwap;       /* +0x1D GXTevSwapSel */
    u8 pad1E[2];      /* +0x1E-0x1F */
    TevIndirectRecord indirects[4]; /* +0x20 */
} TevStageRecord;

/* pendingRenderFlags bits: which GX state MaybeFlushChannelState
 * (game/DrawEngineFlush.c) re-sends on the next flush. */
enum {
    RENDER_DIRTY_Z_MODE = 0x1,            /* GXSetZMode */
    RENDER_DIRTY_ALPHA_COMPARE = 0x2,     /* GXSetAlphaCompare */
    RENDER_DIRTY_BLEND_MODE = 0x4,        /* GXSetBlendMode */
    RENDER_DIRTY_Z_COMP_LOC = 0x8,        /* GXSetZCompLoc */
    RENDER_DIRTY_CHAN0 = 0x10,            /* << n: channel n (0-3) ctrl/amb/mat color */
    RENDER_DIRTY_FOG = 0x100,             /* GXSetFog */
    RENDER_DIRTY_TEV_COLOR0 = 0x200,      /* << n: GXSetTevColor, GX_TEVREG0-2 then GX_TEVPREV */
    RENDER_DIRTY_TEV_KCOLOR0 = 0x2000,    /* << n: GXSetTevKColor, GX_KCOLOR0-3 */
    RENDER_DIRTY_SCISSOR_OFFSET = 0x20000, /* GXSetScissorBoxOffset */
    RENDER_DIRTY_CLIP_MODE = 0x40000,     /* GXSetClipMode */
    RENDER_DIRTY_CULL_MODE = 0x80000,     /* GXSetCullMode */
    RENDER_DIRTY_TEX_COORD_GEN = 0x100000, /* GXSetTexCoordGen2 table + GXSetNumTexGens */
    RENDER_DIRTY_Z_TEXTURE = 0x200000,    /* GXSetZTexture */
    RENDER_DIRTY_IND_TEX_ORDER0 = 0x400000, /* << n: indirect stage n order/scale */
    RENDER_DIRTY_TEV_SWAP0 = 0x4000000    /* << n: GXSetTevSwapModeTable n */
};

/* All field names/comments below that cite a SetRenderOption code are
 * confirmed via that function's own real disasm (the offset it writes for
 * that RenderOptionCode value) - not guessed. Fields with only an `unkXXXX`
 * name are ones SetRenderOption also touches but whose real GX purpose
 * isn't independently confirmed (no matching direct SDK call site found
 * yet, unlike e.g. cullModeValue/ditherEnable/colorAlphaUpdate below, each
 * confirmed via a real adjacent GXSetCullMode-shaped swap / GXSetDither /
 * GXSetColorUpdate+GXSetAlphaUpdate call in that same function). */
typedef struct RenderState {
    u8 pad000[0x14E];
    /* GXGetYScaleFactor(efbHeight, xfbHeight)'s own 2 params exactly -
     * CONFIRMED via FinishFrameCopy's own
     * GXSetDispCopyYScale(GXGetYScaleFactor(efbHeight, xfbHeight)) call. */
    u16 efbHeight;
    u16 xfbHeight;
    u8 pad152[0x160 - 0x152];
    /* Progressive/interlaced viewport toggle - CONFIRMED via
     * game/DrawEngineFlush.c's own MaybeFlushChannelState: when set,
     * the viewport fields below (viewportX..viewportFar) are applied via
     * GXSetViewportJitter(..., VIGetNextField()) instead of plain
     * GXSetViewport - GXSetViewportJitter's whole purpose is a per-field
     * vertical offset for correct interlaced-video scanline output, so a
     * nonzero value here means "this VI mode is interlaced". Not written
     * anywhere in this file (this file only ever reads/uses it via the
     * struct pointer, not the byte itself) - real writer unconfirmed. */
    u8 isInterlaced;
    u8 pad161[0x184 - 0x161];
    /* Small XFB address table (4 entries) SwapFrameBuffer cycles
     * through via xfbIndex/xfbCount below - table living inside this
     * struct is itself unconfirmed to be message-box-owned data vs. just
     * reusing free space in an existing global blob. */
    s32 xfbList[4];
    s32 curXfb; /* the active XFB address - VISetNextFrameBuffer's/GXCopyDisp's own arg, cycled from xfbList[] */
    void* texCopyBox; /* NULL = full-screen GXCopyDisp path; non-NULL = a BoxDims* for the partial GXCopyTex path, both in FinishFrameCopy */
    u32 clearColor; /* packed GXColor, read via *(GXColor*)&sp8 by FinishFrameCopy's GXSetCopyClear call */
    u32 clearZValue; /* GXSetCopyClear's 2nd arg */
    u8 xfbCount; /* real element count of xfbList[] above */
    u8 xfbIndex; /* current index into xfbList[], wraps at xfbCount - CONFIRMED via game/RenderPipelineState.c's own SwapFrameBuffer; game/RenderEngine.c's own top comment previously called this same offset "framebuffersReady" (a boolean guess made before SwapFrameBuffer's real cycling logic was understood) - RenderEngine_init's own 0/1/1 write sequence to it is consistent with a plain index, not a separate flag. */
    /* CONFIRMED via game/RenderEngine.c's own RenderEngine_init disasm
     * (`if (*(u8*)(base+0x1A6))`, gating a widescreen-specific viewport/
     * GXSetDispCopyYScale re-adjust pass) - checked there, never set
     * (real setter unconfirmed). */
    u8 wideScreen;
    /* CONFIRMED via game/SetChannelMtx.c's own SetChannelMtx/
     * SetChannelMtxMirrored (cleared to 0 for every chan==0 position-matrix
     * write, or set to 1 by SetChannelMtxMirrored when its own `mirrored`
     * arg is set) cross-referenced against game/DrawEngineFlush.c's own
     * MaybeFlushChannelState comment ("a conditional mirror-reflection
     * variant gated by +0x1A7") - the position-matrix reload path's own
     * mirror-image flag. */
    u8 mirrorReflection;
    /* Real GXSetViewport argument order (xOrig, yOrig, wd, ht, nearZ, farZ) -
     * confirmed via RenderEngine_init's own real call, which passes these 6
     * fields (in this exact order) directly as GXSetViewport's 6 params.
     * Also fed to C_MTXOrtho as (top, top+height, left, left+width) for the
     * first 4 - see SetTextRenderState. */
    f32 viewportX;
    f32 viewportY;
    f32 viewportWidth;
    f32 viewportHeight;
    f32 viewportNear;
    f32 viewportFar;
    /* RenderOptionCode 0x10A packs these 2 as one u32 arg1 (low 16 bits ->
     * scissorOffsetX, high 16 bits -> scissorOffsetY). CONFIRMED via
     * MaybeFlushChannelState's own GXSetScissorBoxOffset(scissorOffsetX,
     * scissorOffsetY) call, gated by pendingRenderFlags bit 0x20000. */
    s16 scissorOffsetX;
    s16 scissorOffsetY;
    /* Base value for RenderOptionCode 0x2F's derived field: unk00E8 (way
     * earlier in this struct, offset unconfirmed beyond "0xE8") is computed
     * as `unk1C4 + (f32) depthBiasRaw` each time code 0x2F fires. */
    f32 unk1C4;
    s32 dirtyChannelMask;
    u8 pad1CC[0x1CD - 0x1CC];
    /* Packed clear-mode byte set by SetCopyClearParams: bit7 = a one-shot
     * "GXSetCopyClear needs reapplying" flag (cleared once consumed by
     * FinishFrameCopy), bit1 = the value RenderOptionCode 0xE
     * (zUpdateEnable) is set to, and the whole byte (masked to bit7) is
     * also passed directly as GXCopyTex's/GXCopyDisp's own "clear" GXBool
     * argument - CONFIRMED via both real call sites. */
    u8 clearMode;
    /* "currently bound text-cache texture ID" cache, CONFIRMED via
     * game/MessageTextureCache.c's own BindTextTexture (which owns this
     * field under the local name `cachedId`: compares texId against it up
     * front and returns early on a hit) cross-referenced against game/
     * DrawEngineFlush.c's fn_8013069C, which invalidates the SAME offset
     * to 0xFFFF (a u16 -1, matching BindTextTexture's own invalidation
     * value exactly) whenever the active draw-item list pointer
     * (drawItemList, below) changes - i.e. one coherent field ("what
     * texture ID is currently bound"), not two unrelated ones; the
     * "forces a text-window re-layout" reading in an earlier pass's
     * comment undersold it. */
    u16 cachedTextureId;
    s32 drawItemList; /* really a DrawItemList* (game/DrawItemListSetup.c) per fn_8013069C's own real usage (game/DrawEngineFlush.c) - kept s32 here since this file only ever clears it to 0/NULL, never dereferences it */
    /* Lighting-flush cluster (mechanism CONFIRMED via
     * MaybeFlushChannelState/game/DrawEngineFlush.c): when lightingEnabled
     * is set, MaybeFlushChannelState computes
     * `lightEnableMask & lightRequestMask` and, only if that differs from
     * appliedLightMask, GXLoadLightObjImm-flushes each changed light bit
     * and updates appliedLightMask. Neither lightEnableMask nor
     * lightRequestMask is written anywhere in this file - their real
     * writer (presumably game-object/scene logic, not a RenderOptionCode)
     * is still unconfirmed. */
    u8 lightEnableMask;
    /* Read (never written here) by RenderOptionCode 0x89, which copies
     * this byte into lightMaskDirty whenever lightingEnabled changes. */
    u8 lightRequestMask;
    u8 lightMaskDirty; /* nonzero = "re-check lights this flush", cleared once MaybeFlushChannelState processes it */
    u8 appliedLightMask; /* last mask actually GXLoadLightObjImm-flushed; reset to 0xFF in MaybeResetTextWindows to force a mismatch on the next flush */
    u8 pad1D8[0x6AC - 0x1D8];
    u32 unk6AC; /* RenderOptionCode 0x8B - written directly, no dirty-flag bit set (unlike most other codes) */
    /* dirty-flags word for FinishFrameCopy's pending GX state
     * changes - bit 0 gates the Z-mode fields below (0x6B9/0x6BA/0x6BC), set
     * by SetRenderOption codes 7/14/23. Other bits (0x2/0x4/0x100/
     * 0x80000/...) gate other raw-cast fields further into this same
     * struct. */
    s32 pendingRenderFlags; /* RENDER_DIRTY_* bits */
    /* RenderOptionCode 0x16 - the ONLY code with extra logic before the
     * store: if windingFlipped (below) is set, arg1 values 1/2 are swapped
     * first. Matches GXSetCullMode's real GX_CULL_FRONT=1/GX_CULL_BACK=2
     * convention - a flipped winding needs to swap which literal means
     * front vs back. This is the actual value SetRenderOption writes
     * and dirties; windingFlipped itself lives further into
     * this struct, at +0x1164. */
    u8 cullModeValue;
    /* RenderOptionCode 0x88 - CONFIRMED via MaybeFlushChannelState (real
     * address 0x8012F710, game's per-frame "apply pending GX state" pass -
     * see its own file's top comment): pendingRenderFlags bit 0x40000
     * triggers `GXSetClipMode(clipModeValue)`. */
    u8 clipModeValue;
    /* RenderOptionCode 0x89 - CONFIRMED via MaybeFlushChannelState: gates
     * a light-mask flush (GXLoadLightObjImm per active light) - see
     * lightEnableMask/lightRequestMask/lightMaskDirty/appliedLightMask's
     * own comments for the full mechanism. */
    u8 lightingEnabled;
    u8 unk6B7;   /* RenderOptionCode 0x1D - the only code that always writes with no "if changed" dedup check */
    u8 pad6B8[0x6B9 - 0x6B8];
    u8 zCompareEnable; /* RenderOptionCode 7 */
    u8 zUpdateEnable;  /* RenderOptionCode 14 (0xE) */
    u8 depthBiasRaw;   /* RenderOptionCode 0x2F - see unk1C4's own comment. Also sets dirtyChannelMask bit 4, the SAME bit MaybeFlushChannelState reads to decide whether GXSetProjection needs reprogramming - depth bias is implemented as part of the projection setup, not a separate GX call. */
    u8 zCompareFunc;   /* GXCompare value, stored as a byte - RenderOptionCode 23 (0x17) */
    /* RenderOptionCode 0x103 - CONFIRMED via MaybeFlushChannelState:
     * pendingRenderFlags bit 8 triggers `GXSetZCompLoc(zCompLoc)`. */
    u8 zCompLoc;
    /* GXSetAlphaCompare's 5 params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 2): when alphaCompareEnable is 0, the real
     * call is the SDK default `GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND,
     * GX_ALWAYS, 0)` instead of these fields. */
    u8 alphaCompareEnable; /* RenderOptionCode 15 (0xF) */
    u8 alphaCompareOp;     /* RenderOptionCode 0x100 */
    u8 alphaCompareComp0;  /* RenderOptionCode 25 (0x19) */
    u8 alphaCompareComp1;  /* RenderOptionCode 0x102 */
    u8 alphaCompareRef0;   /* RenderOptionCode 24 (0x18) */
    u8 alphaCompareRef1;   /* RenderOptionCode 0x101 */
    /* GXSetBlendMode's 4 params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 4): when blendEnable is 0, the real call is
     * the SDK default `GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO,
     * GX_LO_CLEAR)` instead of these fields. */
    u8 blendEnable;    /* RenderOptionCode 27 (0x1B) */
    u8 blendType;      /* RenderOptionCode 0xAB (primary byte) */
    u8 blendLogicOp;   /* RenderOptionCode 0xAB (secondary byte, only written when arg1==2) */
    u8 blendSrcFactor; /* RenderOptionCode 19 (0x13), masked to 3 bits before use */
    u8 blendDstFactor; /* RenderOptionCode 20 (0x14), masked to 3 bits before use */
    u8 pad6C9[0x6CB - 0x6C9];
    /* GXSetFog's params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 0x100): when fogEnable is 0, the real call
     * uses SDK-default constants (lbl_8029FDC0/lbl_8029FDC8, "no fog")
     * instead of these fields. */
    u8 fogEnable;    /* RenderOptionCode 48 (0x30), shared with case 0x1C */
    f32 fogStartZ;   /* RenderOptionCode 36 (0x24) */
    f32 fogEndZ;      /* RenderOptionCode 37 (0x25) */
    f32 fogNearZ;    /* RenderOptionCode 0x108 */
    f32 fogFarZ;     /* RenderOptionCode 0x109 */
    u32 fogColor;    /* RenderOptionCode 34 (0x22) - packed GXColor */
    u8 fogType;      /* RenderOptionCode 0x8C / 35 (0x23) - shared by both case labels, GXFogType value */
    /* RenderOptionCode 0xA8 - the only other code (besides ditherEnable)
     * that issues a real GX call directly instead of only setting a dirty
     * bit: bits 0-2 changing calls GXSetColorUpdate, bit 3 changing calls
     * GXSetAlphaUpdate. */
    u8 colorAlphaUpdate;
    u8 ditherEnable; /* RenderOptionCode 26 (0x1A) - confirmed real via its own direct GXSetDither call */
    u8 pad6E3[0x6EB - 0x6E3];
    /* per-slot pending 0x8025EC40-color-copy bitmask, consumed once by
     * MaybeResetTextWindows then cleared - not itself a SetRenderOption
     * target. */
    u8 unk6EB;
    u8 pad6EC[0x6F4 - 0x6EC];
    TevStageRecord tevStages[16]; /* +0x6F4 */
    /* RenderOptionCode range [0x104,0x108) indexes this by (arg0-0x104);
     * RenderOptionCode 0x3C is a direct alias for index 0. CONFIRMED real
     * TEV color-register cache via MaybeFlushChannelState's own
     * GXSetTevColor calls (pendingRenderFlags bits 0x200/0x400/0x800/
     * 0x1000 for indices 0/1/2/3 respectively) - note the register ID
     * passed is NOT the same as the array index: index 0->GXSetTevColor
     * reg 1 (GX_TEVREG0), 1->reg 2 (GX_TEVREG1), 2->reg 3 (GX_TEVREG2),
     * 3->reg 0 (GX_TEVPREV) - a rotated mapping, confirmed from the real
     * call sites, not guessed. */
    u32 tevColorCache[4];
    /* RenderOptionCode range [0x10B,0x10F) indexes this by (arg0-0x10B).
     * CONFIRMED real TEV KColor cache via MaybeFlushChannelState's own
     * GXSetTevKColor calls (pendingRenderFlags bits 0x2000/0x4000/0x8000/
     * 0x10000) - here index DOES match the GX_KCOLOR0-3 register id
     * directly, no rotation. */
    u32 tevKColorCache[4];
    /* Still-opaque padding - MaybeFlushChannelState proves real structured
     * data lives in here too (per-TEV-stage records at +0x6F4 stride
     * 0x40 x16, a vertex-descriptor table at +0x50C stride 0x34 x8, an
     * indirect-tex-order table around +0x1140, a TevSwapModeTable table
     * around +0x1150, and a TexCoordGen table at +0xB14 stride 4) - none
     * of that is modeled here yet since SetRenderOption itself never
     * touches those ranges; see kero_maybeflushchannelstate memory for
     * the full field-by-field breakdown before modeling them. */
    u8 pad_B14[0x1160 - 0xB14];
    f32 orthoNear; /* copy of g_orthoNear, refreshed by MaybeResetTextWindows */
    /* Cull winding-flip flag - gates RenderOptionCode 0x16's swap of
     * arg1's 1/2 (GX_CULL_FRONT/BACK) before it reaches cullModeValue.
     * SetRenderOption only ever reads its low byte (a plain `lbz`
     * in the real disasm); MaybeResetTextWindows reads/clears the full
     * word, so it's declared s32 (the wider, real access) and read as a
     * byte via a pointer cast where only the low byte matters. */
    s32 windingFlipped;
    /* Message-texture-cache array base pointer (0x24-byte stride entries,
     * see game/GetTextureCacheSlot.c's own GetTextureCacheSlot
     * helper) - CONFIRMED via standalone setter
     * MaybeSetMessageChannelField0x1168 (game/
     * SetMessageChannelField0x1168.c) and read by game/
     * MessageTextureCache.c's BindTextTexture, game/
     * BindTextRenderState.c's MaybeBindTextRenderState, and game/
     * FlushMessageTextureCacheEntry.c's MaybeFlushTextureCacheEntry
     * - all 3 pass this same field to GetTextureCacheSlot as `base`.
     * NOT the same array as the `texCacheBase` field below - distinct
     * stride (0x24 vs 0x40), distinct setter (+0x1168 vs +0x116C), and
     * distinct consumer set, so the two names stay separate. */
    void *messageTexCacheBase;
    /* SEPARATE texture-cache array base pointer (0x40-byte stride entries,
     * see game/GetTexCacheEntryPtr.c's own GetTexCacheEntryPtr helper,
     * `base + index*0x40 + 8`) - CONFIRMED via standalone setter
     * MaybeSetMessageChannelField0x116C (game/
     * SetMessageChannelField0x116C.c) and read by game/DrawEngineFlush.c's
     * fn_80130614 and game/DrawItemListSetup.c's fn_8013148C, both of
     * which pass this same field to GetTexCacheEntryPtr as `base`. Real
     * array contents unconfirmed beyond that. */
    void *texCacheBase;
    u8 pad1170[0x1420 - 0x1170]; /* read at +0x1410/+0x1414/+0x1418, not yet modeled */
} RenderState;

/* The one render-state object (.bss 0x8029A810, 0x1420 bytes). */
extern RenderState g_renderState;

/* Field shapes CONFIRMED via FinishFrameCopy's own real
 * GXSetTexCopySrc(0, 0, width, height) / GXSetTexCopyDst(width, height,
 * format, 0) / GXCopyTex(texturePtr, clear) calls. */
typedef struct BoxDims {
    u16 width;
    u16 height;
    u8 format; /* GXTexFmt */
    u8 pad5[0xC - 0x5];
    s32 texturePtr;
} BoxDims;

/* Every known real RenderOptionCode value SetRenderOption dispatches
 * on, derived case-by-case from its own ground-truth disasm (see that
 * function's own top comment for the full pivot trace). Values with only
 * a hex-suffixed name write a RenderState field whose real GX purpose
 * isn't independently confirmed yet (no matching direct SDK call site
 * found); the others are confirmed via an adjacent real GXSetCullMode/
 * GXSetDither/GXSetColorUpdate+GXSetAlphaUpdate/GXSetTevColor-shaped call
 * or write pattern in that same function. Every value NOT listed here
 * (the vast majority of the 0-0x10E range) is genuinely unhandled -
 * SetRenderOption silently no-ops for it, confirmed via disasm, not
 * an omission in this enum. */
typedef enum RenderOptionCode {
    RENDER_OPTION_Z_COMPARE_ENABLE = 7,     /* GXSetZMode's compare-enable flag - see FinishFrameCopy's own GXSetZMode call */
    RENDER_OPTION_Z_UPDATE_ENABLE = 0xE,    /* GXSetZMode's update-enable flag */
    RENDER_OPTION_ALPHA_COMPARE_ENABLE = 0xF, /* GXSetAlphaCompare's enable flag */
    RENDER_OPTION_BLEND_SRC_FACTOR = 0x13,  /* GXSetBlendMode's src-factor param, masked to 3 bits before use */
    RENDER_OPTION_BLEND_DST_FACTOR = 0x14,  /* GXSetBlendMode's dst-factor param, masked to 3 bits before use */
    RENDER_OPTION_0x15 = 0x15,             /* real, but genuinely empty - same class as RENDER_OPTION_NOP */
    RENDER_OPTION_CULL_MODE = 0x16,         /* swaps GX_CULL_FRONT/GX_CULL_BACK first if RenderState.cullMode (the flip flag, +0x1164) is set */
    RENDER_OPTION_Z_COMPARE_FUNC = 0x17,    /* GXSetZMode's GXCompare function */
    RENDER_OPTION_ALPHA_COMPARE_REF0 = 0x18,  /* GXSetAlphaCompare's ref0 param */
    RENDER_OPTION_ALPHA_COMPARE_COMP0 = 0x19, /* GXSetAlphaCompare's comp0 param */
    RENDER_OPTION_DITHER_ENABLE = 0x1A,     /* confirmed real via its own direct GXSetDither call */
    RENDER_OPTION_BLEND_ENABLE = 0x1B,      /* GXSetBlendMode's enable flag */
    RENDER_OPTION_FOG_ENABLE_ALIAS = 0x1C,  /* direct shorthand for RENDER_OPTION_FOG_ENABLE - writes fogEnable; confirmed identical body to 0x30's case in SetRenderOption's own switch */
    RENDER_OPTION_0x1D = 0x1D,              /* the only code that always writes, no "if changed" dedup check */
    RENDER_OPTION_FOG_COLOR = 0x22,         /* GXSetFog's packed GXColor param */
    RENDER_OPTION_FOG_TYPE = 0x23,          /* GXSetFog's GXFogType param - shares its target field with RENDER_OPTION_FOG_TYPE_ALIAS */
    RENDER_OPTION_FOG_START_Z = 0x24,       /* GXSetFog's startZ param */
    RENDER_OPTION_FOG_END_Z = 0x25,         /* GXSetFog's endZ param */
    RENDER_OPTION_DEPTH_BIAS = 0x2F,        /* also recomputes an early-struct derived f32 (base+0xE8) from unk1C4 + this value */
    RENDER_OPTION_FOG_ENABLE = 0x30,        /* GXSetFog's enable flag - RENDER_OPTION_FOG_ENABLE_ALIAS (0x1C) writes the same field */
    RENDER_OPTION_CLIP_MODE = 0x88,         /* GXSetClipMode's param, applied via MaybeFlushChannelState */
    RENDER_OPTION_LIGHTING_ENABLED = 0x89,  /* gates the light-mask flush cluster - see lightEnableMask/lightRequestMask/lightMaskDirty/appliedLightMask */
    RENDER_OPTION_0x8B = 0x8B,              /* the only code besides 0x1D that sets no pendingRenderFlags dirty bit */
    RENDER_OPTION_FOG_TYPE_ALIAS = 0x8C,    /* direct shorthand for RENDER_OPTION_FOG_TYPE - writes fogType; confirmed identical body to 0x23's case in SetRenderOption's own switch */
    RENDER_OPTION_NOP = 0x98,              /* real, but genuinely empty - a no-op retail still distinguishes from default */
    RENDER_OPTION_COLOR_ALPHA_UPDATE = 0xA8, /* changed bits 0-2 call GXSetColorUpdate, bit 3 calls GXSetAlphaUpdate */
    RENDER_OPTION_BLEND_TYPE = 0xAB,        /* GXSetBlendMode's type param (primary byte); when set to 2, also writes blendLogicOp from arg1's high byte */
    RENDER_OPTION_ALPHA_COMPARE_OP = 0x100,   /* GXSetAlphaCompare's op param */
    RENDER_OPTION_ALPHA_COMPARE_REF1 = 0x101, /* GXSetAlphaCompare's ref1 param */
    RENDER_OPTION_ALPHA_COMPARE_COMP1 = 0x102,/* GXSetAlphaCompare's comp1 param */
    RENDER_OPTION_Z_COMP_LOC = 0x103,       /* GXSetZCompLoc's param, applied via MaybeFlushChannelState */
    RENDER_OPTION_TEV_COLOR0 = 0x104,       /* tevColorCache[0] - RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C) writes the same slot */
    RENDER_OPTION_TEV_COLOR1 = 0x105,
    RENDER_OPTION_TEV_COLOR2 = 0x106,
    RENDER_OPTION_TEV_COLOR3 = 0x107,
    RENDER_OPTION_FOG_NEAR_Z = 0x108,       /* GXSetFog's nearZ param */
    RENDER_OPTION_FOG_FAR_Z = 0x109,        /* GXSetFog's farZ param */
    RENDER_OPTION_SCISSOR_OFFSET = 0x10A,   /* packs 2 s16 halves (scissorOffsetX/Y) into 1 u32 arg1 */
    RENDER_OPTION_TEV_KCOLOR0 = 0x10B,
    RENDER_OPTION_TEV_KCOLOR1 = 0x10C,
    RENDER_OPTION_TEV_KCOLOR2 = 0x10D,
    RENDER_OPTION_TEV_KCOLOR3 = 0x10E,
    RENDER_OPTION_TEV_COLOR0_ALIAS = 0x3C   /* direct shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0] */
} RenderOptionCode;


/* SetCopyClearParams's `clearMode` argument - always called with both
 * bits set (CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE) at
 * all 4 real call sites project-wide, never independently - but each bit's
 * own downstream effect is separately confirmed (see RenderState.clearMode's
 * own comment), so they're named individually rather than folded into one
 * opaque constant. */
typedef enum ClearParamFlags {
    CLEAR_PARAM_ENABLE_COPY_CLEAR = 1 << 0, /* becomes (clearMode != 0)'s contribution to GXCopyTex's/GXCopyDisp's own "clear" GXBool argument */
    CLEAR_PARAM_ENABLE_Z_UPDATE   = 1 << 1, /* mirrored into RenderOptionCode 0xE (zUpdateEnable) by FinishFrameCopy */
    CLEAR_PARAM_DIRTY             = 1 << 7
} ClearParamFlags;

s32 SetRenderOption(RenderOptionCode code, u32 value);
void SetCopyClearParams(u32 clearMode, f32 depthScale, s32 color);
void MaybeResetTextWindows(void);
void SetTextRenderState(void);
void SwapFrameBuffer(void);
void RestoreRenderState(void);
void FinishFrameCopy(void);

#endif
