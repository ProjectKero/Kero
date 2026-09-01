#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>

#define __VIRegs ((vu16*) 0xCC002000)

/* real SDK register indices, verbatim (projectPiki/pikmin2 include/Dolphin/hw_regs.h)
 * - independently cross-confirmed via direct disasm before this reference was found */
#define VI_VERT_TIMING        (0)
#define VI_DISP_CONFIG        (1)
#define VI_HORIZ_TIMING_0L    (2)
#define VI_HORIZ_TIMING_0U    (3)
#define VI_HORIZ_TIMING_1L    (4)
#define VI_HORIZ_TIMING_1U    (5)
#define VI_VERT_TIMING_ODD    (6)
#define VI_VERT_TIMING_ODD_U  (7)
#define VI_VERT_TIMING_EVEN   (8)
#define VI_VERT_TIMING_EVEN_U (9)
#define VI_BBI_ODD    (10)
#define VI_BBI_ODD_U  (11)
#define VI_BBI_EVEN   (12)
#define VI_BBI_EVEN_U (13)
#define VI_DISP_INT_0  (24)
#define VI_DISP_INT_0U (25)
#define VI_DISP_INT_1  (26)
#define VI_DISP_INT_1U (27)
#define VI_HSW (36)
#define VI_FCT_0  (38)
#define VI_FCT_0U (39)
#define VI_FCT_1  (40)
#define VI_FCT_1U (41)
#define VI_FCT_2  (42)
#define VI_FCT_2U (43)
#define VI_FCT_3  (44)
#define VI_FCT_3U (45)
#define VI_FCT_4  (46)
#define VI_FCT_4U (47)
#define VI_FCT_5  (48)
#define VI_FCT_5U (49)
#define VI_FCT_6  (50)
#define VI_FCT_6U (51)
#define VI_CLOCK_SEL (54)
#define VI_WIDTH (56)

/* real SDK name, verbatim (tww vi.c) */
BOOL IsInitialized;
u32 retraceCount;
BOOL flushFlag; /* real SDK name, verbatim (tww vi.c); non-static so VIFlush (vi_4.c) can reference it */
OSThreadQueue retraceQueue; /* real SDK name, verbatim (ac-decomp vi.c); non-static so VIWaitForRetrace (vi_2.c) can reference it */
static VIRetraceCallback PreCB;
static VIRetraceCallback PostCB;

/* real SDK names, verbatim (tww vi.c); non-static so VIFlush (vi_4.c) can reference them */
u32 encoderType; /* getEncoderType() always returns 1 in tww and is inlined away in VIInit here */
s16 displayOffsetH;
s16 displayOffsetV;
u32 changeMode;
/* no explicit variable here: the 4 bytes previously placeholdered as
 * lbl_8029C39C are natural 8-byte alignment padding before `changed` (a
 * u64) - confirmed via pikmin2's real vi.c, which declares changeMode then
 * changed with nothing in between */

/* shdwChangeMode/shdwChanged real names verbatim (tww/ac-decomp vi.c);
 * non-static so VIFlush (vi_4.c) can reference them */
u32 shdwChangeMode;
u64 shdwChanged;
u64 changed; /* real SDK name, verbatim (tww vi.c); non-static so VIFlush (vi_4.c) can reference it */

/* real SDK struct, verbatim (tww vi.c) - full field list confirmed via
 * getTiming()'s real per-entry stride (0x26/38 bytes, matches exactly) and
 * every field value in timing[]/taps[] below byte-matching tww's own data */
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

/* real SDK's HorVer (real type name VIPositionInfo, per projectPiki/pikmin2's
 * include/Dolphin/vi.h - Kero links the EXACT same VI SDK build as Pikmin 2,
 * confirmed via __VIVersion's byte-identical string and timing[]/taps[]
 * byte-identical data). Every field below and its offset is real, taken
 * directly from Pikmin 2's header - only the leading regs[60]+shdwRegs[60]
 * (0xF0 bytes) is Kero-specific: Pikmin 2 keeps both as separate static
 * arrays, Kero's build embeds them inside this struct instead (a real,
 * confirmed per-game SDK difference, not a guess - every other field's
 * offset is a fixed +0xF0 from Pikmin 2's, exactly the size of that prefix;
 * regs[]'s own presence confirmed by VIInit writing regs[VI_DISP_CONFIG] at
 * this struct's offset 2, matching Pikmin 2's real `regs[VI_DISP_CONFIG] =
 * dspCfg;` line exactly). */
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
    VITiming* timing;
} VIPositionInfo;

VIPositionInfo HorVer;

extern VITiming* CurrTiming;
extern u32 CurrTvMode;
extern u32 CurrBufAddr;
extern u32 NextBufAddr;

/* real SDK name/string, verbatim (tww vi.c) - byte content confirmed directly
 * from the retail DOL at 0x80259410 (build date differs from tww's, real SDK
 * data, not guessed) */
const char* __VIVersion = "<< Dolphin SDK - VI\trelease build: Apr 17 2003 12:33:22 (0x2301) >>";

/* real SDK data, verbatim (tww vi.c) - every value below confirmed byte-for-
 * byte identical against the retail DOL at 0x80259454 (timing[]) and
 * 0x802595D0 (taps[]), not copied from tww on faith */
static const VITiming timing[10] = {
    { 6, 240, 24, 25, 3, 2, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 6, 240, 24, 24, 4, 4, 12, 12, 12, 12, 520, 520, 520, 520, 526, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 5, 287, 35, 36, 1, 0, 13, 12, 11, 10, 619, 618, 617, 620, 625, 432, 64, 75, 106, 172, 380, 133, 420 },
    { 5, 287, 33, 33, 2, 2, 13, 11, 13, 11, 619, 621, 619, 621, 624, 432, 64, 75, 106, 172, 380, 133, 420 },
    { 6, 240, 24, 25, 3, 2, 16, 15, 14, 13, 518, 517, 516, 519, 525, 429, 64, 78, 112, 162, 373, 122, 412 },
    { 6, 240, 24, 24, 4, 4, 16, 14, 16, 14, 518, 520, 518, 520, 526, 429, 64, 78, 112, 162, 373, 122, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 12, 480, 44, 44, 10, 10, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 168, 379, 122, 412 },
    { 6, 241, 24, 25, 1, 0, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 159, 370, 122, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 180, 391, 122, 412 }
};

static const u16 taps[25] = {
    0x01F0, 0x01DC,
    0x01AE, 0x0174,
    0x0129, 0x00DB,
    0x008E, 0x0046,
    0x000C, 0x00E2,
    0x00CB, 0x00C0,
    0x00C4, 0x00CF,
    0x00DE, 0x00EC,
    0x00FC, 0x0008,
    0x000F, 0x0013,
    0x0013, 0x000F,
    0x000C, 0x0008,
    0x0001
};

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c -
 * exact SDK build match, see [[kero_pikmin2_sdk_match]] memory). Real SDK
 * declares this `static` too, but VIConfigure (src/dolphin/vi/vi_5.c, a
 * separate TU in this project's per-function file split) is a second real
 * caller, so it's non-static here purely as a decomp-tooling necessity -
 * same pattern already used for other cross-file HorVer dependencies. */
VITiming* getTiming(s32 mode) {
    switch (mode) {
    case 0: /* VI_TVMODE_NTSC_INT */
        return (VITiming*) &timing[0];
    case 1: /* VI_TVMODE_NTSC_DS */
        return (VITiming*) &timing[1];
    case 4: /* VI_TVMODE_PAL_INT */
        return (VITiming*) &timing[2];
    case 5: /* VI_TVMODE_PAL_DS */
        return (VITiming*) &timing[3];
    case 20: /* VI_TVMODE_EURGB60_INT */
        return (VITiming*) &timing[0];
    case 21: /* VI_TVMODE_EURGB60_DS */
        return (VITiming*) &timing[1];
    case 8: /* VI_TVMODE_MPAL_INT */
        return (VITiming*) &timing[4];
    case 9: /* VI_TVMODE_MPAL_DS */
        return (VITiming*) &timing[5];
    case 2: /* VI_TVMODE_NTSC_PROG */
        return (VITiming*) &timing[6];
    case 3: /* VI_TVMODE_NTSC_3D */
        return (VITiming*) &timing[7];
    case 16: /* VI_TVMODE_DEBUG_PAL_INT */
        return (VITiming*) &timing[2];
    case 17: /* VI_TVMODE_DEBUG_PAL_DS */
        return (VITiming*) &timing[3];
    case 24: /* VI_TVMODE_GCA_INT */
        return (VITiming*) &timing[8];
    case 26: /* VI_TVMODE_GCA_PROG */
        return (VITiming*) &timing[9];
    }
    return NULL;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * non-static in the real SDK too, unlike getTiming() above */
void __VIInit(s32 mode) {
    VITiming* tm;
    u32 nonInter;
    vu32 a;
    u32 tv;
    u16 hct, vct;

    nonInter = mode & 2;
    tv = (u32) mode >> 2;

    *(u32*) 0x800000CC = tv;

    tm = getTiming(mode);

    __VIRegs[VI_DISP_CONFIG] = 2;
    for (a = 0; a < 1000; a++) {
        ;
    }

    __VIRegs[VI_DISP_CONFIG] = 0;

    __VIRegs[VI_HORIZ_TIMING_0U] = tm->hlw << 0;
    __VIRegs[VI_HORIZ_TIMING_0L] = (tm->hce << 0) | (tm->hcs << 8);

    __VIRegs[VI_HORIZ_TIMING_1U] = (tm->hsy << 0) | ((tm->hbe640 & ((1 << 9) - 1)) << 7);
    __VIRegs[VI_HORIZ_TIMING_1L] = ((tm->hbe640 >> 9) << 0) | (tm->hbs640 << 1);

    __VIRegs[VI_VERT_TIMING] = (tm->equ << 0) | (0 << 4);

    __VIRegs[VI_VERT_TIMING_ODD_U] = (tm->prbOdd + tm->acv * 2 - 2) << 0;
    __VIRegs[VI_VERT_TIMING_ODD] = tm->psbOdd + 2 << 0;

    __VIRegs[VI_VERT_TIMING_EVEN_U] = (tm->prbEven + tm->acv * 2 - 2) << 0;
    __VIRegs[VI_VERT_TIMING_EVEN] = tm->psbEven + 2 << 0;

    __VIRegs[VI_BBI_ODD_U] = (tm->bs1 << 0) | (tm->be1 << 5);
    __VIRegs[VI_BBI_ODD] = (tm->bs3 << 0) | (tm->be3 << 5);

    __VIRegs[VI_BBI_EVEN_U] = (tm->bs2 << 0) | (tm->be2 << 5);
    __VIRegs[VI_BBI_EVEN] = (tm->bs4 << 0) | (tm->be4 << 5);

    __VIRegs[VI_HSW] = (40 << 0) | (40 << 8);

    __VIRegs[VI_DISP_INT_1U] = 1;
    __VIRegs[VI_DISP_INT_1] = (1 << 0) | (1 << 12) | (0 << 15);

    hct = (tm->hlw + 1);
    vct = (tm->nhlines / 2 + 1) | (1 << 12) | (0 << 15);
    __VIRegs[VI_DISP_INT_0U] = hct << 0;
    __VIRegs[VI_DISP_INT_0] = vct;

    if (mode != 2 && mode != 3 && mode != 26) { /* VI_TVMODE_NTSC_PROG/NTSC_3D/GCA_PROG */
        __VIRegs[VI_DISP_CONFIG] = (1 << 0) | (0 << 1) | (nonInter << 2) | (0 << 3) | (0 << 4) | (0 << 6) | (tv << 8);
        __VIRegs[VI_CLOCK_SEL] = 0;
    } else {
        __VIRegs[VI_DISP_CONFIG] = (1 << 0) | (0 << 1) | (1 << 2) | (0 << 3) | (0 << 4) | (0 << 6) | (tv << 8);
        __VIRegs[VI_CLOCK_SEL] = 1;
    }
}

/* real SDK name, verbatim (tww/ac-decomp vi.c) */
static s32 cntlzd(u64 bit)
{
    u32 hi;
    u32 lo;
    s32 value;

    hi = bit >> 32;
    lo = bit & 0xFFFFFFFF;
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return __cntlzw(lo) + 32;
}

/* real SDK name, verbatim (tww/ac-decomp vi.c) */
static int VISetRegs(void)
{
    s32 regIndex;

    if (shdwChangeMode != 1 || getCurrentFieldEvenOdd() != 0) {
        while (shdwChanged != 0) {
            regIndex = cntlzd(shdwChanged);
            __VIRegs[regIndex] = HorVer.shdwRegs[regIndex];
            shdwChanged &= ~((u64)1 << (63 - regIndex));
        }

        shdwChangeMode = 0;
        CurrTiming = HorVer.timing;
        CurrTvMode = HorVer.tv;
        CurrBufAddr = NextBufAddr;
        return 1;
    }

    return 0;
}

extern BOOL getCurrentFieldEvenOdd(void); /* real SDK name, verbatim (tww/ac-decomp vi.c) */
extern void SIRefreshSamplingRate(void); /* real SDK name, verbatim (tww/ac-decomp vi.c) */

static void __VIRetraceHandler(__OSInterrupt unused, OSContext* context);

/* real SDK name, verbatim (tww vi.c). The OSInitThreadQueue and
 * __OSSetInterruptHandler/__OSLockSram calls below take fewer arguments than
 * raw m2c decompilation inferred - confirmed via direct disasm of the retail
 * DOL (0x800dc270/0x800dc2ac/0x800dbfe8): the extra "arguments" m2c inferred
 * were registers incidentally still live from unrelated preceding stores, not
 * real call arguments (all three real callees are already independently
 * confirmed elsewhere in this codebase to take fewer params). */
/* real SDK name, verbatim (ac-decomp vi.c) - merged from vi_2.c (adjacent
 * 0x800DC2D8-0x800DC32C block, immediately following this file's own range) */
void VIWaitForRetrace(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 reset = retraceCount;
    do {
        OSSleepThread(&retraceQueue);
    } while (reset == retraceCount);
    OSRestoreInterrupts(enabled);
}

void VIInit(void)
{
    s16 temp_r0_2;
    s16 temp_r4;
    s16 temp_r5;
    s16 temp_r6_2;
    s16 var_r0;
    s16 var_r7;
    s16 var_r8;
    s32 temp_r10;
    s32 temp_r12;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r0_2;
    s32 var_r11;
    s32 var_r6;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r9;
    s8 temp_r0;
    u16 temp_r29;
    u16 temp_r4_2;
    u32 var_r3;

    if (!IsInitialized) {
        OSRegisterVersion(__VIVersion);
        IsInitialized = TRUE;
        encoderType = 1; /* getEncoderType() inlined - always returns 1, see tww vi.c */
        if (!(__VIRegs[VI_DISP_CONFIG] & 1)) {
            __VIInit(0); /* VI_TVMODE_NTSC_INT */
        }
        retraceCount = 0;
        changed = 0;
        shdwChanged = 0;
        changeMode = 0;
        shdwChangeMode = 0;
        flushFlag = 0;
        __VIRegs[VI_FCT_0U] = (s16) (taps[0] | ((taps[1] << 0xA) & 0xFC00));
        __VIRegs[VI_FCT_0] = (s16) (((s32) taps[1] >> 6) | (taps[2] * 0x10));
        __VIRegs[VI_FCT_1U] = (s16) (taps[3] | ((taps[4] << 0xA) & 0xFC00));
        __VIRegs[VI_FCT_1] = (s16) (((s32) taps[4] >> 6) | (taps[5] * 0x10));
        __VIRegs[VI_FCT_2U] = (s16) (taps[6] | ((taps[7] << 0xA) & 0xFC00));
        __VIRegs[VI_FCT_2] = (s16) (((s32) taps[7] >> 6) | (taps[8] * 0x10));
        __VIRegs[VI_FCT_3U] = (s16) (taps[9] | (taps[10] << 8));
        __VIRegs[VI_FCT_3] = (s16) (taps[11] | (taps[12] << 8));
        __VIRegs[VI_FCT_4U] = (s16) (taps[13] | (taps[14] << 8));
        __VIRegs[VI_FCT_4] = (s16) (taps[15] | (taps[16] << 8));
        __VIRegs[VI_FCT_5U] = (s16) (taps[17] | (taps[18] << 8));
        __VIRegs[VI_FCT_5] = (s16) (taps[19] | (taps[20] << 8));
        __VIRegs[VI_FCT_6U] = (s16) (taps[21] | (taps[22] << 8));
        temp_r4 = taps[23] | (taps[24] << 8);
        __VIRegs[VI_FCT_6] = temp_r4;
        __VIRegs[VI_WIDTH] = 0x280;
        temp_r0 = __OSLockSram()->displayOffsetH;
        displayOffsetV = 0;
        displayOffsetH = (s16) temp_r0;
        __OSUnlockSram(0);
        temp_r29 = __VIRegs[VI_DISP_CONFIG];
        HorVer.nonInter = (s32) ((temp_r29 >> 2U) & 1);
        HorVer.tv = (u32) ((temp_r29 >> 8U) & 3);
        if (((u32) *(u32*) 0x800000CC == 1U) && (HorVer.tv == 0)) {
            HorVer.tv = 5U;
        }
        var_r3 = HorVer.tv;
        if (var_r3 == 3) {
            var_r3 = 0;
        }
        HorVer.timing = getTiming((var_r3 * 4) + HorVer.nonInter);
        HorVer.regs[VI_DISP_CONFIG] = temp_r29; /* real SDK code, verbatim (pikmin2 vi.c: regs[VI_DISP_CONFIG] = dspCfg;) */
        var_r8 = 0;
        CurrTiming = HorVer.timing;
        CurrTvMode = HorVer.tv;
        HorVer.dispSizeX = 0x280U;
        HorVer.dispSizeY = (u16) ((CurrTiming->acv * 2) & 0xFFFE);
        HorVer.dispPosX = (s16) ((s32) (0x2D0 - HorVer.dispSizeX) / 2);
        HorVer.dispPosY = 0U;
        var_r0 = 0x2D0 - HorVer.dispSizeX;
        temp_r5 = HorVer.dispPosX + displayOffsetH;
        if (temp_r5 > var_r0) {

        } else {
            if (temp_r5 < 0) {

            } else {
                var_r8 = temp_r5;
            }
            var_r0 = var_r8;
        }
        HorVer.adjDispPosX = var_r0;
        if ((s32) HorVer.xfbMode == 0) {
            var_r11 = 2;
        } else {
            var_r11 = 1;
        }
        temp_r0_2 = HorVer.dispPosY & 1;
        var_r7 = (s16) HorVer.dispPosY + displayOffsetV;
        if (var_r7 > temp_r0_2) {

        } else {
            var_r7 = temp_r0_2;
        }
        HorVer.adjDispPosY = var_r7;
        temp_r12 = ((s16) CurrTiming->acv * 2) - temp_r0_2;
        temp_r9 = (s16) HorVer.dispPosY + ((s16) HorVer.dispSizeY + displayOffsetV);
        if ((temp_r9 - temp_r12) > 0) {
            var_r9 = temp_r9 - temp_r12;
        } else {
            var_r9 = 0;
        }
        temp_r10 = (s16) HorVer.dispPosY + displayOffsetV;
        if ((temp_r10 - temp_r0_2) < 0) {
            var_r7_2 = temp_r10 - temp_r0_2;
        } else {
            var_r7_2 = 0;
        }
        HorVer.adjDispSizeY = (s16) ((HorVer.dispSizeY + var_r7_2) - var_r9);
        temp_r9_2 = (s16) HorVer.dispPosY + displayOffsetV;
        if ((temp_r9_2 - temp_r0_2) < 0) {
            var_r7_3 = temp_r9_2 - temp_r0_2;
        } else {
            var_r7_3 = 0;
        }
        HorVer.adjPanPosY = (s16) (HorVer.panPosY - (var_r7_3 / var_r11));
        temp_r6 = (s16) HorVer.dispPosY + ((s16) HorVer.dispSizeY + displayOffsetV);
        if ((temp_r6 - temp_r12) > 0) {
            var_r6 = temp_r6 - temp_r12;
        } else {
            var_r6 = 0;
        }
        temp_r5_2 = (s16) HorVer.dispPosY + displayOffsetV;
        if ((temp_r5_2 - temp_r0_2) < 0) {
            var_r0_2 = temp_r5_2 - temp_r0_2;
        } else {
            var_r0_2 = 0;
        }
        HorVer.adjPanSizeY = (s16) ((HorVer.panSizeY + (var_r0_2 / var_r11)) - (var_r6 / var_r11));
        HorVer.fbSizeX = 0x280;
        temp_r6_2 = (CurrTiming->acv * 2) & 0xFFFE;
        HorVer.fbSizeY = temp_r6_2;
        HorVer.panPosX = 0;
        HorVer.panPosY = 0U;
        HorVer.panSizeX = 0x280;
        temp_r4_2 = (CurrTiming->acv * 2) & 0xFFFE;
        HorVer.panSizeY = temp_r4_2;
        HorVer.xfbMode = VI_XFBMODE_SF;
        HorVer.wordPerLine = 0x28;
        HorVer.std = 0x28;
        HorVer.wpl = 0x28;
        HorVer.xof = 0;
        HorVer.isBlack = TRUE;
        HorVer.is3D = FALSE;
        OSInitThreadQueue(&retraceQueue);
        __VIRegs[VI_DISP_INT_0] &= 0x7FFF; /* real SDK code, verbatim (tww/pikmin2 vi.c) - confirmed via disasm: both reads/writes target fixed 0xCC002030/0xCC002034, not the pointer arithmetic m2c inferred */
        __VIRegs[VI_DISP_INT_1] &= 0x7FFF;
        PreCB = 0;
        PostCB = 0;
        __OSSetInterruptHandler(0x18, __VIRetraceHandler);
        __OSUnmaskInterrupts(0x80);
    }
}

/* real SDK name, confirmed via pikmin2's real vi.c (static VIPositionCallback
 * PositionCallback;) - Kero's build has the raw position-interrupt callback
 * path compiled in; neither tww nor ac-decomp implement it (their
 * __VIRetraceHandler just returns early on inter&4/inter&8) */
static VIPositionCallback PositionCallback;

static void __VIRetraceHandler(__OSInterrupt unused, OSContext* context)
{
    OSContext exceptionContext;
    vu16* p;
    u16 reg;
    u32 inter;
    s16 x, y;

    inter = 0;
    p = &__VIRegs[0x18];
    reg = *p;
    if (reg & 0x8000) {
        *p = reg & ~0x8000;
        inter |= 1;
    }
    p = &__VIRegs[0x1A];
    reg = *p;
    if (reg & 0x8000) {
        *p = reg & ~0x8000;
        inter |= 2;
    }
    p = &__VIRegs[0x1C];
    reg = *p;
    if (reg & 0x8000) {
        *p = reg & ~0x8000;
        inter |= 4;
    }
    p = &__VIRegs[0x1E];
    reg = *p;
    if (reg & 0x8000) {
        *p = reg & ~0x8000;
        inter |= 8;
    }

    if ((inter & 4) || (inter & 8)) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        if (PositionCallback) {
            __VIGetCurrentPosition(&x, &y);
            PositionCallback(x, y);
        }
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        return;
    }

    retraceCount += 1;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (PreCB) {
        PreCB(retraceCount);
    }

    if (flushFlag != 0) {
        if (VISetRegs() != 0) {
            flushFlag = 0;
            SIRefreshSamplingRate();
        }
    }

    if (PostCB) {
        OSClearContext(&exceptionContext);
        PostCB(retraceCount);
    }

    OSWakeupThread(&retraceQueue);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
