#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXInit.h>

#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))

/* ---- local hardware-register plumbing (matches pikmin2's Dolphin/GX/
 * GXHardware.h + Dolphin/OS/OSUtil.h - not shared project-wide yet, so
 * kept file-local here rather than guessed into a new shared header). ---- */
#define GX_PI_ADDR  (0x0C003000)
#define GX_CP_ADDR  (0x0C000000)
#define GX_PE_ADDR  (0x0C001000)
#define GX_MEM_ADDR (0x0C004000)

#define OSPhysicalToUncached(paddr)  ((void*)((u32)(paddr) + 0xC0000000))
#define OSUncachedToPhysical(ucaddr) ((u32)((u8*)(ucaddr) -0xC0000000))

/* GX_BP_LOAD_REG/GX_CP_LOAD_REG/GX_XF_LOAD_REG/GX_SET_CP_REG already come
 * from GXFifo.h (included via GXInit.h) - confirmed functionally identical
 * to what direct disasm shows here (0x61/8/0x10 command bytes), so no
 * local redefinition needed. */

/* __rlwimi: MWCC register-level intrinsic mapping directly to the PPC
 * `rlwimi` instruction (declared exactly as tww's global.h does - a plain
 * extern with this exact name is what makes MWCC recognize it as a
 * builtin). Confirmed needed: a hand-rolled mask-and-or macro (tried
 * first) compiled to a DIFFERENT-but-equivalent instruction sequence
 * (clrlwi/oris/etc) instead of the real rlwimi diff showed, even though
 * that same idiom works for GXMisc.c's simpler single-field cases - this
 * macro's more generic runtime-computed-looking mask expression didn't
 * fold the same way. */
extern int __rlwimi(int, int, int, int, int);

/* GX_SET_REG (packs `x` into bitfield [st,end], IBM/PowerPC bit numbering,
 * bit 0 = MSB) already comes from GXFifo.h (included via GXInit.h) and
 * expands through __rlwimi exactly as here - only the extern declaration
 * above is still needed locally (GXFifo.h's macro references __rlwimi but
 * doesn't declare it; a plain extern with this exact name is what makes
 * MWCC recognize it as a builtin). */

static GXFifoObj FifoObj;
static GXData gxData;
GXData* const __GXData = &gxData;

char* __GXVersion = "<< Dolphin SDK - GX\trelease build: Nov 26 2003 05:19:07 (0x2301) >>";

void* __piReg = NULL;
void* __cpReg = NULL;
void* __peReg = NULL;
void* __memReg = NULL;

static u16 DefaultTexData[] ATTRIBUTE_ALIGN(32) = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

static GXVtxAttrFmtList GXDefaultVATList[] = {
    { 9, 4, 4, 0 },   /* GX_VA_POS,  GX_POS_XYZ,  GX_F32 */
    { 10, 4, 4, 0 },  /* GX_VA_NRM,  GX_NRM_XYZ,  GX_F32 */
    { 11, 2, 5, 0 },  /* GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8 */
    { 12, 2, 5, 0 },  /* GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8 */
    { 13, 1, 4, 0 },  /* GX_VA_TEX0, GX_TEX_ST,   GX_F32 */
    { 14, 1, 4, 0 },  /* GX_VA_TEX1 */
    { 15, 1, 4, 0 },  /* GX_VA_TEX2 */
    { 16, 1, 4, 0 },  /* GX_VA_TEX3 */
    { 17, 1, 4, 0 },  /* GX_VA_TEX4 */
    { 18, 1, 4, 0 },  /* GX_VA_TEX5 */
    { 19, 1, 4, 0 },  /* GX_VA_TEX6 */
    { 20, 1, 4, 0 },  /* GX_VA_TEX7 */
    { 255, 0, 0, 0 }, /* GX_VA_NULL, GX_COMPCNT_NULL, GX_COMP_NULL */
};

static f32 GXDefaultProjData[] = { 1.0f, 0.0f, 1.0f, 0.0f, -1.0f, -2.0f, 0.0f };

static u32 GXTexRegionAddrTable[] = {
    0x00000, 0x10000, 0x20000, 0x30000, 0x40000, 0x50000, 0x60000, 0x70000, 0x08000, 0x18000, 0x28000, 0x38000,
    0x48000, 0x58000, 0x68000, 0x78000, 0x00000, 0x90000, 0x20000, 0xB0000, 0x40000, 0x98000, 0x60000, 0xB8000,
    0x80000, 0x10000, 0xA0000, 0x30000, 0x88000, 0x50000, 0xA8000, 0x70000, 0x00000, 0x90000, 0x20000, 0xB0000,
    0x40000, 0x90000, 0x60000, 0xB0000, 0x80000, 0x10000, 0xA0000, 0x30000, 0x80000, 0x50000, 0xA0000, 0x70000,
};

/* __GXShutdown/__GXDefaultTexRegionCallback/__GXDefaultTlutRegionCallback
 * live immediately before GXInit in pikmin2's real GXInit.c (confirmed:
 * their Kero addresses 0x800E92D8/0x800E93D4/0x800E93F8 are contiguous and
 * end exactly at GXInit's start, 0x800E9588) but sit OUTSIDE this file's
 * claimed 0x800E9588-0x800EA658 range (still an unclaimed auto blob) - so
 * they're only extern-declared here, not defined. */
extern BOOL __GXShutdown(BOOL final);
extern GXTexRegion* __GXDefaultTexRegionCallback(const GXTexObj* obj, s32 id);
extern GXTlutRegion* __GXDefaultTlutRegionCallback(u32 tlut);

static OSResetFunctionInfo GXResetFuncInfo = { __GXShutdown, 127 };

/* forward declaration - __GXInitGX is called from GXInit, defined below */
void __GXInitGX(void);

/* ---- already-landed dependencies (real names, defined elsewhere) ---- */
extern void __GXFifoInit(void);
extern void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size);
extern void GXSetCPUFifo(GXFifoObj* fifo);
extern void GXSetGPFifo(GXFifoObj* fifo);
extern void __GXPEInit(void);
extern void __GXSetIndirectMask(u32 mask);
extern void __GXFlushTextureState(void);
extern void __GXSetTmemConfig(s32 mode);
extern void GXSetMisc(s32 token, u32 val);
extern u32 VIGetTvFormat(void);

/* ---- render-mode data objects (real names/addresses confirmed via the
 * VIGetTvFormat-return switch inside __GXInitGX matching pikmin2's
 * VI_NTSC/VI_PAL/VI_MPAL/VI_EURGB60 case values 0/1/2/5 exactly). ---- */
extern GXRenderModeObjKero GXNtsc480IntDf;
extern GXRenderModeObjKero GXPal528IntDf;
extern GXRenderModeObjKero GXMpal480IntDf;
extern GXRenderModeObjKero GXEurgb60Hz480IntDf;

/**
 * @note Address: N/A
 * @note Size: 0x40
 */
static void EnableWriteGatherPipe(void) {
    u32 hid2; /* r31 */
    hid2 = PPCMfhid2();
    PPCMtwpar(OSUncachedToPhysical((void*) GXFIFO_ADDR));
    hid2 |= 0x40000000;
    PPCMthid2(hid2);
}

/**
 * @note Address: N/A
 * @note Size: 0x28
 */
static void DisableWriteGatherPipe(void) {
    u32 hid2;
    hid2 = PPCMfhid2();
    hid2 &= ~0x40000000;
    PPCMthid2(hid2);
}

/**
 * @note Address: 0x800E9588
 * @note Size: 0x798
 *
 * Confirmed real logic via direct disasm cross-check against pikmin2's
 * byte-identical-SDK GXInit.c (every literal value/offset in this body was
 * read off real Kero disasm, not assumed from pikmin2 - see
 * tools/pikmin2_worklist.txt session notes / kero_pikmin2_port_worklist.md
 * for the full trail). The ONE real divergence this session found (versus
 * an EARLIER, now-corrected, misreading) turned out to be a false alarm:
 * after fixing GXMisc.c's swapped inDispList/dlSaveContext/abtWaitPECopy
 * field mapping (see GXInit.h), GXInit's 3 flag writes match pikmin2's
 * `inDispList=GX_FALSE; dlSaveContext=GX_TRUE; abtWaitPECopy=GX_TRUE;`
 * with NO divergence.
 */
GXFifoObj* GXInit(void* base, u32 size) {
    static u32 resetFuncRegistered = 0;
    u32 i;
    u32 pad;  /* for stack matching */
    u32 pad2; /* for stack matching */

    OSRegisterVersion(__GXVersion);
    __GXData->inDispList = 0;
    __GXData->dlSaveContext = 1;
    __GXData->abtWaitPECopy = 1;

    __GXData->tcsManEnab = 0;
    __GXData->tevTcEnab = 0;

    GXSetMisc(1, 0);

    __piReg = (void*) OSPhysicalToUncached(GX_PI_ADDR);
    __cpReg = (void*) OSPhysicalToUncached(GX_CP_ADDR);
    __peReg = (void*) OSPhysicalToUncached(GX_PE_ADDR);
    __memReg = (void*) OSPhysicalToUncached(GX_MEM_ADDR);

    __GXFifoInit();

    GXInitFifoBase(&FifoObj, base, size);
    GXSetCPUFifo(&FifoObj);
    GXSetGPFifo(&FifoObj);

    if (!resetFuncRegistered) {
        OSRegisterResetFunction(&GXResetFuncInfo);
        resetFuncRegistered = 1;
    }

    __GXPEInit();
    EnableWriteGatherPipe();

    __GXData->genMode = 0;
    GX_SET_REG(__GXData->genMode, 0, 0, 7);

    __GXData->bpMask = 255;
    GX_SET_REG(__GXData->bpMask, 0xF, 0, 7);

    __GXData->lpSize = 0;
    GX_SET_REG(__GXData->lpSize, 34, 0, 7);

    for (i = 0; i < 16; i++) { /* GX_MAXTEVSTAGE */
        __GXData->tevc[i] = 0;
        __GXData->teva[i] = 0;
        __GXData->tref[i / 2] = 0;
        __GXData->texmapId[i] = 0xFF; /* GX_TEXMAP_NULL */

        GX_SET_REG(__GXData->tevc[i], 0xC0 + i * 2, 0, 7);
        GX_SET_REG(__GXData->teva[i], 0xC1 + i * 2, 0, 7);
        GX_SET_REG(__GXData->tevKsel[i / 2], 0xF6 + i / 2, 0, 7);
        GX_SET_REG(__GXData->tref[i / 2], 0x28 + i / 2, 0, 7);
    }

    __GXData->iref = 0;
    GX_SET_REG(__GXData->iref, 0x27, 0, 7);

    for (i = 0; i < 8; i++) { /* GX_MAX_TEXCOORD */
        __GXData->suTs0[i] = 0;
        __GXData->suTs1[i] = 0;

        GX_SET_REG(__GXData->suTs0[i], 0x30 + i * 2, 0, 7);
        GX_SET_REG(__GXData->suTs1[i], 0x31 + i * 2, 0, 7);
    }

    GX_SET_REG(__GXData->suScis0, 0x20, 0, 7);
    GX_SET_REG(__GXData->suScis1, 0x21, 0, 7);

    GX_SET_REG(__GXData->cmode0, 0x41, 0, 7);
    GX_SET_REG(__GXData->cmode1, 0x42, 0, 7);

    GX_SET_REG(__GXData->zmode, 0x40, 0, 7);
    GX_SET_REG(__GXData->peCtrl, 0x43, 0, 7);

    GX_SET_REG(__GXData->cpTex, 0, 23, 24);

    __GXData->zScale = 1.6777216E7f;
    __GXData->zOffset = 0.0f;

    __GXData->dirtyState = 0;
    __GXData->dirtyVAT = 0;

    {
        u32 val1;
        u32 val2;

        val2 = OS_BUS_CLOCK / 500;

        __GXFlushTextureState();

        val1 = (val2 / 2048) | 0x69000400;

        GX_BP_LOAD_REG(val1);

        __GXFlushTextureState();

        val1 = (val2 / 4224) | 0x46000200;

        GX_BP_LOAD_REG(val1);
    }

    for (i = 0; i < 8; i++) { /* GX_MAX_VTXFMT */
        GX_SET_REG(__GXData->vatA[i], 1, 1, 1);
        GX_SET_REG(__GXData->vatB[i], 1, 0, 0);

        GX_CP_LOAD_REG(i | 0x80, __GXData->vatB[i]);
    }

    {
        u32 reg1 = 0;
        u32 reg2 = 0;

        GX_SET_REG(reg1, 1, 31, 31);
        GX_SET_REG(reg1, 1, 30, 30);
        GX_SET_REG(reg1, 1, 29, 29);
        GX_SET_REG(reg1, 1, 28, 28);
        GX_SET_REG(reg1, 1, 27, 27);
        GX_SET_REG(reg1, 1, 26, 26);

        GX_XF_LOAD_REG(0x1000, reg1);

        GX_SET_REG(reg2, 1, 31, 31);

        GX_XF_LOAD_REG(0x1012, reg2);
    }

    {
        u32 reg = 0;
        GX_SET_REG(reg, 1, 31, 31);
        GX_SET_REG(reg, 1, 30, 30);
        GX_SET_REG(reg, 1, 29, 29);
        GX_SET_REG(reg, 1, 28, 28);
        GX_SET_REG(reg, 0x58, 0, 7);

        GX_BP_LOAD_REG(reg);
    }

    for (i = 0; i < 8; i++) { /* GX_MAX_TEXMAP */
        GXInitTexCacheRegion(&__GXData->TexRegions0[i], 0, GXTexRegionAddrTable[i], 0, GXTexRegionAddrTable[i + 8], 0);
        GXInitTexCacheRegion(&__GXData->TexRegions1[i], 0, GXTexRegionAddrTable[i + 16], 0, GXTexRegionAddrTable[i + 24], 0);
        GXInitTexCacheRegion(&__GXData->TexRegions2[i], 1, GXTexRegionAddrTable[i + 32], 0, GXTexRegionAddrTable[i + 40], 0);
    }

    for (i = 0; i < 16; i++) { /* GX_MAX_TLUT */
        GXInitTlutRegion(&__GXData->TlutRegions[i], 0xC0000 + 0x2000 * i, 0x10);
    }

    for (i = 0; i < 4; i++) { /* GX_MAX_BIGTLUT */
        GXInitTlutRegion(&__GXData->TlutRegions[i + 16], 0xE0000 + 0x8000 * i, 0x40);
    }

    GX_SET_CP_REG(3, 0);

    GX_SET_REG(__GXData->perfSel, 0, 24, 27);

    GX_CP_LOAD_REG(0x20, __GXData->perfSel);

    GX_XF_LOAD_REG(0x1006, 0);

    GX_BP_LOAD_REG(0x23000000);
    GX_BP_LOAD_REG(0x24000000);
    GX_BP_LOAD_REG(0x67000000);

    __GXSetIndirectMask(0);
    __GXSetTmemConfig(2);
    __GXInitGX();

    return &FifoObj;
}

/* ---- __GXInitGX's dependencies ----
 *
 * Every name below (other than fn_800EB828, see the open lead in
 * GXMisc.c) was identified THIS session via a combination of: (1) real
 * Kero address/size taken directly from symbols.txt's auto-detected sizes
 * (dtk reads these off the retail passthrough object, not guessed), (2)
 * cross-referenced against pikmin2's own `@note Size` doc comments across
 * its whole src/Dolphin/gx tree (byte-identical SDK - see
 * kero_pikmin2_sdk_match memory) to find every function of that exact
 * size, and (3) disambiguated using __GXInitGX's real call ORDER and
 * literal argument values (read via m2c + spot-disasm) against pikmin2's
 * real __GXInitGX source, which the real call sequence matches essentially
 * line-for-line. Every one of these is a real, evidenced identification
 * (size + position + argument-shape all agreeing), not a guess - but the
 * function BODIES at these addresses are NOT re-implemented here (they
 * stay as whatever auto-blob passthrough bytes already exist at their
 * address); only their names were confirmed and given real prototypes so
 * __GXInitGX can call them meaningfully. A few (GXSetArray, GXPokeAlphaMode,
 * VIGetTvFormat, GXSetNumTexGens, GXSetNumTevStages, GXClearVtxDesc,
 * GXInvalidateVtxCache, GXSetVtxAttrFmtv) were already real functions
 * elsewhere in this project (GXMisc.c) before this session. */
extern void GXSetCopyClear(GXColor color, u32 clearZ);
extern void fn_800EB828(u32 slot, s32 compCode, u32 shapeCode, s32 value, s32 arg4, s32 arg5);
extern void GXSetNumTexGens(u8 count);
extern void GXClearVtxDesc(void);
extern void GXInvalidateVtxCache(void);
extern void GXSetArray(s32 attr, void* base_ptr, u8 stride);
extern void GXSetVtxAttrFmtv(s32 format, GXVtxAttrFmtList* list);
extern void GXSetLineWidth(u8 width, s32 offsets);
extern void GXSetPointSize(u8 size, s32 offsets);
extern void GXEnableTexOffsets(s32 coord, u8 line, u8 point);
extern void GXLoadPosMtxImm(Mtx mtx, u32 id);
extern void GXLoadNrmMtxImm(Mtx mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXLoadTexMtxImm(const Mtx mtx, u32 id, s32 type);
extern void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ);
extern void GXSetProjectionv(const f32* proj);
extern void GXSetCoPlanar(u8 enable);
extern void GXSetCullMode(s32 mode);
extern void GXSetClipMode(s32 mode);
extern void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
extern void GXSetScissorBoxOffset(s32 x, s32 y);
extern void GXSetNumChans(u8 count);
extern void GXSetChanCtrl(s32 channel, u8 doEnable, s32 ambSrc, s32 matSrc, u32 mask, s32 diffFunc, s32 attnFunc);
extern void GXSetChanAmbColor(s32 channel, GXColor color);
extern void GXSetChanMatColor(s32 channel, GXColor color);
extern void GXInvalidateTexAll(void);
extern GXTexRegion* (*GXSetTexRegionCallback(GXTexRegion* (*func)(const GXTexObj*, s32)))(const GXTexObj*, s32);
extern GXTlutRegion* (*GXSetTlutRegionCallback(GXTlutRegion* (*func)(u32)))(u32);
extern void GXInitTexObj(GXTexObj* obj, void* imagePtr, u16 width, u16 height, s32 format, s32 sWrap, s32 tWrap, u8 useMIPmap);
extern void GXLoadTexObj(GXTexObj* obj, s32 map);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetNumTevStages(u8 count);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZTexture(s32 op, s32 format, u32 bias);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
extern void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha);
extern void GXSetTevDirect(s32 stage);
extern void GXSetNumIndStages(u8 num);
extern void GXSetIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
extern void GXSetFogRangeAdj(u8 enable, u16 center, void* table);
extern void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
extern void GXSetColorUpdate(u8 updateEnable);
extern void GXSetAlphaUpdate(u8 updateEnable);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetPixelFmt(s32 pixelFmt, s32 zFmt);
extern void GXSetDither(u8 dither);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void GXSetFieldMask(u8 enableEven, u8 enableOdd);
extern void GXSetFieldMode(u8 texLOD, u8 adjustAR);
extern void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void GXSetDispCopyDst(u16 width, u16 height);
extern u32 GXSetDispCopyYScale(f32 vertScale);
extern void GXSetCopyClamp(s32 clamp);
extern void GXSetCopyFilter(u8 useAA, u8 samplePattern[12][2], u8 doVertFilt, u8 vFilt[7]);
extern void GXSetDispCopyGamma(s32 gamma);
extern void GXSetDispCopyFrame2Field(s32 mode);
extern void GXClearBoundingBox(void);
extern void GXPokeColorUpdate(u8 doUpdate);
extern void GXPokeAlphaUpdate(u8 doUpdate);
extern void GXPokeDither(u8 doDither);
extern void GXPokeBlendMode(s32 mode, s32 srcFactor, s32 destFactor, s32 op);
extern void GXPokeAlphaMode(s32 func, u8 threshold);
extern void GXPokeAlphaRead(s32 mode);
extern void GXPokeDstAlpha(u8 doEnable, u8 alpha);
extern void GXPokeZMode(u8 doCompare, s32 func, u8 doUpdate);
extern void GXSetGPMetric(s32 perf0, s32 perf1);
extern void GXClearGPMetric(void);

/**
 * @note Address: 0x800E9D20
 * @note Size: 0x938
 *
 * Confirmed real logic via m2c + direct disasm cross-check against
 * pikmin2's byte-identical-SDK __GXInitGX: the whole call sequence and
 * every literal argument were read off real disasm (matching pikmin2's
 * source practically line-for-line - see the dependency block above for
 * how each callee's real name was confirmed). This function does NOT
 * touch __GXData fields directly (verified: no direct struct-offset writes
 * anywhere in its disasm, only calls) so no new GXData struct fields came
 * from this function - all the new fields documented in GXInit.h came from
 * GXInit itself. Two real m2c bugs were caught and fixed while
 * transcribing this (both a known m2c pattern: a register still holding a
 * leftover live value from earlier code gets mistaken for an extra
 * argument) - VIGetTvFormat takes no arguments (real SDK signature
 * `u32 VIGetTvFormat(void)`, confirmed via pikmin2's own vi.c), not the
 * 3 args m2c inferred.
 */
void __GXInitGX(void) {
    GXRenderModeObjKero* renderObj;
    GXTexObj texObj;
    Mtx ident;
    GXColor clearColor = { 64, 64, 64, 255 };
    GXColor ambColor = { 0, 0, 0, 0 };
    GXColor matColor = { 255, 255, 255, 255 };
    u32 i;

    switch (VIGetTvFormat()) {
    case 0: /* VI_NTSC */
        renderObj = &GXNtsc480IntDf;
        break;

    case 1: /* VI_PAL */
        renderObj = &GXPal528IntDf;
        break;

    case 5: /* VI_EURGB60 */
        renderObj = &GXEurgb60Hz480IntDf;
        break;

    case 2: /* VI_MPAL */
        renderObj = &GXMpal480IntDf;
        break;

    default:
        renderObj = &GXNtsc480IntDf;
        break;
    }

    GXSetCopyClear(clearColor, 0xFFFFFF);

    fn_800EB828(0, 1, 4, 0x3C, 0, 0x7D);
    fn_800EB828(1, 1, 5, 0x3C, 0, 0x7D);
    fn_800EB828(2, 1, 6, 0x3C, 0, 0x7D);
    fn_800EB828(3, 1, 7, 0x3C, 0, 0x7D);
    fn_800EB828(4, 1, 8, 0x3C, 0, 0x7D);
    fn_800EB828(5, 1, 9, 0x3C, 0, 0x7D);
    fn_800EB828(6, 1, 0xA, 0x3C, 0, 0x7D);
    fn_800EB828(7, 1, 0xB, 0x3C, 0, 0x7D);

    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();

    for (i = 9; i <= 0x18; i++) { /* GX_VA_POS..GX_LIGHT_ARRAY */
        GXSetArray(i, __GXData, 0);
    }

    for (i = 0; i < 8; i++) { /* GX_MAX_VTXFMT */
        GXSetVtxAttrFmtv(i, GXDefaultVATList);
    }

    GXSetLineWidth(6, 0);  /* GX_TO_ZERO */
    GXSetPointSize(6, 0); /* GX_TO_ZERO */
    GXEnableTexOffsets(0, 0, 0);
    GXEnableTexOffsets(1, 0, 0);
    GXEnableTexOffsets(2, 0, 0);
    GXEnableTexOffsets(3, 0, 0);
    GXEnableTexOffsets(4, 0, 0);
    GXEnableTexOffsets(5, 0, 0);
    GXEnableTexOffsets(6, 0, 0);
    GXEnableTexOffsets(7, 0, 0);

    ident[0][0] = 1.0f;
    ident[0][1] = 0.0f;
    ident[0][2] = 0.0f;
    ident[0][3] = 0.0f;

    ident[1][0] = 0.0f;
    ident[1][1] = 1.0f;
    ident[1][2] = 0.0f;
    ident[1][3] = 0.0f;

    ident[2][0] = 0.0f;
    ident[2][1] = 0.0f;
    ident[2][2] = 1.0f;
    ident[2][3] = 0.0f;

    GXLoadPosMtxImm(ident, 0);
    GXLoadNrmMtxImm(ident, 0);
    GXSetCurrentMtx(0);

    GXLoadTexMtxImm(ident, 0x3C, 0); /* GX_IDENTITY */
    GXLoadTexMtxImm(ident, 0x7D, 0); /* GX_PTIDENTITY */

    GXSetViewport(0.0f, 0.0f, renderObj->fbWidth, renderObj->xfbHeight, 0.0f, 1.0f);

    GXSetProjectionv(GXDefaultProjData);

    GXSetCoPlanar(0);
    GXSetCullMode(2); /* GX_CULL_BACK */
    GXSetClipMode(0); /* GX_CLIP_ENABLE */

    GXSetScissor(0, 0, renderObj->fbWidth, renderObj->efbHeight);
    GXSetScissorBoxOffset(0, 0);

    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0 */
    GXSetChanAmbColor(4, ambColor);
    GXSetChanMatColor(4, matColor);

    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2); /* GX_COLOR1A1 */
    GXSetChanAmbColor(5, ambColor);
    GXSetChanMatColor(5, matColor);

    GXInvalidateTexAll();
    GXSetTexRegionCallback(__GXDefaultTexRegionCallback);
    GXSetTlutRegionCallback(__GXDefaultTlutRegionCallback);

    GXInitTexObj(&texObj, DefaultTexData, 4, 4, 3, 0, 0, 0); /* GX_TF_IA8, GX_CLAMP, GX_CLAMP, GX_FALSE */
    GXLoadTexObj(&texObj, 0);
    GXLoadTexObj(&texObj, 1);
    GXLoadTexObj(&texObj, 2);
    GXLoadTexObj(&texObj, 3);
    GXLoadTexObj(&texObj, 4);
    GXLoadTexObj(&texObj, 5);
    GXLoadTexObj(&texObj, 6);
    GXLoadTexObj(&texObj, 7);

    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    GXSetTevOrder(3, 3, 3, 4);
    GXSetTevOrder(4, 4, 4, 4);
    GXSetTevOrder(5, 5, 5, 4);
    GXSetTevOrder(6, 6, 6, 4);
    GXSetTevOrder(7, 7, 7, 4);

    GXSetTevOrder(8, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(9, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xA, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xB, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xC, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xD, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xE, 0xFF, 0xFF, 0xFF);
    GXSetTevOrder(0xF, 0xFF, 0xFF, 0xFF);

    GXSetNumTevStages(1);
    GXSetTevOp(0, 3); /* GX_REPLACE */

    GXSetAlphaCompare(7, 0, 0, 7, 0); /* GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0 */

    GXSetZTexture(0, 0x11, 0); /* GX_ZT_DISABLE, GX_TF_Z8, 0 */

    for (i = 0; i < 16; i++) { /* GX_MAXTEVSTAGE */
        GXSetTevKColorSel(i, 6); /* GX_TEV_KCSEL_1_4 */
        GXSetTevKAlphaSel(i, 0); /* GX_TEV_KASEL_1 */
        GXSetTevSwapMode(i, 0, 0); /* GX_TEV_SWAP0, GX_TEV_SWAP0 */
    }

    GXSetTevSwapModeTable(0, 0, 1, 2, 3); /* GX_TEV_SWAP0, RED, GREEN, BLUE, ALPHA */
    GXSetTevSwapModeTable(1, 0, 0, 0, 3); /* GX_TEV_SWAP1 */
    GXSetTevSwapModeTable(2, 1, 1, 1, 3); /* GX_TEV_SWAP2 */
    GXSetTevSwapModeTable(3, 2, 2, 2, 3); /* GX_TEV_SWAP3 */

    for (i = 0; i < 16; i++) { /* GX_MAXTEVSTAGE */
        GXSetTevDirect(i);
    }

    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexCoordScale(1, 0, 0);
    GXSetIndTexCoordScale(2, 0, 0);
    GXSetIndTexCoordScale(3, 0, 0);

    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, ambColor); /* GX_FOG_NONE */
    GXSetFogRangeAdj(0, 0, NULL);

    GXSetBlendMode(0, 4, 5, 0); /* GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR */

    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);

    GXSetZMode(1, 3, 1); /* GX_TRUE, GX_LEQUAL, GX_TRUE */
    GXSetZCompLoc(1);

    GXSetDither(1);

    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0); /* GX_PF_RGB8_Z24, GX_ZC_LINEAR */

    GXSetFieldMask(1, 1);
    GXSetFieldMode(renderObj->field_rendering, (u8) (renderObj->viHeight == 2 * renderObj->xfbHeight));

    GXSetDispCopySrc(0, 0, renderObj->fbWidth, renderObj->efbHeight);
    GXSetDispCopyDst(renderObj->fbWidth, renderObj->efbHeight);
    GXSetDispCopyYScale((f32) renderObj->xfbHeight / (f32) renderObj->efbHeight);
    GXSetCopyClamp(3); /* GX_CLAMP_BOTH */

    GXSetCopyFilter(renderObj->aa, renderObj->sample_pattern, 1, renderObj->vfilter);
    GXSetDispCopyGamma(0); /* GX_GM_1_0 */
    GXSetDispCopyFrame2Field(0); /* GX_COPY_PROGRESSIVE */
    GXClearBoundingBox();

    GXPokeColorUpdate(1);
    GXPokeAlphaUpdate(1);
    GXPokeDither(0);
    GXPokeBlendMode(0, 0, 1, 0xF); /* GX_BM_NONE, GX_BL_ZERO, GX_BL_ONE, GX_LO_SET - confirmed 0xF via disasm, not the 3 a naive guess might use */
    GXPokeAlphaMode(7, 0); /* GX_ALWAYS, 0 */
    GXPokeAlphaRead(1); /* GX_READ_FF */
    GXPokeDstAlpha(0, 0);
    GXPokeZMode(1, 7, 1); /* GX_TRUE, GX_ALWAYS, GX_TRUE */
    GXSetGPMetric(0x23, 0x16); /* GX_PERF0_NONE, GX_PERF1_NONE */
    GXClearGPMetric();
}
