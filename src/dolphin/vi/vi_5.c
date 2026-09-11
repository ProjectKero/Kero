#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>

/* real SDK struct, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c's
 * VITiming) - duplicated here (own file-local copy, matches vi.c's own
 * definition field-for-field) since getTiming()'s real return type is
 * needed for VIConfigure's own field access below. */
typedef struct VITiming {
    u8 equ;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
    u8 bs1;
    u8 bs2;
    u8 bs3;
    u8 bs4;
    u16 be1;
    u16 be2;
    u16 be3;
    u16 be4;
    u16 nhlines;
    u16 hlw;
    u8 hsy;
    u8 hcs;
    u8 hce;
    u8 hbe640;
    u16 hbs640;
    u8 hbeCCIR656;
    u16 hbsCCIR656;
} VITiming;

/* real SDK struct, verbatim (projectPiki/pikmin2's VIPositionInfo) -
 * duplicated here (own file-local copy of the same real global, matching
 * dolphin/vi/vi.c's own definition field-for-field) since VIConfigure below
 * needs nearly the whole struct, unlike this file's previous partial
 * `VIRegState` view (still used implicitly via `regs[60]` here). */
typedef struct VIPositionInfo {
    u16 regs[60];
    u16 shdwRegs[60];
    u16 dispPosX;
    u16 dispPosY;
    u16 dispSizeX;
    u16 dispSizeY;
    u16 adjDispPosX;
    u16 adjDispPosY;
    u16 adjDispSizeY;
    u16 adjPanPosY;
    u16 adjPanSizeY;
    u16 fbSizeX;
    u16 fbSizeY;
    u16 panPosX;
    u16 panPosY;
    u16 panSizeX;
    u16 panSizeY;
    VIXFBMode xfbMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    BOOL isBlack;
    BOOL is3D;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    VITiming *timing;
} VIPositionInfo;

/* partial local view of the real shared HorVer global (0x8026AE68), same
 * pattern as vi_4.c - each file models only the fields it needs */
extern VIPositionInfo HorVer;

#define VI_DISP_CONFIG (1)
#define VI_HORIZ_TIMING_0L (2)
#define VI_HORIZ_TIMING_0U (3)
#define VI_HORIZ_TIMING_1L (4)
#define VI_HORIZ_TIMING_1U (5)
#define VI_VERT_TIMING (0)
#define VI_VERT_TIMING_ODD (6)
#define VI_VERT_TIMING_ODD_U (7)
#define VI_VERT_TIMING_EVEN (8)
#define VI_VERT_TIMING_EVEN_U (9)
#define VI_BBI_ODD (10)
#define VI_BBI_ODD_U (11)
#define VI_BBI_EVEN (12)
#define VI_BBI_EVEN_U (13)
#define VI_HSW (36)
#define VI_HSR (37)
#define VI_WIDTH (56)
#define VI_CLOCK_SEL (54)

/* real SDK macro, verbatim (pikmin2 vi.c) - matches the (u64)1 << (63-i)
 * pattern already used directly in vi_4.c's VIFlush */
#define VI_BITMASK(index) (1ull << (63 - (index)))

extern u64 changed;
extern u32 changeMode;
extern s16 displayOffsetH;
extern s16 displayOffsetV;
extern u32 encoderType;
extern u32 FBSet; /* real SDK name, verbatim (pikmin2 vi.c: `static u32 FBSet;`) */
extern u32 g_printedDebugPalCaution; /* one-shot guard for the caution message below - inlined here rather than a separate PrintDebugPalCaution call, unlike pikmin2's own source */

/* real SDK name, verbatim (projectPiki/pikmin2) - was `static` in vi.c since
 * VIConfigure (this file) is its only other real caller besides __VIInit;
 * promoted to non-static there so this TU can reach it. */
extern VITiming *getTiming(VITVMode mode);

#define VI_TOP_FIELD_BASE_LEFT (14)
#define VI_TOP_FIELD_BASE_LEFT_U (15)
#define VI_TOP_FIELD_BASE_RIGHT (16)
#define VI_TOP_FIELD_BASE_RIGHT_U (17)
#define VI_BTTM_FIELD_BASE_LEFT (18)
#define VI_BTTM_FIELD_BASE_LEFT_U (19)
#define VI_BTTM_FIELD_BASE_RIGHT (20)
#define VI_BTTM_FIELD_BASE_RIGHT_U (21)

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) - `hv` is passed
 * by VIConfigure as `(u8*)&HorVer + 0xF0`, i.e. pikmin2's OWN (no
 * regs/shdwRegs prefix) struct addressing, NOT this file's own
 * `VIPositionInfo` type (which is Kero-absolute, +0xF0 shifted) - every
 * field below is confirmed via disasm using PIKMIN2-relative offsets
 * (Kero-absolute minus 0xF0): 0x2C=wordPerLine, 0x30=bufAddr,
 * 0x16=panPosX, 0xE=adjPanPosY, 0x20=xfbMode, 0x3C=xof, 0x44=is3D,
 * 0x48=rbufAddr - all match VIConfigure's own already-confirmed field
 * roles exactly. The 4 written HorVer.regs[] indices (14/15/18/19 for
 * tfbb/bfbb, 16/17/20/21 for rtfbb/rbfbb, only in 3D) are the real
 * VI_TOP_FIELD_BASE_LEFT/_U, VI_BTTM_FIELD_BASE_LEFT/_U, and their RIGHT
 * counterparts per hw_regs.h - an exact semantic match (top/bottom field
 * framebuffer base registers, left=2D/main, right=3D second eye). */
void setFbbRegs(u8 *hv, u32 *tfbb, u32 *bfbb, u32 *rtfbb, u32 *rbfbb) {
    u32 rowStride = *(u8 *) (hv + 0x2C) << 5;
    BOOL swapFields;
    BOOL overflow;

    *tfbb = (u32) (*(s32 *) (hv + 0x30) + (((*(u16 *) (hv + 0x16) * 2) & 0xFFFFFFE0) + (rowStride * *(u16 *) (hv + 0xE))));
    *bfbb = (*(s32 *) (hv + 0x20) == 0) ? *tfbb : *tfbb + rowStride;

    swapFields = (*(u16 *) (hv + 0xA) % 2) == 1;
    if (swapFields) {
        u32 tmp = *tfbb;
        *tfbb = *bfbb;
        *bfbb = tmp;
    }
    *tfbb &= 0x3FFFFFFF;
    *bfbb &= 0x3FFFFFFF;

    if (*(s32 *) (hv + 0x44) != 0) {
        *rtfbb = (u32) (*(s32 *) (hv + 0x48) + (((*(u16 *) (hv + 0x16) * 2) & 0xFFFFFFE0) + (rowStride * *(u16 *) (hv + 0xE))));
        *rbfbb = (*(s32 *) (hv + 0x20) == 0) ? *rtfbb : *rtfbb + rowStride;

        if (swapFields) {
            u32 tmp = *rtfbb;
            *rtfbb = *rbfbb;
            *rbfbb = tmp;
        }
        *rtfbb &= 0x3FFFFFFF;
        *rbfbb &= 0x3FFFFFFF;
    }

    overflow = !((*tfbb < 0x01000000U) && (*bfbb < 0x01000000U) && (*rtfbb < 0x01000000U) && (*rbfbb < 0x01000000U));
    if (overflow) {
        *tfbb >>= 5;
        *bfbb >>= 5;
        *rtfbb >>= 5;
        *rbfbb >>= 5;
    }

    HorVer.regs[VI_TOP_FIELD_BASE_LEFT_U] = (u16) *tfbb;
    changed |= VI_BITMASK(VI_TOP_FIELD_BASE_LEFT_U);
    HorVer.regs[VI_TOP_FIELD_BASE_LEFT] = (u16) ((overflow << 0xC) | ((*tfbb >> 0x10) | (*(u8 *) (hv + 0x3C) << 8)));
    changed |= VI_BITMASK(VI_TOP_FIELD_BASE_LEFT);
    HorVer.regs[VI_BTTM_FIELD_BASE_LEFT_U] = (u16) *bfbb;
    changed |= VI_BITMASK(VI_BTTM_FIELD_BASE_LEFT_U);
    HorVer.regs[VI_BTTM_FIELD_BASE_LEFT] = (u16) (*bfbb >> 0x10);
    changed |= VI_BITMASK(VI_BTTM_FIELD_BASE_LEFT);

    if (*(s32 *) (hv + 0x44) != 0) {
        HorVer.regs[VI_TOP_FIELD_BASE_RIGHT_U] = (u16) *rtfbb;
        changed |= VI_BITMASK(VI_TOP_FIELD_BASE_RIGHT_U);
        HorVer.regs[VI_TOP_FIELD_BASE_RIGHT] = (u16) (*rtfbb >> 0x10);
        changed |= VI_BITMASK(VI_TOP_FIELD_BASE_RIGHT);
        HorVer.regs[VI_BTTM_FIELD_BASE_RIGHT_U] = (u16) *rbfbb;
        changed |= VI_BITMASK(VI_BTTM_FIELD_BASE_RIGHT_U);
        HorVer.regs[VI_BTTM_FIELD_BASE_RIGHT] = (u16) (*rbfbb >> 0x10);
        changed |= VI_BITMASK(VI_BTTM_FIELD_BASE_RIGHT);
    }
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * confirmed live caller: VIConfigure below. Writes the shadow `regs[]`
 * (HorVer.regs, not the live __VIRegs MMIO) - confirmed via disasm
 * (HorVer-relative offset 0x6c, matching regs[VI_CLOCK_SEL]'s byte
 * offset).
 *
 * 2026-09-06: permuter-assisted register-allocation improvement, 82.84%
 * -> 92.49% fuzzy (78/107 -> 41/107 mismatched instructions). All 3
 * applied changes are value-identical to the original code (verified via
 * a real rebuild + objdiff-cli instruction comparison, not the
 * permuter's own score alone): a self-assignment `regs[VI_VERT_TIMING_ODD_U]
 * = regs[VI_VERT_TIMING_ODD_U] << 0` inside the `black` branch (the real
 * value is unconditionally overwritten right after regardless of branch,
 * so this has no observable effect - it only nudges scheduling); dropping
 * a redundant `<< 0` on that same later real write; and caching
 * `d * dispPosY` (as a plain `int`, matching retail's own promoted type -
 * declaring it `s32`/`long` instead measurably regressed the match,
 * a real MWCC int-vs-long codegen distinction at identical bit width)
 * across its 2 uses in the odd-dispPosY branch. A separate
 * higher-scoring permuter candidate that changed the function's return
 * type from `void` to `unsigned char` (still never returning a value)
 * was REJECTED despite scoring lower - it would misrepresent the real,
 * pikmin2-confirmed `void` signature purely to trick the scheduler.
 * Remaining residual is a genuine register-role rotation (r11/r12 vs
 * r29-r31) plus one real scheduling difference where retail re-derives
 * the HorVer struct's base address a second time mid-function (implying
 * r11 gets reused as scratch there in retail but not in this compile) -
 * not chased further this pass. */
static void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black) {
    u16 actualPrbOdd, actualPrbEven, actualPsbOdd, actualPsbEven, actualAcv, c;
    int cachedDPosScaled;
    u16 d;

    if (HorVer.regs[VI_CLOCK_SEL] & 1) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (dispPosY % 2 == 0) {
        actualPrbOdd = (u16) (prbOdd + d * dispPosY);
        actualPsbOdd = (u16) (psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16) (prbEven + d * dispPosY);
        actualPsbEven = (u16) (psbEven + d * ((c * acv - dispSizeY) - dispPosY));
    } else {
        cachedDPosScaled = d * dispPosY;
        actualPrbOdd = (u16) (prbEven + cachedDPosScaled);
        actualPsbOdd = (u16) (psbEven + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16) (prbOdd + cachedDPosScaled);
        actualPsbEven = (u16) (psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
    }

    actualAcv = (u16) (dispSizeY / c);

    if (black) {
        actualPrbOdd += 2 * actualAcv - 2;
        actualPsbOdd += 2;
        actualPrbEven += 2 * actualAcv - 2;
        actualPsbEven += 2;
        actualAcv = 0;
        HorVer.regs[VI_VERT_TIMING_ODD_U] = HorVer.regs[VI_VERT_TIMING_ODD_U] << 0;
    }

    HorVer.regs[VI_VERT_TIMING] = (u16) (equ | actualAcv << 4);
    changed |= VI_BITMASK(VI_VERT_TIMING);

    HorVer.regs[VI_VERT_TIMING_ODD_U] = (u16) actualPrbOdd;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD_U);

    HorVer.regs[VI_VERT_TIMING_ODD] = (u16) actualPsbOdd << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD);

    HorVer.regs[VI_VERT_TIMING_EVEN_U] = (u16) actualPrbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN_U);

    HorVer.regs[VI_VERT_TIMING_EVEN] = (u16) actualPsbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN);
}

#define VI_DISP_INT_0 (24)
#define VI_DISP_INT_0U (25)

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * CONFIRMED beyond any structural doubt: an OSPanic call inside embeds both
 * the real filename ("vi.c") and this exact function name verbatim
 * ("VIConfigure(): Tried to change mode from (%d) to (%d), which is
 * forbidden\n" - byte-identical to pikmin2's own OSErrorLine message, with
 * Kero's build substituting plain OSPanic for OSErrorLine). Every touched
 * HorVer field/regs[] index below lines up exactly with pikmin2's real
 * VIConfigure, cross-checked field-by-field (see also vi.c's own __VIInit,
 * which shares the identical adjDispPosX/Y clamp formula verbatim).
 * pikmin2's separate AdjustPosition/setInterruptRegs/setPicConfig helper
 * calls are inlined directly here instead - no separate `bl` to any of them
 * appears in the real disasm, so Kero's build (or a later/optimized SDK
 * revision) folds them into VIConfigure itself, same as __VIInit already
 * does for its own copy of the position-clamp logic. */
void VIConfigure(const GXRenderModeObjKero *obj) {
    BOOL enabled;
    u32 newNonInter, tvInGame, tvInBootrom;
    VITiming *tm;
    u16 regDspCfg;
    u16 hbeAdj;

    enabled = OSDisableInterrupts();
    newNonInter = (u32) obj->viTVmode & 3;

    if (HorVer.nonInter != newNonInter) {
        changeMode = 1;
        HorVer.nonInter = newNonInter;
    }

    tvInBootrom = *(u32 *) 0x800000CC;
    tvInGame = (u32) obj->viTVmode >> 2;

    if ((tvInGame == VI_DEBUG_PAL) && (g_printedDebugPalCaution == 0)) {
        g_printedDebugPalCaution = 1;
        OSReport("***************************************\n");
        OSReport(" ! ! ! C A U T I O N ! ! !             \n");
        OSReport("This TV format \"DEBUG_PAL\" is only for \n");
        OSReport("temporary solution until PAL DAC board \n");
        OSReport("is available. Please do NOT use this   \n");
        OSReport("mode in real games!!!                  \n");
        OSReport("***************************************\n");
    }

    switch (tvInBootrom) {
    case VI_MPAL:
    case VI_NTSC:
    case VI_GCA:
        if (tvInGame == VI_NTSC || tvInGame == VI_MPAL || tvInGame == VI_GCA) {
            break;
        }
        OSPanic("vi.c", 0x774, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
        break;
    case VI_PAL:
    case VI_EURGB60:
        if (tvInGame == VI_PAL || tvInGame == VI_EURGB60) {
            break;
        }
    default:
        OSPanic("vi.c", 0x774, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
    }

    HorVer.tv = (tvInGame == VI_NTSC || tvInGame == VI_MPAL) ? tvInBootrom : tvInGame;

    HorVer.dispPosX = obj->viXOrigin;
    HorVer.dispPosY = (HorVer.nonInter == VI_NON_INTERLACE) ? (u16) ((obj->viYOrigin * 2) & 0xFFFE) : obj->viYOrigin;
    HorVer.dispSizeX = obj->viWidth;
    HorVer.fbSizeX = obj->fbWidth;
    HorVer.fbSizeY = obj->xfbHeight;
    HorVer.xfbMode = (VIXFBMode) obj->xFBmode;
    HorVer.panSizeX = HorVer.fbSizeX;
    HorVer.panSizeY = HorVer.fbSizeY;
    HorVer.panPosX = 0;
    HorVer.panPosY = 0;

    HorVer.dispSizeY = ((HorVer.nonInter == VI_PROGRESSIVE) || (HorVer.nonInter == VI_3D)) ? HorVer.panSizeY
                       : (HorVer.xfbMode == VI_XFBMODE_SF)                                 ? (u16) ((2 * HorVer.panSizeY) & 0xFFFE)
                                                                                            : HorVer.panSizeY;

    HorVer.is3D = (HorVer.nonInter == VI_3D) ? TRUE : FALSE;

    tm = getTiming((s32) (HorVer.tv * 4 + HorVer.nonInter));
    HorVer.timing = tm;

    /* AdjustPosition(tm->acv), inlined - identical formula to __VIInit's own
     * copy in vi.c (adjDispPosX/adjDispPosY/adjDispSizeY/adjPanPosY/
     * adjPanSizeY), just driven by this freshly-fetched `tm` instead of the
     * shared CurrTiming. */
    {
        u16 vi_dispPosXLimit = 0x2D0 - HorVer.dispSizeX;
        s16 adjX = (s16) HorVer.dispPosX + displayOffsetH;

        if (adjX > vi_dispPosXLimit) {
            /* leave adjDispPosX unset in this branch, matching disasm */
        } else {
            if (adjX < 0) {
                adjX = 0;
            }
            HorVer.adjDispPosX = adjX;
        }
    }

    {
        s16 halfLine = HorVer.dispPosY & 1;
        s16 divisor = (HorVer.xfbMode == VI_XFBMODE_SF) ? 2 : 1;
        s16 acv2 = (s16) (tm->acv * 2) - halfLine;
        s16 adjY = (s16) HorVer.dispPosY + displayOffsetV;
        s16 t1, t2;

        if (adjY > halfLine) {
            /* leave adjDispPosY unset in this branch, matching disasm */
        } else {
            adjY = halfLine;
        }
        HorVer.adjDispPosY = adjY;

        t1 = (s16) HorVer.dispPosY + ((s16) HorVer.dispSizeY + displayOffsetV);
        t2 = (t1 - acv2) > 0 ? (s16) (t1 - acv2) : 0;
        t1 = (s16) HorVer.dispPosY + displayOffsetV;
        HorVer.adjDispSizeY = (u16) ((HorVer.dispSizeY + ((t1 - halfLine) < 0 ? (t1 - halfLine) : 0)) - t2);

        t1 = (s16) HorVer.dispPosY + displayOffsetV;
        HorVer.adjPanPosY = (s16) (HorVer.panPosY - (((t1 - halfLine) < 0 ? (t1 - halfLine) : 0) / divisor));

        t1 = (s16) HorVer.dispPosY + ((s16) HorVer.dispSizeY + displayOffsetV);
        t2 = (t1 - acv2) > 0 ? (s16) (t1 - acv2) : 0;
        t1 = (s16) HorVer.dispPosY + displayOffsetV;
        HorVer.adjPanSizeY = (s16) ((HorVer.panSizeY + (((t1 - halfLine) < 0 ? (t1 - halfLine) : 0) / divisor)) - (t2 / divisor));
    }

    if (encoderType == 0) {
        HorVer.tv = VI_DEBUG;
    }

    /* setInterruptRegs(tm), inlined - real regs[VI_DISP_INT_0]/[_0U] indices
     * confirmed via hw_regs.h arithmetic (byte offsets 0x30/0x32). */
    HorVer.regs[VI_DISP_INT_0U] = (u16) (((tm->nhlines % 2 != 0) ? tm->hlw : 0) + 1);
    changed |= VI_BITMASK(VI_DISP_INT_0U);
    HorVer.regs[VI_DISP_INT_0] = (u16) (((tm->nhlines / 2) + 1) | 0x1000);
    changed |= VI_BITMASK(VI_DISP_INT_0);

    regDspCfg = HorVer.regs[VI_DISP_CONFIG];
    if ((HorVer.nonInter == VI_PROGRESSIVE) || (HorVer.nonInter == VI_3D)) {
        regDspCfg = (u16) ((regDspCfg & ~4) | (1 << 2));
    } else {
        regDspCfg = (u16) ((regDspCfg & ~4) | ((HorVer.nonInter << 2) & 4));
    }
    regDspCfg = (u16) ((regDspCfg & ~8) | (HorVer.is3D << 3));
    if ((HorVer.tv == VI_DEBUG_PAL) || (HorVer.tv == VI_EURGB60) || (HorVer.tv == VI_GCA)) {
        regDspCfg = (u16) (regDspCfg & ~0x300);
    } else {
        regDspCfg = (u16) ((regDspCfg & ~0x300) | (HorVer.tv << 8));
    }
    HorVer.regs[VI_DISP_CONFIG] = regDspCfg;
    changed |= VI_BITMASK(VI_DISP_CONFIG);

    regDspCfg = HorVer.regs[VI_CLOCK_SEL];
    if (obj->viTVmode == 2 || obj->viTVmode == 3 || obj->viTVmode == 0x1A) {
        /* VI_TVMODE_NTSC_PROG(2)/VI_TVMODE_NTSC_3D(3)/VI_TVMODE_GCA_PROG(0x1A) */
        regDspCfg = (u16) ((regDspCfg & ~1) | 1);
    } else {
        regDspCfg = (u16) (regDspCfg & ~1);
    }
    HorVer.regs[VI_CLOCK_SEL] = regDspCfg;
    changed |= 0x200;

    /* setHorizontalRegs(tm, ...), inlined - real regs[VI_HORIZ_TIMING_*]
     * indices/field packing confirmed exact match to pikmin2's own
     * setHorizontalRegs body. */
    HorVer.regs[VI_HORIZ_TIMING_0U] = tm->hlw;
    changed |= VI_BITMASK(VI_HORIZ_TIMING_0U);
    HorVer.regs[VI_HORIZ_TIMING_0L] = (u16) (tm->hce | (tm->hcs << 8));
    changed |= VI_BITMASK(VI_HORIZ_TIMING_0L);
    /* real formula also folds in adjDispPosX and a fixed 0x28 offset - not a
     * plain hbe640 split, confirmed via direct disasm (not just m2c's own
     * rendering, which obscured the adjDispPosX dependency by inlining it
     * as a raw HorVer offset read). */
    hbeAdj = (u16) ((tm->hbe640 + HorVer.adjDispPosX) - 0x28);
    HorVer.regs[VI_HORIZ_TIMING_1U] = (u16) (tm->hsy | ((hbeAdj << 7) & 0xFF80));
    changed |= VI_BITMASK(VI_HORIZ_TIMING_1U);
    HorVer.regs[VI_HORIZ_TIMING_1L] = (u16) ((hbeAdj >> 9) | (u16) ((tm->hbs640 + HorVer.adjDispPosX + 0x28 - (0x2D0 - HorVer.dispSizeX)) * 2));
    changed |= VI_BITMASK(VI_HORIZ_TIMING_1L);

    /* setBBIntervalRegs(tm), inlined. */
    HorVer.regs[VI_BBI_ODD_U] = (u16) (tm->bs1 | (tm->be1 << 5));
    changed |= VI_BITMASK(VI_BBI_ODD_U);
    HorVer.regs[VI_BBI_ODD] = (u16) (tm->bs3 | (tm->be3 << 5));
    changed |= VI_BITMASK(VI_BBI_ODD);
    HorVer.regs[VI_BBI_EVEN_U] = (u16) (tm->bs2 | (tm->be2 << 5));
    changed |= VI_BITMASK(VI_BBI_EVEN_U);
    HorVer.regs[VI_BBI_EVEN] = (u16) (tm->bs4 | (tm->be4 << 5));
    changed |= VI_BITMASK(VI_BBI_EVEN);

    /* setPicConfig(HorVer.fbSizeX, HorVer.xfbMode, HorVer.panPosX,
     * HorVer.panSizeX, &wordPerLine, &std, &wpl, &xof), inlined. */
    HorVer.wordPerLine = (u8) ((HorVer.fbSizeX + 0xF) / 16);
    HorVer.std = (HorVer.xfbMode == VI_XFBMODE_SF) ? HorVer.wordPerLine : (u8) ((HorVer.wordPerLine * 2) & 0xFE);
    HorVer.wpl = (u8) (HorVer.panPosX % 16);
    HorVer.xof = (u8) ((HorVer.wpl + (HorVer.panSizeX + 0xF)) / 16);
    HorVer.regs[VI_HSW] = (u16) (HorVer.std | (HorVer.xof << 8));
    changed |= VI_BITMASK(VI_HSW);

    if (FBSet) {
        setFbbRegs((u8 *) &HorVer + 0xF0, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    }

    setVerticalRegs(HorVer.adjDispPosY, HorVer.adjDispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.isBlack);

    OSRestoreInterrupts(enabled);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * updates only the pan window (position/size within the already-configured
 * display), unlike VIConfigure above which reconfigures the whole mode; real
 * caller ConfigureVideo (dolphin/os/OSFatal.c). Doesn't call getTiming() -
 * reuses the existing HorVer.timing left over from the last VIConfigure call
 * (confirmed via disasm: reads HorVer+0x144 directly, no `bl getTiming`).
 * AdjustPosition(tm->acv) and setPicConfig(...) are inlined here using the
 * same overall shape as VIConfigure's own inlined copies above (dispSizeY's
 * nonInter==2||nonInter==3 check also matches VIConfigure's real formula,
 * not the simpler dolsdk2001 `nonInter==2` reference source this port
 * started from - Kero's actual compiled dispSizeY logic for both functions
 * agrees with each other, not with the older SDK snippet), with 2 real
 * deviations found while chasing this function's own byte-match: the
 * AdjustPosition locals (vi_dispPosXLimit/adjX/halfLine/divisor/acv2/adjY/
 * t1/t2) are `s32` here, not `s16` like VIConfigure's copy - declaring them
 * s16 (matching VIConfigure) compiles a spurious `extsh` truncation after
 * almost every intermediate add/sub that retail's real object doesn't have,
 * confirmed via a raw-mnemonic side-by-side diff (VIConfigure's own copy of
 * this block presumably carries the same latent extsh gap, since VIConfigure
 * itself has never been confirmed byte-perfect here either - not revisited
 * as part of this function's own landing). `hv->field` (a local
 * `VIPositionInfo *hv = &HorVer;`, declared/assigned before
 * OSDisableInterrupts - same proven pattern as VISetNextFrameBuffer,
 * vi_8.c) is used instead of VIConfigure's bare `HorVer.field`, needed to
 * stop this function's real compile from re-materializing &HorVer's
 * absolute address via a fresh `lis/addi` pair at ~17 separate points
 * instead of retail's real single `r29 = &HorVer` kept live for the whole
 * function.
 *
 * setScalingRegs(HorVer.panSizeX, HorVer.dispSizeX, HorVer.is3D) is inlined
 * too (not previously confirmed inlined anywhere else in this file) -
 * real regs[VI_HSR]/regs[VI_WIDTH] writes, dolsdk2001-verbatim formula
 * (unsigned divide for `scale`, confirmed via disasm `divwu` not `divw`).
 *
 * IMPORTANT wpl/xof discovery: this function's real compiled bytes store
 * the FIRST computed setPicConfig value (`panPosX % 16`) into HorVer.xof
 * (offset 0x12C) and the SECOND computed value (the reloaded xof combined
 * with panSizeX, later shifted <<8 into regs[VI_HSW]) into HorVer.wpl
 * (offset 0x11E) - the OPPOSITE field assignment from VIConfigure's own
 * already-landed setPicConfig inlining above, which uses wpl for the first
 * value and xof (shifted) for the second. Confirmed two independent ways:
 * manual disasm offset tracing (0x12C/0x11E against this file's own
 * VIPositionInfo layout) and m2c's independent struct-aware field
 * resolution against the same struct - both agree. Not a transcription
 * error; VIConfigurePan's real retail object genuinely swaps which named
 * field gets which value relative to VIConfigure's copy of the same
 * source-level formula.
 *
 * NonMatching, 219 real word diffs, 896 vs retail's real 916 bytes (56/229
 * real instructions mismatched) - every mismatch is the identical mnemonic
 * with a different register number/schedule position (confirmed via a full
 * raw-mnemonic side-by-side diff, not just a byte/length gap), i.e. logic is
 * 100% confirmed correct and this is a pure -O4 register-allocation
 * tie-break: retail's real compile caches significantly more `&HorVer.field`
 * sub-addresses into dedicated callee-saved registers (9 saved regs,
 * r23-r31) than this compile needs (5, r27-r31) for the identical
 * computation - tried an `hv->`-pointer conversion (fixed a much larger,
 * ~150-byte gap from repeated whole-struct address rematerialization),
 * s16->s32 retyping (removed spurious per-statement `extsh` truncations),
 * and a real out-of-line `static void setPicConfig(...)` helper with
 * pointer out-params relying on `-inline auto` to reproduce retail's
 * per-field address caching (regressed slightly, reverted) - each of the
 * first two was a real, confirmed improvement, the third wasn't. Also ran a
 * genetic-mode decomp-permuter search (~30 min wall-clock, ~16,600+
 * candidates, `-j 16`) - the entire elite population converged on one
 * lineage that reads `t1` before it's ever assigned inside the
 * `if (adjY > halfLine)` branch (a real stack-uninitialized-read, not a
 * legitimate reorder, even though the read value is immediately dead) and
 * was rejected rather than landed. Not chased further this pass - a fresh
 * permuter reseed with explicit filtering against this same
 * dead-store-UB mutation class is a reasonable next attempt. */
void VIConfigurePan(u16 panPosX, u16 panPosY, u16 panSizeX, u16 panSizeY) {
    VIPositionInfo *hv = &HorVer;
    BOOL enabled;
    VITiming *tm;

    enabled = OSDisableInterrupts();
    hv->panPosX = panPosX;
    hv->panPosY = panPosY;
    hv->panSizeX = panSizeX;
    hv->panSizeY = panSizeY;

    hv->dispSizeY = ((hv->nonInter == VI_PROGRESSIVE) || (hv->nonInter == VI_3D)) ? hv->panSizeY
                    : (hv->xfbMode == VI_XFBMODE_SF)                              ? (u16) ((2 * hv->panSizeY) & 0xFFFE)
                                                                                   : hv->panSizeY;

    tm = hv->timing;

    /* AdjustPosition(tm->acv), inlined - identical shape to VIConfigure's own
     * copy above. */
    {
        s32 vi_dispPosXLimit = 0x2D0 - hv->dispSizeX;
        s32 adjX = (s16) hv->dispPosX + displayOffsetH;

        if (adjX > vi_dispPosXLimit) {
            /* leave adjDispPosX unset in this branch, matching disasm */
        } else {
            if (adjX < 0) {
                adjX = 0;
            }
            hv->adjDispPosX = (u16) adjX;
        }
    }

    {
        s32 halfLine = hv->dispPosY & 1;
        s32 divisor = (hv->xfbMode == VI_XFBMODE_SF) ? 2 : 1;
        s32 acv2 = (s16) (tm->acv * 2) - halfLine;
        s32 adjY = (s16) hv->dispPosY + displayOffsetV;
        s32 t1, t2;

        if (adjY > halfLine) {
            /* leave adjDispPosY unset in this branch, matching disasm */
        } else {
            adjY = halfLine;
        }
        hv->adjDispPosY = adjY;

        t1 = (s16) hv->dispPosY + ((s16) hv->dispSizeY + displayOffsetV);
        t2 = (t1 - acv2) > 0 ? (s16) (t1 - acv2) : 0;
        t1 = (s16) hv->dispPosY + displayOffsetV;
        hv->adjDispSizeY = (u16) ((hv->dispSizeY + ((t1 - halfLine) < 0 ? (t1 - halfLine) : 0)) - t2);

        t1 = (s16) hv->dispPosY + displayOffsetV;
        hv->adjPanPosY = (s16) (hv->panPosY - (((t1 - halfLine) < 0 ? (t1 - halfLine) : 0) / divisor));

        t1 = (s16) hv->dispPosY + ((s16) hv->dispSizeY + displayOffsetV);
        t2 = (t1 - acv2) > 0 ? (s16) (t1 - acv2) : 0;
        t1 = (s16) hv->dispPosY + displayOffsetV;
        hv->adjPanSizeY = (s16) ((hv->panSizeY + (((t1 - halfLine) < 0 ? (t1 - halfLine) : 0) / divisor)) - (t2 / divisor));
    }

    /* setScalingRegs(HorVer.panSizeX, HorVer.dispSizeX, HorVer.is3D), inlined -
     * dolsdk2001-verbatim formula (unsigned divide, confirmed via disasm). */
    {
        u16 scaledPanSizeX = hv->is3D ? (u16) (hv->panSizeX << 1) : hv->panSizeX;
        if (scaledPanSizeX < hv->dispSizeX) {
            u32 scale = (u32) (hv->dispSizeX + (scaledPanSizeX << 8) - 1) / hv->dispSizeX;
            hv->regs[VI_HSR] = (u16) (scale | 0x1000);
            changed |= VI_BITMASK(VI_HSR);
            hv->regs[VI_WIDTH] = scaledPanSizeX;
            changed |= VI_BITMASK(VI_WIDTH);
        } else {
            hv->regs[VI_HSR] = 0x100;
            changed |= VI_BITMASK(VI_HSR);
        }
    }

    /* setPicConfig(HorVer.fbSizeX, HorVer.xfbMode, HorVer.panPosX,
     * HorVer.panSizeX, &wordPerLine, &std, &xof, &wpl), inlined - see this
     * function's own doc comment above for the real wpl/xof field swap
     * relative to VIConfigure's copy of the same formula (the 7th/8th
     * pointer arguments are passed in xof/wpl order here, not wpl/xof). */
    {
        u8 first = (u8) (hv->panPosX % 16);

        hv->wordPerLine = (u8) ((hv->fbSizeX + 0xF) / 16);
        hv->std = (hv->xfbMode == VI_XFBMODE_SF) ? hv->wordPerLine : (u8) ((hv->wordPerLine * 2) & 0xFE);
        hv->xof = first;
        hv->wpl = (u8) ((first + (hv->panSizeX + 0xF)) / 16);
    }
    hv->regs[VI_HSW] = (u16) (hv->std | (hv->wpl << 8));
    changed |= VI_BITMASK(VI_HSW);

    if (FBSet != 0) {
        setFbbRegs((u8 *) hv + 0xF0, &hv->tfbb, &hv->bfbb, &hv->rtfbb, &hv->rbfbb);
    }

    setVerticalRegs(hv->adjDispPosY, hv->dispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, hv->isBlack);

    OSRestoreInterrupts(enabled);
}
