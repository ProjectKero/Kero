#ifndef GXINIT_H
#define GXINIT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXTexture.h>

/* GXTexRegion/GXTlutRegion (used below for GXData's TexRegions0-2/
 * TlutRegions arrays) and GXFifoObj are already declared in
 * GXTexture.h/GXFifo.h - their real 0x10/0x80-byte sizes independently
 * confirmed there earlier, and again here via GXInit's TexRegions0/1/2[8]/
 * TlutRegions[20] array strides (addi ...,0x10 per loop step) - consistent
 * with the existing declarations, no new type needed. */

/* GXColor: real SDK struct (pikmin2 Dolphin/GX/GXTypes.h), 4 packed u8s -
 * used here for GXSetCopyClear/GXSetChanAmbColor/GXSetChanMatColor/GXSetFog
 * calls in __GXInitGX (all still fn_-prefixed/unconfirmed, but need this
 * type to declare their real by-value-GXColor signatures). */
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

/* GXCompare: real SDK enum (pikmin2 Dolphin/GX/GXEnum.h). */
typedef enum GXCompare {
    GX_NEVER = 0,
    GX_LESS = 1,
    GX_EQUAL = 2,
    GX_LEQUAL = 3,
    GX_GREATER = 4,
    GX_NEQUAL = 5,
    GX_GEQUAL = 6,
    GX_ALWAYS = 7
} GXCompare;

#define GX_BP_REG_TEVREG0LO 0xE0
#define GX_BP_REG_TEVREG0HI 0xE1

/* GXLightObj: opaque (real SDK size 0x40, pikmin2 Dolphin/GX/GXTypes.h). */
typedef struct GXLightObj {
    u8 padding[0x40];
} GXLightObj;

/* GXLightObjPriv: real internal layout (pikmin2 Dolphin/GX/GXTypes.h
 * __GXLightObjPriv), used by the GXInitLight/GXLoadLightObjImm cluster. */
typedef struct GXLightObjPriv {
    u32 reserved[3]; /* 0x00 */
    GXColor color;   /* 0x0C */
    f32 a[3];        /* 0x10 - angle-attenuation coefficients */
    f32 k[3];        /* 0x1C - distance-attenuation coefficients */
    f32 lpos[3];     /* 0x28 - diffuse: position; specular: direction */
    f32 ldir[3];     /* 0x34 - diffuse: direction; specular: half-angle */
} GXLightObjPriv;

/* GXLightID: real SDK bitmask enum (pikmin2 Dolphin/GX/GXEnum.h). */
typedef enum GXLightID {
    GX_LIGHT_NULL = 0x0,
    GX_LIGHT0 = 0x1,
    GX_LIGHT1 = 0x2,
    GX_LIGHT2 = 0x4,
    GX_LIGHT3 = 0x8,
    GX_LIGHT4 = 0x10,
    GX_LIGHT5 = 0x20,
    GX_LIGHT6 = 0x40,
    GX_LIGHT7 = 0x80,
    GX_MAX_LIGHT = 0x100
} GXLightID;

/* GXSpotFn/GXDistAttnFn: real SDK enums (pikmin2 Dolphin/GX/GXEnum.h). */
typedef enum GXSpotFn {
    GX_SP_OFF = 0,
    GX_SP_FLAT = 1,
    GX_SP_COS = 2,
    GX_SP_COS2 = 3,
    GX_SP_SHARP = 4,
    GX_SP_RING1 = 5,
    GX_SP_RING2 = 6
} GXSpotFn;

typedef enum GXDistAttnFn {
    GX_DA_OFF = 0,
    GX_DA_GENTLE = 1,
    GX_DA_MEDIUM = 2,
    GX_DA_STEEP = 3
} GXDistAttnFn;

#define GX_LARGE_NUMBER 1.0e+18f

#define GX_XF_REG_AMBIENT0 0x100A

/* GXTlutObjPriv: real internal layout of GXTlutObj (pikmin2 Dolphin/GX/GXTypes.h). */
typedef struct GXTlutObjPriv {
    u32 unk0;
    u32 unk4;
    u16 numEntries;
    u8 pad[2];
} GXTlutObjPriv;

/* GXVtxAttrFmtList: real SDK struct - fields CONFIRMED via direct disasm of
 * GXSetVtxAttrFmtv (real Kero address 0x800EB470, matches pikmin2's exactly
 * in size 0x280) while landing GXInit.c/__GXInitGX: offsets 0x0/0x4/0x8/0xC
 * read directly (lwz/lbz) as mAttr/mCount/mType/mFrac. */
typedef struct GXVtxAttrFmtList {
    s32 mAttr;
    s32 mCount;
    s32 mType;
    u8 mFrac;
} GXVtxAttrFmtList;

/* GXRenderModeObjKero: real SDK struct (pikmin2 Dolphin/GX/GXTypes.h
 * GXRenderModeObj), used for the 4 real render-mode data objects
 * (GXNtsc480IntDf/GXPal528IntDf/GXMpal480IntDf/GXEurgb60Hz480IntDf)
 * __GXInitGX selects between via VIGetTvFormat(). Named "Kero" to avoid
 * colliding if a real GXRenderModeObj type gets landed later with a
 * possibly different confirmed layout. Fields fbWidth/efbHeight/xfbHeight/
 * viHeight/field_rendering/aa CONFIRMED via direct disasm of __GXInitGX
 * (real lhz/lbz offsets 0x4/0x6/0x8/0x10/0x18/0x19 - matches pikmin2's
 * documented offsets exactly). sample_pattern/vfilter offsets CONFIRMED
 * at 0x1A/0x32 - NOTE this is 2 bytes earlier than pikmin2's own doc
 * comments claim (_1C/_34) - pikmin2's comments appear to have a minor
 * documentation error; Kero's own disasm (immediately following
 * field_rendering@0x18 and aa@0x19 with zero padding) is trusted here per
 * this project's standing "trust disasm over reference source" rule. Total
 * size 0x3C confirmed via symbols.txt auto-detected sizes for all 4 real
 * objects. */
typedef struct GXRenderModeObjKero {
    u32 viTVmode;            /* 0x00 */
    u16 fbWidth;              /* 0x04 */
    u16 efbHeight;             /* 0x06 */
    u16 xfbHeight;             /* 0x08 */
    u16 viXOrigin;             /* 0x0A */
    u16 viYOrigin;             /* 0x0C */
    u16 viWidth;               /* 0x0E */
    u16 viHeight;              /* 0x10 */
    s32 xFBmode;              /* 0x14 - confirmed signed via GXAdjustForOverscan's
                               * `cmpwi` (not `cmplwi`) comparison against 0 */
    u8 field_rendering;       /* 0x18 */
    u8 aa;                     /* 0x19 */
    u8 sample_pattern[12][2]; /* 0x1A */
    u8 vfilter[7];             /* 0x32 */
} GXRenderModeObjKero;

/* Mtx: real SDK typedef (pikmin2 Dolphin/mtx.h) - a plain 3x4 f32 array,
 * not confirmed field-by-field here since GXInit.c only ever builds an
 * identity matrix and passes it straight through to GXLoadPosMtxImm/
 * GXLoadNrmMtxImm/GXLoadTexMtxImm (all still fn_-prefixed/unconfirmed). */
typedef f32 Mtx[3][4];

/* Texture/TLUT cache region counts - offsets confirmed via GXInit's three
 * GXInitTexCacheRegion loops and two GXInitTlutRegion loops (real disasm
 * addi immediates: 0x208, 0x288, 0x308, 0x388, each stride 0x10). */
#define GX_MAX_TEXMAP 8
#define GX_MAX_TLUT 16
#define GX_MAX_BIGTLUT 4
#define GX_MAX_TLUT_ALL (GX_MAX_TLUT + GX_MAX_BIGTLUT)

/* Kero's GXData layout matches the real SDK's (confirmed against pikmin2's
 * byte-identical-SDK Dolphin/GX/GXData.h, and cross-checked against tww/
 * ac-decomp for the display-list/misc-token fields) for every field named
 * below - all confirmed via Kero's own disasm, most of them nailed down
 * while landing GXInit/__GXInitGX (see tools/pikmin2_worklist.txt session
 * notes), with the rest (cpEnable/cpStatus/cpClr, suTs0/suTs1, tref/iref/
 * bpMask, tImage0/tMode0) independently confirmed earlier via disasm of
 * GXHardware's GXCPInterruptHandler pattern, __SetSURegs, and
 * __GXSetSUTexRegs/__GXFlushTextureState respectively. This build's struct
 * is the same overall size as pikmin2's (0x5B0), unlike tww's much
 * smaller/differently-laid-out version. Only fields actually confirmed via
 * Kero's own disasm are named; everything else is padding, even where
 * pikmin2 has a name for it.
 *
 * NOTE on inDispList/dlSaveContext/abtWaitPECopy: an earlier session's
 * GXMisc.c had these swapped/short by one (GXSetMisc's token==2/
 * GX_MT_DL_SAVE_CONTEXT case was writing into a field named "inDispList",
 * token==3/GX_MT_ABORT_WAIT_COPYOUT into a field named "dlSaveContext", and
 * there was no third field at all). Cross-checking ac-decomp's real
 * GXMisc.c + GXEnum.h (GX_MT_NULL=0, GX_MT_XF_FLUSH=1,
 * GX_MT_DL_SAVE_CONTEXT=2, GX_MT_ABORT_WAIT_COPYOUT=3) shows token 2 must
 * write dlSaveContext and token 3 must write abtWaitPECopy, not the
 * reverse - and with that correction (offsets shifted to 0x5A8/0x5A9/0x5AA),
 * GXInit's own 3 sequential byte writes (values 0,1,1) line up EXACTLY with
 * pikmin2's `inDispList=GX_FALSE; dlSaveContext=GX_TRUE;
 * abtWaitPECopy=GX_TRUE;` with no divergence at all. Fixed here and in
 * GXMisc.c's GXSetMisc. */
typedef struct GXData {
    u16 vNumNot;    /* 0x000 */
    u16 bpSentNot;  /* 0x002 */
    u16 vNum;       /* 0x004 */
    u16 vLim;       /* 0x006 */
    u32 cpEnable;   /* 0x008 - confirmed via GXHardware's GXCPInterruptHandler pattern (see pikmin2's GXData.h) */
    u32 cpStatus;   /* 0x00C */
    u32 cpClr;      /* 0x010 */
    u32 vcdLo;      /* 0x014 */
    u32 vcdHi;      /* 0x018 */
    u32 vatA[8];    /* 0x01C */
    u32 vatB[8];    /* 0x03C */
    u32 vatC[8];    /* 0x05C */
    u32 lpSize;     /* 0x07C - confirmed via GXInit (GX_SET_REG w/ reg id 0x22) */
    u32 matIdxA;    /* 0x080 */
    u32 matIdxB;    /* 0x084 */
    u32 indexBase[4];   /* 0x088 */
    u32 indexStride[4]; /* 0x098 */
    u32 ambColor[2]; /* 0x0A8 - confirmed via pikmin2's byte-identical-SDK GXData.h offset match */
    u32 matColor[2]; /* 0x0B0 */
    u32 suTs0[8];   /* 0x0B8 - confirmed via disasm of __SetSURegs / GXInit (reg ids 0x30+i*2), sizes verbatim from pikmin2's GXData.h */
    u32 suTs1[8];   /* 0x0D8 - confirmed via GXInit (reg ids 0x31+i*2) */
    u32 suScis0;    /* 0x0F8 - confirmed via GXInit (reg id 0x20) */
    u32 suScis1;    /* 0x0FC - confirmed via GXInit (reg id 0x21) */
    u32 tref[8];    /* 0x100 - confirmed via disasm of __GXSetSUTexRegs / GXInit (reg ids 0x28+i/2) */
    u32 iref;       /* 0x120 - confirmed via GXInit (reg id 0x27) */
    u32 bpMask;     /* 0x124 - confirmed via disasm of __GXFlushTextureState (GX_BP_LOAD_REG(gx->bpMask) pattern) / GXInit (reg id 0x0F, value 0xFF) */
    u8 pad128[0x130 - 0x128]; /* pikmin2: IndTexScale0/1 - not confirmed here */
    u32 tevc[16];   /* 0x130 - confirmed via GXInit loop (reg ids 0xC0+i*2) */
    u32 teva[16];   /* 0x170 - confirmed via GXInit loop (reg ids 0xC1+i*2) */
    u32 tevKsel[8]; /* 0x1B0 - confirmed via GXInit loop (reg ids 0xF6+i/2) */
    u32 cmode0;     /* 0x1D0 - confirmed via GXInit (reg id 0x41) */
    u32 cmode1;     /* 0x1D4 - confirmed via GXInit (reg id 0x42) */
    u32 zmode;      /* 0x1D8 - confirmed via GXInit (reg id 0x40) */
    u32 peCtrl;      /* 0x1DC - confirmed via GXInit (reg id 0x43) */
    u32 cpDispSrc;    /* 0x1E0 - confirmed via pikmin2's byte-identical-SDK GXData.h offset match */
    u32 cpDispSize;   /* 0x1E4 */
    u32 cpDispStride; /* 0x1E8 */
    u32 cpDisp;     /* 0x1EC - confirmed via GXSetDispCopyGamma (GX_SET_REG bits 23-24) */
    u32 cpTexSrc;  /* 0x1F0 - confirmed via pikmin2's byte-identical-SDK GXData.h offset match */
    u32 cpTexSize; /* 0x1F4 */
    u32 cpTexStride; /* 0x1F8 - confirmed via GXCopyTex (GX_BP_LOAD_REG(gx->cpTexStride)) */
    u32 cpTex;      /* 0x1FC - confirmed via GXInit (rlwimi bits 23-24, value 0) */
    GXBool cpTexZ;  /* 0x200 - confirmed via GXSetTexCopyDst/GXCopyTex */
    u8 pad201[0x204 - 0x201];
    u32 genMode;    /* 0x204 */
    GXTexRegion TexRegions0[GX_MAX_TEXMAP]; /* 0x208 - confirmed via GXInit's 3 GXInitTexCacheRegion loops */
    GXTexRegion TexRegions1[GX_MAX_TEXMAP]; /* 0x288 */
    GXTexRegion TexRegions2[GX_MAX_TEXMAP]; /* 0x308 */
    GXTlutRegion TlutRegions[GX_MAX_TLUT_ALL]; /* 0x388 - confirmed via GXInit's 2 GXInitTlutRegion loops (16 small + 4 big) */
    GXTexRegion* (*texRegionCallback)(const GXTexObj*, s32); /* 0x4C8 - confirmed via disasm of GXSetTexRegionCallback */
    GXTlutRegion* (*tlutRegionCallback)(u32); /* 0x4CC - confirmed via disasm of GXSetTlutRegionCallback */
    u32 nrmType;    /* 0x4D0 - confirmed via pikmin2's GXData.h offset match, load-bearing (see GXAttr.c) */
    u8 hasNrms;     /* 0x4D4 - load-bearing (see GXAttr.c) */
    u8 hasBiNrms;   /* 0x4D5 - load-bearing (see GXAttr.c) */
    u8 pad4D6[0x4D8 - 0x4D6];
    u32 projType;   /* 0x4D8 - confirmed via GXSetProjection */
    f32 projMtx[6]; /* 0x4DC - confirmed via GXSetProjection */
    f32 vpLeft;     /* 0x4F4 - confirmed via GXSetViewport/GXSetViewportJitter */
    f32 vpTop;      /* 0x4F8 */
    f32 vpWd;       /* 0x4FC */
    f32 vpHt;       /* 0x500 */
    f32 vpNearz;    /* 0x504 */
    f32 vpFarz;     /* 0x508 */
    f32 zOffset;    /* 0x50C - confirmed via GXInit (float 0.0f, matches pikmin2 literally) */
    f32 zScale;     /* 0x510 - confirmed via GXInit (float 16777216.0f = 2^24, matches pikmin2 literally) */
    u32 tImage0[8]; /* 0x514 - confirmed via disasm of __SetSURegs, sizes verbatim from pikmin2's GXData.h */
    u32 tMode0[8];  /* 0x534 */
    u32 texmapId[16]; /* 0x554 - confirmed via disasm of __GXSetSUTexRegs / GXInit loop (value 0xFF = GX_TEXMAP_NULL) */
    u32 tcsManEnab;   /* 0x594 - confirmed via GXInit (value 0) */
    u32 tevTcEnab;    /* 0x598 - confirmed via GXInit (value 0) */
    u8 pad59C[0x5A4 - 0x59C]; /* pikmin2: perf0/perf1 - not confirmed here */
    u32 perfSel;    /* 0x5A4 - confirmed via GXInit (rlwimi bits 24-27, value 0) */
    u8 inDispList;    /* 0x5A8 - confirmed via GXInit (value 0/GX_FALSE) */
    u8 dlSaveContext; /* 0x5A9 - confirmed via GXInit (value 1/GX_TRUE) + GXSetMisc token 2 (GX_MT_DL_SAVE_CONTEXT) */
    u8 abtWaitPECopy; /* 0x5AA - confirmed via GXInit (value 1/GX_TRUE) + GXSetMisc token 3 (GX_MT_ABORT_WAIT_COPYOUT) */
    u8 dirtyVAT;    /* 0x5AB */
    u32 dirtyState; /* 0x5AC */
} GXData;

extern GXData* const __GXData;

/* __peReg: already-confirmed real symbol (see GXFifo.c's __piReg/__cpReg,
 * same hardware-register-pointer cluster) - PE (pixel engine) reg block. */
extern void *__peReg;
#define GX_GET_PE_REG(offset) (*(volatile u16 *)((volatile u16 *)(__peReg) + (offset)))
#define GX_SET_PE_REG(offset, val) (*(volatile u16 *)((volatile u16 *)(__peReg) + (offset)) = (val))

typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);

void GXSetDrawSync(u16 token);
void GXDrawDone(void);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback callback);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback);

#define GX_CHECK_FLUSH() (!(*(u32 *)(&__GXData->vNumNot)))

GXFifoObj *GXInit(void *base, u32 size);
void __GXInitGX(void);

/* __GXShutdown/__GXDefaultTexRegionCallback/__GXDefaultTlutRegionCallback:
 * real names/addresses confirmed (live immediately before GXInit in
 * pikmin2's real GXInit.c, and their Kero addresses are contiguous and end
 * exactly at GXInit's start) - real bodies not yet ported. */
BOOL __GXShutdown(BOOL final);
GXTexRegion *__GXDefaultTexRegionCallback(const GXTexObj *obj, s32 id);
GXTlutRegion *__GXDefaultTlutRegionCallback(u32 tlut);

#endif /* GXINIT_H */
