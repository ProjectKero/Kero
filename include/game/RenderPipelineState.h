#ifndef _GAME_RENDERPIPELINESTATE
#define _GAME_RENDERPIPELINESTATE

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/TexBindingCache.h"

/* The matrix channels SetChannelMtx takes (RenderState.chanMtx and texMtx) */
typedef enum RenderMtxChannel {
    RS_MTX_MODEL = 0,       /* the model matrix (also clears mirrorReflection) */
    RS_MTX_VIEW = 1,        /* the view matrix */
    RS_MTX_PROJECTION = 2,  /* the projection (its [2][2] is cached in projDepthScale for the depth bias) */
    RS_MTX_UNUSED_3 = 3,    /* chanMtx[4]; nothing sets it */
    RS_MTX_TEX_FIRST = 6,   /* texMtx[0]; 6-15 */
    RS_MTX_DTT_FIRST = 0x10 /* dttMtx[0]; 0x10-0x23, also dirtying RS_DIRTY_DTT_MTX */
} RenderMtxChannel;

/* RenderState.dirtyChannelMask: what FlushChannelState reloads; bit (1 << channel) for the matrix channels */
/* SetChannelParams field mask: which optional arguments follow, in this order. */
#define CHANNEL_FIELD_ENABLE 0x01    /* ChannelCtrlRecord.enable (also the light mask) */
#define CHANNEL_FIELD_AMB_SRC 0x02
#define CHANNEL_FIELD_AMB_COLOR 0x04
#define CHANNEL_FIELD_MAT_SRC 0x08
#define CHANNEL_FIELD_MAT_COLOR 0x10
#define CHANNEL_FIELD_DIFF_FN 0x20
#define CHANNEL_FIELD_ATTN_FN 0x40
#define CHANNEL_FIELDS_ALL 0x7F
#define RS_DIRTY_CHANNELS_ALL 0xF0   /* RENDER_DIRTY_CHAN0 for each of the four channels */
#define RS_DIRTY_MODEL_MTX 0x1
#define RS_DIRTY_VIEW_MTX 0x2
#define RS_DIRTY_MODELVIEW (RS_DIRTY_MODEL_MTX | RS_DIRTY_VIEW_MTX) /* the position and normal matrices are rebuilt */
#define RS_DIRTY_PROJECTION 0x4       /* GXSetProjection */
#define RS_DIRTY_VIEWPORT 0x20        /* GXSetViewport */
#define RS_DIRTY_TEX_MTX_ALL 0x7FC0   /* the ten texMtx bits, 1 << (RS_MTX_TEX_FIRST + i) */
#define RS_DIRTY_DTT_MTX 0x10000      /* dttMtxDirtyMask names the dual-transform matrices to load */

/* TevStageRecord.dirty: which GXSetTev* calls the stage needs at the next flush */
#define TEV_STAGE_DIRTY_COLOR_OP 0x1
#define TEV_STAGE_DIRTY_COLOR_IN 0x2
#define TEV_STAGE_DIRTY_ALPHA_OP 0x4
#define TEV_STAGE_DIRTY_ALPHA_IN 0x8
#define TEV_STAGE_DIRTY_ORDER 0x10    /* texCoord, texMap and channel */
#define TEV_STAGE_DIRTY_KCOLOR_SEL 0x20
#define TEV_STAGE_DIRTY_KALPHA_SEL 0x40
#define TEV_STAGE_DIRTY_SWAP_MODE 0x80

/* TevStageRecord.terminator and .alphaPreset: the colour and alpha preset index, with a bit for "applied" */
#define TEV_PRESET_INDEX_MASK 0x7F
#define TEV_PRESET_APPLIED 0x80

/* Light slot (g_renderState.lights[8], 0x60 bytes): a 0x20-byte header
 * ApplyDrawItemList accumulates from, then the GXLightObj
 * FlushChannelState passes to GXLoadLightObjImm. */
typedef struct LightRecord {
    u16 type;         /* +0x0 - a LightDesc type: 1 point, 2 spot, 3 directional */
    u16 flags;        /* +0x2 - LightDesc.flags & 7 */
    Vec pos;          /* +0x4 - world space (point/spot) */
    Vec dir;          /* +0x10 - world space, normalized */
    s32 ambient;      /* +0x1C - packed GXColor; ApplyDrawItemList sums the enabled lights' into the channel ambient color */
    GXLightObj obj;   /* +0x20 */
} LightRecord;

/* LightDesc.type */
enum {
    LIGHT_POINT = 1,
    LIGHT_SPOT = 2,
    LIGHT_DIRECTIONAL = 3,
    LIGHT_CAMERA = 4 /* scene lights only: directional along the camera's forward */
};

/* What SetLight is given (scene/level light data). */
typedef struct LightDesc {
    u32 type;         /* +0x00 - LIGHT_*; 0 in a course's unused light slots */
    GXColor color;    /* +0x04 */
    GXColor specular; /* +0x08 - flags bit 2 is set while it is nonzero */
    s32 ambient;      /* +0x0C - packed GXColor, copied to LightRecord.ambient when flags bit 0 is set */
    Vec pos;          /* +0x10 */
    Vec dir;          /* +0x1C */
    f32 range;        /* +0x28 - point lights: half of it is GX's reference distance */
    f32 brightness;   /* +0x2C - point and spot lights; SetLight never reads it (it passes a
                       * fixed 0.25 as the brightness at half of `range`), so probably that */
    f32 attnK[3];     /* +0x30 - spot lights' distance attenuation k0/k1/k2 */
    f32 spotAngle;    /* +0x3C - radians */
    f32 spotFalloff;  /* +0x40 - spot lights; SetLight never reads it (the cone is always
                       * cos^2), so probably the cone's edge falloff */
    u32 flags;        /* +0x44 - bit 0: ambient valid; bit 1: color nonzero; bit 2: specular (a directional light is a specular one) */
} LightDesc;

/* Per-channel GXSetChanCtrl/AmbColor/MatColor parameters
 * (g_renderState.channelCtrl[4], 0xD bytes, set by SetChannelParams in game/RenderPipeline.c). */
typedef struct ChannelCtrlRecord {
    u8 enable;        /* GXSetChanCtrl enable; also the light mask */
    u8 ambSrc;        /* GXColorSrc */
    u8 matSrc;        /* GXColorSrc */
    u8 diffFn;        /* GXDiffuseFn */
    u8 attnFn;        /* GXAttnFn */
    GXColor ambColor; /* used when ambSrc == GX_SRC_REG */
    GXColor matColor; /* used when matSrc == GX_SRC_REG */
} ChannelCtrlRecord;

/* One vertex attribute's cached GXSetVtxDesc type and GXSetVtxAttrFmt format. */
typedef struct VtxAttrRecord {
    u8 type;     /* GXAttrType - 0 disables this attr */
    u8 compCnt;  /* GXCompCnt */
    u8 compType; /* GXCompType */
    u8 frac;     /* shift/frac, meaningful for fixed-point comp types */
} VtxAttrRecord;

/* Vertex-descriptor state for one vertex format (g_renderState.vtxDescs[8]). */
typedef struct VtxDescRecord {
    u16 dirtyMask;           /* bit (attr-9) set -> needs GXSetVtxDesc/AttrFmt reprogram */
    u16 enableMask;          /* bit (attr-9) set -> attr currently enabled */
    VtxAttrRecord attrs[12]; /* GX_VA_POS (9) through GX_VA_TEX7 (20) */
} VtxDescRecord;

/* GXSetTexCoordGen2 parameters for one texgen (g_renderState.texGens[8]). */
typedef struct TexCoordGenRecord {
    u8 compCode;  /* GXTexGenType */
    u8 shapeCode; /* GXTexGenSrc */
    u8 texGenMtx; /* GXSetTexCoordGen2's mtx param */
    u8 mode;      /* 0xFF = disabled default; else normalize (bit 7) / postMtx (low 7 bits) */
} TexCoordGenRecord;

/* GXSetIndTexMtx parameters (g_renderState.indMtx[9]). */
typedef struct IndTexMtxRecord {
    f32 mtx[2][3];
    char scaleExp; /* plain char, not s8: MWCC passes it to GXSetIndTexMtx's s8 without a temporary */
} IndTexMtxRecord;

/* GXSetIndTexOrder/GXSetIndTexCoordScale parameters for one indirect stage. */
typedef struct IndTexOrderRecord {
    u8 texCoord; /* GXTexCoordID */
    u8 texMap;   /* GXTexMapID */
    u8 sScale;   /* GXIndTexScale */
    u8 tScale;   /* GXIndTexScale */
} IndTexOrderRecord;

/* GXSetTevSwapModeTable parameters for one swap table. */
typedef struct TevSwapModeRecord {
    u8 red;   /* GXTevColorChan */
    u8 green;
    u8 blue;
    u8 alpha;
} TevSwapModeRecord;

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

/* One TEV stage's parameters (g_renderState.tevStages[16], GX_MAX_TEVSTAGE),
 * flushed by FlushChannelState through GXSetTevColorOp/ColorIn/AlphaOp/
 * AlphaIn/Order/KColorSel/KAlphaSel/SwapMode/Indirect. */
typedef struct TevStageRecord {
    u8 terminator;    /* +0x0 - the flush loop stops (stage count reached) once this == 1 */
    u8 colorOp;       /* +0x1 GXTevOp */
    u8 colorBias;     /* +0x2 GXTevBias */
    u8 colorScale;    /* +0x3 GXTevScale */
    u8 colorClamp;    /* +0x4 GXBool */
    u8 colorOutReg;   /* +0x5 GXTevRegID */
    u8 colorInA;      /* +0x6 GXTevColorArg */
    u8 colorInB;      /* +0x7 */
    u8 colorInC;      /* +0x8 */
    u8 colorInD;      /* +0x9 */
    u8 alphaPreset;   /* +0xA - alpha preset index (low 7 bits, into g_tevAlphaPresets); bit 7 = preset applied */
    u8 alphaOp;       /* +0xB GXTevOp */
    u8 alphaBias;     /* +0xC GXTevBias */
    u8 alphaScale;    /* +0xD GXTevScale */
    u8 alphaClamp;    /* +0xE GXBool */
    u8 alphaOutReg;   /* +0xF GXTevRegID */
    u8 alphaInA;      /* +0x10 GXTevAlphaArg */
    u8 alphaInB;      /* +0x11 */
    u8 alphaInC;      /* +0x12 */
    u8 alphaInD;      /* +0x13 */
    u8 dirty;         /* +0x14 - bits 1/2/4/8/0x10/0x20/0x40/0x80, see FlushChannelState's own comment */
    u8 texCoord;      /* +0x15 GXTexCoordID */
    u8 texMap;        /* +0x16 GXTexMapID */
    u8 channel;       /* +0x17 GXChannelID - ALSO fed into FlushChannelState's own channel-type-mask switch (case 4 / 1,3,5) */
    u8 indMaskA;      /* +0x18 - ANDed with indMaskB to get the active indirect count for this stage */
    u8 indMaskB;      /* +0x19 */
    u8 kColorSel;     /* +0x1A GXTevKColorSel */
    u8 kAlphaSel;     /* +0x1B GXTevKAlphaSel */
    u8 rasSwap;       /* +0x1C GXTevSwapSel */
    u8 texSwap;       /* +0x1D GXTevSwapSel */
    u8 pad1E[2];      /* +0x1E-0x1F */
    TevIndirectRecord indirects[4]; /* +0x20 */
} TevStageRecord;

/* pendingRenderFlags bits: which GX state FlushChannelState
 * (game/RenderPipeline.c) re-sends on the next flush. */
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

/* Field comments that cite a SetRenderOption code name the RenderOptionCode
 * value that writes that field. Fields named `optionXXValue` are ones
 * SetRenderOption also writes but whose GX purpose is unknown (no GX call
 * reads them directly, unlike e.g. cullModeValue/ditherEnable/
 * colorAlphaUpdate below, which feed GXSetCullMode, GXSetDither and
 * GXSetColorUpdate/GXSetAlphaUpdate in that same function). */
typedef struct RenderState {
    /* SetChannelMtxMirrored targets: chan 0 -> [0], chan 1 -> [1],
     * chan 2 -> [3], chan 3 -> [4]; [2] is read by the camera helpers. */
    Mtx44 chanMtx[5];
    void *gpFifoBuffer;         /* +0x140: Z_Malloc(0x40000) in RenderEngine_init */
    GXFifoObj *gxFifo;          /* +0x144: GXInit's return value */
    GXRenderModeObj renderMode; /* +0x148 */
    /* Small XFB address table (4 entries) SwapFrameBuffer cycles
     * through via xfbIndex/xfbCount below. */
    void *xfbList[4];
    void *curXfb; /* the active XFB address - VISetNextFrameBuffer's/GXCopyDisp's own arg, cycled from xfbList[] */
    void* texCopyBox; /* NULL = full-screen GXCopyDisp path; non-NULL = a BoxDims* for the partial GXCopyTex path, both in FinishFrameCopy */
    u32 clearColor; /* packed GXColor, read via *(GXColor*)&sp8 by FinishFrameCopy's GXSetCopyClear call */
    u32 clearZValue; /* GXSetCopyClear's 2nd arg */
    u8 xfbCount; /* number of xfbList[] entries in use */
    u8 xfbIndex; /* current index into xfbList[], wraps at xfbCount (SwapFrameBuffer) */
    /* Gates RenderEngine_init's widescreen viewport/GXSetDispCopyYScale
     * adjustment; nothing known sets it. */
    u8 wideScreen;
    /* Mirror-image flag for the position-matrix reload in
     * FlushChannelState. SetChannelMtx clears it on every chan 0
     * position-matrix write; SetChannelMtxMirrored sets it when its
     * `mirrored` arg is set. */
    u8 mirrorReflection;
    /* GXSetViewport's 6 arguments (xOrig, yOrig, wd, ht, nearZ, farZ), in
     * order; RenderEngine_init passes them straight through. Also fed to BuildOrthoMtx44 as (top, top+height, left, left+width) for the
     * first 4 - see SetScreenRenderState. */
    f32 viewportX;
    f32 viewportY;
    f32 viewportWidth;
    f32 viewportHeight;
    f32 viewportNear;
    f32 viewportFar;
    /* RenderOptionCode 0x10A packs these 2 as one u32 arg1 (low 16 bits ->
     * scissorOffsetX, high 16 bits -> scissorOffsetY). FlushChannelState
     * passes them to GXSetScissorBoxOffset when pendingRenderFlags bit
     * 0x20000 is set. */
    s16 scissorOffsetX;
    s16 scissorOffsetY;
    /* Base value for RenderOptionCode 0x2F's derived field at +0xE8,
     * computed as `projDepthScale + (f32) depthBiasRaw` each time code 0x2F
     * fires: the projection matrix's [2][2], cached by SetChannelMtx. */
    f32 projDepthScale;
    s32 dirtyChannelMask;
    u8 drawListApplied;  /* set to 1 by ApplyDrawItemList; nothing reads it */
    /* Packed clear-mode byte set by SetCopyClearParams: bit7 = a one-shot
     * "GXSetCopyClear needs reapplying" flag (cleared once consumed by
     * FinishFrameCopy), bit1 = the value RenderOptionCode 0xE
     * (zUpdateEnable) is set to, and the whole byte (masked to bit7) is
     * also passed directly as GXCopyTex's/GXCopyDisp's "clear" GXBool
     * argument. */
    u8 clearMode;
    /* The currently bound text-cache texture ID. BindTexture returns early
     * when asked for this ID; it and SetDrawItemList reset it to 0xFFFF
     * (none), the latter whenever drawItemList changes. */
    u16 cachedTextureId;
    struct DrawItemList *drawItemList; /* ApplyDrawItemList */
    /* Lighting-flush cluster: when lightingEnabled is set,
     * FlushChannelState (game/RenderPipeline.c) computes
     * `lightEnableMask & lightRequestMask` and, only if that differs from
     * appliedLightMask, GXLoadLightObjImm-flushes each changed light bit
     * and updates appliedLightMask. lightEnableMask and lightRequestMask
     * are not set by any RenderOptionCode; their writer is unknown. */
    u8 lightEnableMask;
    /* Read (never written here) by RenderOptionCode 0x89, which copies
     * this byte into lightMaskDirty whenever lightingEnabled changes. */
    u8 lightRequestMask;
    u8 lightMaskDirty; /* nonzero = "re-check lights this flush", cleared once FlushChannelState processes it */
    u8 appliedLightMask; /* last mask actually GXLoadLightObjImm-flushed; reset to 0xFF in ResetRenderState to force a mismatch on the next flush */
    LightRecord lights[8];           /* +0x1D8 */
    ChannelCtrlRecord channelCtrl[4]; /* +0x4D8 */
    VtxDescRecord vtxDescs[8];       /* +0x50C */
    u32 option8BValue; /* RenderOptionCode 0x8B - written directly, no dirty-flag bit set (unlike most other codes) */
    /* dirty-flags word for FinishFrameCopy's pending GX state
     * changes - bit 0 gates the Z-mode fields below (0x6B9/0x6BA/0x6BC), set
     * by SetRenderOption codes 7/14/23. Other bits (0x2/0x4/0x100/
     * 0x80000/...) gate other fields further into this struct. */
    s32 pendingRenderFlags; /* RENDER_DIRTY_* bits */
    /* RenderOptionCode 0x16 - the ONLY code with extra logic before the
     * store: if windingFlipped (below) is set, arg1 values 1/2 are swapped
     * first (GX_CULL_FRONT=1/GX_CULL_BACK=2): a flipped winding swaps
     * which value means front vs back. This is the value SetRenderOption
     * writes and dirties; windingFlipped lives at +0x1164. */
    u8 cullModeValue;
    /* RenderOptionCode 0x88. In FlushChannelState (the per-frame "apply
     * pending GX state" pass), pendingRenderFlags bit 0x40000 triggers
     * `GXSetClipMode(clipModeValue)`. */
    u8 clipModeValue;
    /* RenderOptionCode 0x89 - gates FlushChannelState's light-mask flush
     * (GXLoadLightObjImm per active light); see lightEnableMask above. */
    u8 lightingEnabled;
    u8 option1DValue; /* RenderOptionCode 0x1D - the only code that always writes with no "if changed" dedup check */
    u8 pad6B8[0x6B9 - 0x6B8];
    u8 zCompareEnable; /* RenderOptionCode 7 */
    u8 zUpdateEnable;  /* RenderOptionCode 14 (0xE) */
    u8 depthBiasRaw;   /* RenderOptionCode 0x2F - see projDepthScale's own comment. Also sets dirtyChannelMask bit 4, the SAME bit FlushChannelState reads to decide whether GXSetProjection needs reprogramming - depth bias is implemented as part of the projection setup, not a separate GX call. */
    u8 zCompareFunc;   /* GXCompare value, stored as a byte - RenderOptionCode 23 (0x17) */
    /* RenderOptionCode 0x103. In FlushChannelState, pendingRenderFlags
     * bit 8 triggers `GXSetZCompLoc(zCompLoc)`. */
    u8 zCompLoc;
    /* GXSetAlphaCompare's 5 params, flushed by FlushChannelState
     * (pendingRenderFlags bit 2): when alphaCompareEnable is 0, the
     * call is the SDK default `GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND,
     * GX_ALWAYS, 0)` instead of these fields. */
    u8 alphaCompareEnable; /* RenderOptionCode 15 (0xF) */
    u8 alphaCompareOp;     /* RenderOptionCode 0x100 */
    u8 alphaCompareComp0;  /* RenderOptionCode 25 (0x19) */
    u8 alphaCompareComp1;  /* RenderOptionCode 0x102 */
    u8 alphaCompareRef0;   /* RenderOptionCode 24 (0x18) */
    u8 alphaCompareRef1;   /* RenderOptionCode 0x101 */
    /* GXSetBlendMode's 4 params, flushed by FlushChannelState
     * (pendingRenderFlags bit 4): when blendEnable is 0, the call is
     * the SDK default `GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO,
     * GX_LO_CLEAR)` instead of these fields. */
    u8 blendEnable;    /* RenderOptionCode 27 (0x1B) */
    u8 blendType;      /* RenderOptionCode 0xAB (primary byte) */
    u8 blendLogicOp;   /* RenderOptionCode 0xAB (secondary byte, only written when arg1==2) */
    u8 blendSrcFactor; /* RenderOptionCode 19 (0x13), masked to 3 bits before use */
    u8 blendDstFactor; /* RenderOptionCode 20 (0x14), masked to 3 bits before use */
    u8 pad6C9[0x6CB - 0x6C9];
    /* GXSetFog's params, flushed by FlushChannelState
     * (pendingRenderFlags bit 0x100): when fogEnable is 0, the call
     * uses SDK-default constants (0.0f/1.0f, "no fog")
     * instead of these fields. */
    u8 fogEnable;    /* RenderOptionCode 48 (0x30), shared with case 0x1C */
    f32 fogStartZ;   /* RenderOptionCode 36 (0x24) */
    f32 fogEndZ;      /* RenderOptionCode 37 (0x25) */
    f32 fogNearZ;    /* RenderOptionCode 0x108 */
    f32 fogFarZ;     /* RenderOptionCode 0x109 */
    u32 fogColor;    /* RenderOptionCode 34 (0x22) - packed GXColor */
    u8 fogType;      /* RenderOptionCode 0x8C / 35 (0x23) - shared by both case labels, GXFogType value */
    /* RenderOptionCode 0xA8 - the only other code (besides ditherEnable)
     * that issues a GX call directly instead of only setting a dirty
     * bit: bits 0-2 changing calls GXSetColorUpdate, bit 3 changing calls
     * GXSetAlphaUpdate. */
    u8 colorAlphaUpdate;
    u8 ditherEnable; /* RenderOptionCode 26 (0x1A) - applied immediately with GXSetDither */
    u8 vtxDescDirtyMask;   /* +0x6E3: bit n -> vtxDescs[n] needs reprogramming */
    u8 tevStageDirtyMask;  /* +0x6E4 */
    u8 numTevStages;       /* +0x6E5: last value passed to GXSetNumTevStages */
    u8 numIndStages;       /* +0x6E6: last value passed to GXSetNumIndStages */
    u8 numTexGens;         /* +0x6E7 */
    u8 texObjDirtyMask;    /* +0x6E8: bit n -> texObjs[n] needs GXLoadTexObj */
    u8 texGenDirtyMask;    /* +0x6E9: bit n -> texGens[n] needs GXSetTexCoordGen2 */
    u8 drawListNumTexGens; /* +0x6EA: highest texgen index the bound draw list uses, plus 1 */
    /* Texture slots whose texture matrix (channel 6+n and 0x10+n) was set;
     * ApplyDrawItemList and ResetRenderState put those back to identity
     * and clear the bits. Not a SetRenderOption target. */
    u8 texMtxSlotMask;
    u8 unused6EC;          /* +0x6EC: write-only: ResetRenderState clears it, nothing reads it */
    u8 zTexFmt;            /* +0x6ED: GXSetZTexture params */
    u8 zTexOp;             /* +0x6EE */
    u32 zTexBias;          /* +0x6F0 */
    TevStageRecord tevStages[16]; /* +0x6F4 */
    /* RenderOptionCode range [0x104,0x108) indexes this by (arg0-0x104);
     * RenderOptionCode 0x3C is a direct alias for index 0. TEV color-register
     * cache flushed by FlushChannelState's GXSetTevColor calls
     * (pendingRenderFlags bits 0x200/0x400/0x800/0x1000 for indices
     * 0/1/2/3 respectively). The register ID is NOT the array index:
     * index 0->GXSetTevColor reg 1 (GX_TEVREG0), 1->reg 2 (GX_TEVREG1),
     * 2->reg 3 (GX_TEVREG2), 3->reg 0 (GX_TEVPREV). */
    GXColor tevColorCache[4];
    /* RenderOptionCode range [0x10B,0x10F) indexes this by (arg0-0x10B).
     * TEV KColor cache flushed by FlushChannelState's
     * GXSetTevKColor calls (pendingRenderFlags bits 0x2000/0x4000/0x8000/
     * 0x10000) - here index DOES match the GX_KCOLOR0-3 register id
     * directly, no rotation. */
    GXColor tevKColorCache[4];
    TexCoordGenRecord texGens[8];        /* +0xB14 */
    u32 dttMtxDirtyMask;                 /* +0xB34: bit n -> dttMtx[n] needs GXLoadTexMtxImm */
    u8 padB38[8];
    Mtx44 dttMtx[20];                    /* +0xB40: GX_DTTMTX0-19 (SetChannelMtx chan 0x10-0x23) */
    u8 indStageMask;                     /* +0x1040 */
    u8 appliedIndStageMask;              /* +0x1041 */
    u16 indMtxDirtyMask;                 /* +0x1042 */
    IndTexMtxRecord indMtx[9];           /* +0x1044 */
    IndTexOrderRecord indTexOrder[4];    /* +0x1140 */
    TevSwapModeRecord tevSwapTables[4];  /* +0x1150 */
    f32 orthoNear; /* set to 0.0f by ResetRenderState */
    /* Cull winding-flip flag: when set, RenderOptionCode 0x16 swaps
     * GX_CULL_FRONT/BACK before storing cullModeValue. */
    u8 windingFlipped;
    /* Message-texture-cache array base (0x24-byte entries, indexed with
     * GetTextureCacheSlot). Set by SetTexBindingCacheBase; read by
     * BindTexture, BindTextRenderState and LoadTextureCacheImage. A
     * different array from texObjCache below (0x40-byte entries). */
    void *texBindingCache;
    TexObjCache *texObjCache;       /* +0x116C: the loaded textures */
    TexObjCacheEntry *texObjs[8];  /* +0x1170: bound to GX_TEXMAP0-7 by GXLoadTexObj when texObjDirtyMask says so */
    Mtx44 texMtx[10];      /* +0x1190: GX_TEXMTX0-9 (SetChannelMtx chan 6-15) */
    Vec reflectionCenter;  /* +0x1410: copied in by SetReflectionCenter; transformed by chanMtx[2] in ApplyDrawItemList */
    u8 pad141C[4];
} RenderState;

/* The one render-state object (.bss 0x8029A810, 0x1420 bytes). */
extern RenderState g_renderState;

/* A partial-screen copy target: FinishFrameCopy calls
 * GXSetTexCopySrc(0, 0, width, height), GXSetTexCopyDst(width, height,
 * format, 0) and GXCopyTex(texturePtr, clear) with it. */
typedef struct BoxDims {
    u16 width;
    u16 height;
    u8 format; /* GXTexFmt */
    u8 pad5[0xC - 0x5];
    s32 texturePtr;
} BoxDims;

/* Every RenderOptionCode value SetRenderOption handles. Values with only a
 * hex-suffixed name write a RenderState field whose GX purpose is unknown;
 * the others feed a known GX call (GXSetCullMode, GXSetDither,
 * GXSetColorUpdate/GXSetAlphaUpdate, GXSetTevColor, ...). SetRenderOption
 * ignores every value not listed here (most of the 0-0x10E range). */
typedef enum RenderOptionCode {
    RENDER_OPTION_Z_COMPARE_ENABLE = 7,     /* GXSetZMode's compare-enable flag - see FinishFrameCopy's own GXSetZMode call */
    RENDER_OPTION_Z_UPDATE_ENABLE = 0xE,    /* GXSetZMode's update-enable flag */
    RENDER_OPTION_ALPHA_COMPARE_ENABLE = 0xF, /* GXSetAlphaCompare's enable flag */
    RENDER_OPTION_BLEND_SRC_FACTOR = 0x13,  /* GXSetBlendMode's src-factor param, masked to 3 bits before use */
    RENDER_OPTION_BLEND_DST_FACTOR = 0x14,  /* GXSetBlendMode's dst-factor param, masked to 3 bits before use */
    RENDER_OPTION_NOP_15 = 0x15,             /* handled, but does nothing - like RENDER_OPTION_NOP */
    RENDER_OPTION_CULL_MODE = 0x16,         /* swaps GX_CULL_FRONT/GX_CULL_BACK first if RenderState.cullMode (the flip flag, +0x1164) is set */
    RENDER_OPTION_Z_COMPARE_FUNC = 0x17,    /* GXSetZMode's GXCompare function */
    RENDER_OPTION_ALPHA_COMPARE_REF0 = 0x18,  /* GXSetAlphaCompare's ref0 param */
    RENDER_OPTION_ALPHA_COMPARE_COMP0 = 0x19, /* GXSetAlphaCompare's comp0 param */
    RENDER_OPTION_DITHER_ENABLE = 0x1A,     /* applied immediately with GXSetDither */
    RENDER_OPTION_BLEND_ENABLE = 0x1B,      /* GXSetBlendMode's enable flag */
    RENDER_OPTION_FOG_ENABLE_ALIAS = 0x1C,  /* direct shorthand for RENDER_OPTION_FOG_ENABLE - writes fogEnable, as 0x30's case does */
    RENDER_OPTION_UNUSED_1D = 0x1D,          /* stored in option1DValue, which nothing reads; the only code that always writes, no "if changed" dedup check */
    RENDER_OPTION_FOG_COLOR = 0x22,         /* GXSetFog's packed GXColor param */
    RENDER_OPTION_FOG_TYPE = 0x23,          /* GXSetFog's GXFogType param - shares its target field with RENDER_OPTION_FOG_TYPE_ALIAS */
    RENDER_OPTION_FOG_START_Z = 0x24,       /* GXSetFog's startZ param */
    RENDER_OPTION_FOG_END_Z = 0x25,         /* GXSetFog's endZ param */
    RENDER_OPTION_DEPTH_BIAS = 0x2F,        /* also recomputes an early-struct derived f32 (base+0xE8) from projDepthScale + this value */
    RENDER_OPTION_FOG_ENABLE = 0x30,        /* GXSetFog's enable flag - RENDER_OPTION_FOG_ENABLE_ALIAS (0x1C) writes the same field */
    RENDER_OPTION_CLIP_MODE = 0x88,         /* GXSetClipMode's param, applied via FlushChannelState */
    RENDER_OPTION_LIGHTING_ENABLED = 0x89,  /* gates the light-mask flush cluster - see lightEnableMask/lightRequestMask/lightMaskDirty/appliedLightMask */
    RENDER_OPTION_UNUSED_8B = 0x8B,          /* stored in option8BValue, which nothing reads; the only code besides 0x1D that sets no pendingRenderFlags dirty bit */
    RENDER_OPTION_FOG_TYPE_ALIAS = 0x8C,    /* direct shorthand for RENDER_OPTION_FOG_TYPE - writes fogType, as 0x23's case does */
    RENDER_OPTION_NOP_8F = 0x8F,             /* no case in SetRenderOption; DrawBillboardNode resets it to 0 */
    RENDER_OPTION_NOP = 0x98,              /* handled, but does nothing */
    RENDER_OPTION_COLOR_ALPHA_UPDATE = 0xA8, /* changed bits 0-2 call GXSetColorUpdate, bit 3 calls GXSetAlphaUpdate */
    RENDER_OPTION_BLEND_TYPE = 0xAB,        /* GXSetBlendMode's type param (primary byte); when set to 2, also writes blendLogicOp from arg1's high byte */
    RENDER_OPTION_ALPHA_COMPARE_OP = 0x100,   /* GXSetAlphaCompare's op param */
    RENDER_OPTION_ALPHA_COMPARE_REF1 = 0x101, /* GXSetAlphaCompare's ref1 param */
    RENDER_OPTION_ALPHA_COMPARE_COMP1 = 0x102,/* GXSetAlphaCompare's comp1 param */
    RENDER_OPTION_Z_COMP_LOC = 0x103,       /* GXSetZCompLoc's param, applied via FlushChannelState */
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

/* RENDER_OPTION_COLOR_ALPHA_UPDATE value: which framebuffer channels are written. */
#define COLOR_ALPHA_UPDATE_COLOR 0x7 /* bits 0-2: GXSetColorUpdate */
#define COLOR_ALPHA_UPDATE_ALPHA 0x8 /* bit 3: GXSetAlphaUpdate */
#define COLOR_ALPHA_UPDATE_ALL 0xF

/* TexCoordGenRecord.mode */
#define TEXGEN_MODE_POST_MTX_MASK 0x7F
#define TEXGEN_MODE_NORMALIZE 0x80
#define TEXGEN_MODE_DISABLED 0xFF

#define VTX_DESC_ALL_ATTRS_DIRTY 0xFFF /* VtxDescRecord.dirtyMask: all 12 attributes */
#define RS_STAGE_COUNT_UNSET 0xFF      /* numTevStages / numIndStages before the first flush: forces a GXSetNum...Stages */

/* SetCopyClearParams's `clearMode` argument. Every caller passes both
 * CLEAR_PARAM_ENABLE_COPY_CLEAR and CLEAR_PARAM_ENABLE_Z_UPDATE; see
 * RenderState.clearMode for what each bit does. */
typedef enum ClearParamFlags {
    CLEAR_PARAM_ENABLE_COPY_CLEAR = 1 << 0, /* becomes (clearMode != 0)'s contribution to GXCopyTex's/GXCopyDisp's own "clear" GXBool argument */
    CLEAR_PARAM_ENABLE_Z_UPDATE   = 1 << 1, /* mirrored into RenderOptionCode 0xE (zUpdateEnable) by FinishFrameCopy */
    CLEAR_PARAM_DIRTY             = 1 << 7
} ClearParamFlags;

#endif
