#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/hw_regs.h>
#include <dolphin/gx/GXInit.h>
#include "dolphin/vi/getCurrentFieldEvenOdd.h"

/* real SDK name, verbatim (tww vi.c) */
BOOL IsInitialized;
u32 retraceCount;
u32 flushFlag; /* real SDK type (pikmin2: static u32); unsigned so __VIRetraceHandler's `if (flushFlag)` generates cmplwi like the retail vi.o. non-static: retail vi.o exports it GLOBAL */
OSThreadQueue retraceQueue; /* real SDK name, verbatim (ac-decomp vi.c); non-static so VIWaitForRetrace (merged from vi_2.c) can reference it */
static VIRetraceCallback PreCB;
static VIRetraceCallback PostCB;

/* real SDK names, verbatim (tww vi.c); non-static so VIFlush below can reference them */
u32 encoderType; /* getEncoderType() always returns 1 in tww and is inlined away in VIInit here */
s16 displayOffsetH;
s16 displayOffsetV;
vu32 changeMode; /* volatile per pikmin2's real vi.c (static vu32); the volatile forces the RMW reloads the retail emits in VIFlush */
/* no explicit variable here: the 4 bytes previously placeholdered as
 * lbl_8029C39C are natural 8-byte alignment padding before `changed` (a
 * u64) - confirmed via pikmin2's real vi.c, which declares changeMode then
 * changed with nothing in between */

/* shdwChangeMode/shdwChanged real names verbatim (tww/ac-decomp vi.c);
 * non-static so VIFlush below can reference them. volatile per pikmin2. */
vu32 shdwChangeMode;
vu64 shdwChanged;
vu64 changed; /* volatile per pikmin2's real vi.c (static vu64); real SDK name verbatim (tww vi.c) */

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
 * dspCfg;` line exactly). Every function below in this file is a genuine
 * fragment of this one real SDK vi.c TU (confirmed via address contiguity,
 * numbered-suffix file history, and per-function doc comments below) - all
 * previously-separate per-function partial views of this struct (each
 * modeling only the fields it needed) have been consolidated into this one
 * real definition as part of that fusion. */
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
u32 CurrTvMode;  /* real backing storage - scope:local per symbols.txt, but this file's own VIGetTvFormat needs it visible; see game/OSInternalStateGap1a.c's top comment for the general "scope:local fields need a real owning-file definition" pattern this follows */
extern u32 CurrBufAddr;
extern u32 NextBufAddr;
extern u32 FBSet; /* real SDK name, verbatim (pikmin2 vi.c: `static u32 FBSet;`) */
extern u32 g_printedDebugPalCaution; /* one-shot guard for the VIConfigure caution message below - inlined there rather than a separate PrintDebugPalCaution call, unlike pikmin2's own source */

/* Real __VIVersion (`const char* __VIVersion = "<< Dolphin SDK - VI\t
 * release build: Apr 17 2003 12:33:22 (0x2301) >>";`, matching pikmin2's
 * own build date, not tww's) - real definition, not a hardcoded-address
 * extern: the earlier attempt at faking just the .sdata POINTER WORD's
 * bit pattern via `(char*)0x80258E28`-style cast (see
 * kero_data_gap_sweep_2026_09_12 memory) was correctly reverted since it
 * regressed this file's own fuzzy-match% for no real benefit - but that
 * was only necessary because the string's own backing storage (this
 * whole ~3KB .data blob, 0x80258A20-0x80259604) was out of scope at the
 * time. Now that this blob is landed, the REAL SDK source line itself
 * (verbatim, matching pikmin2/tww) is the correct fix. The pointer word
 * itself DOES land in .sdata via a normal relocation, exactly like
 * retail (dtk's own split step auto-detected and claimed 0x8029BE78 for
 * this file once this real definition existed, no manual splits.txt
 * edit needed). The STRING TEXT itself, however, lands in .rodata in
 * this compile rather than retail's real .data (address 0x80259410) -
 * same general "wrong section for this one literal" class already seen
 * on this file's own former "vi.c\0" OSPanic literal (see
 * kero_data_gap_sweep_2026_09_12 memory's second caveat) and on
 * dolphin/gx/GXTexture.c's `static const` .sdata2 gap, but NOT the same
 * root cause: this is a plain non-static, non-const, real-signature
 * pointer-to-literal (matching pikmin2 exactly), and neither declaring
 * the pointer non-const (`char*`) nor any other tried variant moved the
 * literal to .data - genuinely unexplained, not chased further this
 * pass. Left as the real SDK source line regardless (matches retail's
 * pointer-word behavior and is the semantically-correct definition even
 * though this one string's own bytes don't yet land at the right
 * address in our build). vi.c is NonMatching and never actually linked
 * into main.dol under any current config (see configure.py), so this
 * has no linking-conflict risk either way. */
const char *__VIVersion = "<< Dolphin SDK - VI\trelease build: Apr 17 2003 12:33:22 (0x2301) >>";

/* real SDK data, verbatim (tww vi.c) - every value below confirmed byte-for-
 * byte identical against the retail DOL at 0x80259454 (timing[]) and
 * 0x802595D0 (taps[]), not copied from tww on faith. Non-`const` (matching
 * pikmin2/tww's own real `static VITimingInfo timing[10]`/`static u16
 * taps[25]`, neither declared const) - a `static const` declaration here
 * was the same wrong-section bug class as dolphin/gx/GXTexture.c's own
 * .sdata/.sdata2 gap (see kero_gxtexture_sdata_gap_2026_09_12 memory):
 * MWCC promotes `static const` aggregates to .sdata2/.rodata, but
 * retail's own real .data placement (address 0x80259454, well inside the
 * .data section) proves these are genuinely non-const in the real SDK
 * build. */
static VITiming timing[10] = {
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

static u16 taps[25] = {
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

/**
 * @note Address: 0x800DBB88
 * @note Size: 0xA0
 * @note Match: 96.7% (fuzzy)
 *
 * Real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c -
 * exact SDK build match, see [[kero_pikmin2_sdk_match]] memory). Real SDK
 * declares this `static` too, but VIConfigure below is a second real caller
 * (this project's per-function decomp file split previously put it in a
 * separate TU, since fused back into this one file - non-static kept as-is
 * for now, not yet re-verified as safe to revert to static).
 *
 * Residual (18 raw bytes + 1 jump-table relocation, confirmed via
 * elfutil.py diff): retail computes ONE shared base address into r5 -
 * the address of `lbl_80259410` (a real preceding 0x44-byte .data string
 * immediately before `timing[]`, confirmed via symbols.txt: `timing`'s
 * own real address 0x80259454 is exactly `lbl_80259410 + 0x44`) - then
 * reaches every `&timing[N]` as `r5 + (0x44 + N*sizeof(VITiming))`. Our
 * compile instead computes `timing`'s own address directly as its own
 * independent base, so case 0 becomes a plain `mr r3,r5` instead of
 * `addi r3,r5,0x44`, and every other case's offset is 0x44 short of
 * retail's. This is the same class as the anonymous-vs-named pooled-
 * constant gap elsewhere in this project, but for a MULTI-REFERENCE
 * shared base across 2 adjacent globals rather than a single scalar
 * constant - the register-tiebreak skill's own caution about this being
 * a harder, not-reliably-forceable-from-C case applies; not chased
 * further. Also 1 anonymous local jump-table label vs retail's real
 * `jumptable_80259604` (the standard unfixable-from-C-source class
 * documented project-wide).
 */
VITiming* getTiming(VITVMode mode) {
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
    u32 tv, tvForReg;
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

/* real SDK name, verbatim (tww/ac-decomp vi.c) - shared by both VISetRegs
 * below and VIFlush below (this project's per-function decomp file split
 * previously duplicated this same body into 2 separate TUs, each fully
 * inlining its own copy with no out-of-line symbol - confirmed via nm on
 * both prior .o files - so collapsing to one shared definition here doesn't
 * change either call site's codegen). */
static inline s32 cntlzd(u64 bit)
{
    u32 hi;
    u32 lo;
    s32 value;

    hi    = (u32)(bit >> 32);
    lo    = (u32)(bit & 0xFFFFFFFF);
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return __cntlzw(lo) + 32;
}

/* real SDK name, verbatim (tww/ac-decomp vi.c). `static inline` (not plain
 * `static`): the retail vi.o has NO VISetRegs symbol - the 2003 SDK inlines
 * it into __VIRetraceHandler/VIFlush and emits no out-of-line copy; a plain
 * `static` makes MWCC 1.2.5n keep a dead 0x11c copy in our vi.o. Inlined,
 * so no standalone address/Match line. */
static inline int VISetRegs(void)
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

/* real SDK name, verbatim (tww/ac-decomp vi.c) */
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

/**
 * @note Address: 0x800DB8D0
 * @note Size: 0x274
 * @note Match: 99.01% (fuzzy)
 *
 * Real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c -
 * the 2003 SDK shape uses a single u16 viReg + direct __VIRegs[VI_DISP_INT_N]
 * access, `u32 inter = 0` at declaration, s16 x, y scoped in the
 * PositionCallback block). The volatile on changed/shdwChanged (pikmin2:
 * static vu64) closes the frame-size gap (now 0x274, matches retail) and the
 * 64-bit flush RMW; the residual 14 bytes is a register-allocation tie in the
 * inlined cntlzd/flush, not a source-shape gap. */
static void __VIRetraceHandler(__OSInterrupt unused, OSContext* context)
{
    OSContext exceptionContext;
    u16 viReg;
    u32 inter = 0;

    viReg = __VIRegs[VI_DISP_INT_0];
    if (viReg & 0x8000) {
        __VIRegs[VI_DISP_INT_0] = (u16)(viReg & ~0x8000);
        inter |= 1;
    }

    viReg = __VIRegs[VI_DISP_INT_1];
    if (viReg & 0x8000) {
        __VIRegs[VI_DISP_INT_1] = (u16)(viReg & ~0x8000);
        inter |= 2;
    }

    viReg = __VIRegs[VI_DISP_INT_2];
    if (viReg & 0x8000) {
        __VIRegs[VI_DISP_INT_2] = (u16)(viReg & ~0x8000);
        inter |= 4;
    }

    viReg = __VIRegs[VI_DISP_INT_3];
    if (viReg & 0x8000) {
        __VIRegs[VI_DISP_INT_3] = (u16)(viReg & ~0x8000);
        inter |= 8;
    }

    if ((inter & 4) || (inter & 8)) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        if (PositionCallback) {
            s16 x, y;
            __VIGetCurrentPosition(&x, &y);
            (*PositionCallback)(x, y);
        }
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        return;
    }

    retraceCount++;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (PreCB) {
        (*PreCB)(retraceCount);
    }

    if (flushFlag) {
        if (VISetRegs()) {
            flushFlag = 0;
            SIRefreshSamplingRate();
        }
    }

    if (PostCB) {
        OSClearContext(&exceptionContext);
        (*PostCB)(retraceCount);
    }

    OSWakeupThread(&retraceQueue);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

/**
 * @note Address: 0x800DBB44
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * sits immediately after __VIRetraceHandler. Only the POST callback is in this
 * .o; VISetPreRetraceCallback lives in a different retail fragment (not in
 * vi.o), so it is intentionally NOT defined here. Declared in dolphin/vi.h. */
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback)
{
    int interrupt;
    VIRetraceCallback oldCallback;

    oldCallback = PostCB;

    interrupt = OSDisableInterrupts();
    PostCB    = callback;
    OSRestoreInterrupts(interrupt);

    return oldCallback;
}

/* real SDK macro, verbatim (pikmin2 vi.c) - matches the (u64)1 << (63-i)
 * pattern already used directly in VIFlush below. The individual register-
 * index macros VIConfigure/VIConfigurePan/setFbbRegs/setVerticalRegs below
 * use (VI_DISP_CONFIG, VI_HORIZ_TIMING_*, VI_VERT_TIMING*, VI_BBI_*,
 * VI_TOP_FIELD_BASE_*, VI_BTTM_FIELD_BASE_*, VI_HSW, VI_HSR, VI_WIDTH,
 * VI_CLOCK_SEL, VI_DISP_INT_0/0U) all come from dolphin/hw_regs.h, already
 * included above - this file's per-function decomp split previously
 * red-defined local copies of the same macros in a now-removed separate TU
 * that didn't include hw_regs.h itself; fusing back into this file made
 * those local copies redundant with hw_regs.h's real ones. */
#define VI_BITMASK(index) (1ull << (63 - (index)))

/**
 * @note Address: 0x800DC600
 * @note Size: 0x1a0
 * @note Match: 100% (fuzzy) - IDENTICAL
 *
 * Real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * confirmed live caller: VIConfigure below. Writes the shadow `regs[]`
 * (HorVer.regs, not the live __VIRegs MMIO) - confirmed via disasm
 * (HorVer-relative offset 0x6c, matching regs[VI_CLOCK_SEL]'s byte offset).
 *
 * The volatile on `changed` (pikmin2: static vu64) was the missing piece:
 * it forces the full 64-bit read-modify-write (load lo+hi, or, store lo+hi)
 * per register that retail emits, which also closed the 32-byte size gap
 * (0x180 -> 0x1a0). Now a full byte-identical match. */
static void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black) {
    u16 actualPrbOdd, actualPrbEven, actualPsbOdd, actualPsbEven, actualAcv, c, d;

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
        actualPrbOdd = (u16) (prbEven + d * dispPosY);
        actualPsbOdd = (u16) (psbEven + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16) (prbOdd + d * dispPosY);
        actualPsbEven = (u16) (psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
    }

    actualAcv = (u16) (dispSizeY / c);

    if (black) {
        actualPrbOdd += 2 * actualAcv - 2;
        actualPsbOdd += 2;
        actualPrbEven += 2 * actualAcv - 2;
        actualPsbEven += 2;
        actualAcv = 0;
    }

    HorVer.regs[VI_VERT_TIMING] = (u16) (equ | actualAcv << 4);
    changed |= VI_BITMASK(VI_VERT_TIMING);

    HorVer.regs[VI_VERT_TIMING_ODD_U] = (u16) actualPrbOdd << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD_U);

    HorVer.regs[VI_VERT_TIMING_ODD] = (u16) actualPsbOdd << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD);

    HorVer.regs[VI_VERT_TIMING_EVEN_U] = (u16) actualPrbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN_U);

    HorVer.regs[VI_VERT_TIMING_EVEN] = (u16) actualPsbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * `hv` is passed by VIConfigure/VIConfigurePan below as
 * `(u8*)&HorVer + 0xF0`, i.e. pikmin2's OWN (no regs/shdwRegs prefix) struct
 * addressing, NOT this file's Kero-absolute VIPositionInfo (which is
 * +0xF0 shifted) - every field below is confirmed via disasm using
 * PIKMIN2-relative offsets (Kero-absolute minus 0xF0): 0x2C=wordPerLine,
 * 0x30=bufAddr, 0x16=panPosX, 0xE=adjPanPosY, 0x20=xfbMode, 0x3C=xof,
 * 0x44=is3D, 0x48=rbufAddr - all match VIConfigure's own already-confirmed
 * field roles exactly. The 4 written HorVer.regs[] indices (14/15/18/19 for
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
 * CONFIRMED beyond any structural doubt: an OSPanic call inside embeds both
 * the real filename ("vi.c") and this exact function name verbatim
 * ("VIConfigure(): Tried to change mode from (%d) to (%d), which is
 * forbidden\n" - byte-identical to pikmin2's own OSErrorLine message, with
 * Kero's build substituting plain OSPanic for OSErrorLine). Every touched
 * HorVer field/regs[] index below lines up exactly with pikmin2's real
 * VIConfigure, cross-checked field-by-field (see also VIInit above, which
 * shares the identical adjDispPosX/Y clamp formula verbatim).
 * pikmin2's separate AdjustPosition/setInterruptRegs/setPicConfig helper
 * calls are inlined directly here instead - no separate `bl` to any of them
 * appears in the real disasm, so Kero's build (or a later/optimized SDK
 * revision) folds them into VIConfigure itself, same as VIInit already does
 * for its own copy of the position-clamp logic. */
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

    /* AdjustPosition(tm->acv), inlined - identical formula to VIInit's own
     * copy above (adjDispPosX/adjDispPosY/adjDispSizeY/adjPanPosY/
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

/**
 * @note Address: 0x800DD35C
 * @note Size: 0x130
 * @note Match: 94.07% (fuzzy)
 *
 * The volatile on changed/shdwChanged/changeMode/shdwChangeMode (pikmin2:
 * static vu64/vu32) closes most of the gap (was 75.37%): it forces the
 * retail's 64-bit RMW plus the changeMode OR-then-zero sequence. Residual
 * 18 bytes is the two `bl` self-calls (the shift + cntlzd emitted as
 * out-of-line calls retail makes) plus register allocation.
 *
 * pikmin2's real source (projectPiki/pikmin2 src/Dolphin/vi/vi.c) writes this
 * as direct HorVer.field access with no local pointer - tried verbatim here
 * and it measurably REGRESSED Kero's match (87 instrs, 69 mismatches vs
 * better with the pointer form below) - Kero's specific -O4 compile wants a
 * persistent base-address register kept live across the loop, same class of
 * gap as VISetBlack below (matching literal C source style doesn't guarantee
 * matching codegen - the permuter is still the right tool for this).
 *
 * INVESTIGATED 2026-09-06: reviewed a full decomp-permuter scaffold
 * (best saved score 2255) for this function - REJECTED THE WHOLE
 * SCAFFOLD, not just the top candidate. Every one of the 12+ lowest-
 * scoring outputs sampled (2255 through 2750) carried a real bug, not
 * just a register tie-break: most collapse `shdwChangeMode |=
 * changeMode; changeMode = 0;` into either `changeMode = (shdwChangeMode
 * = 0);` or reorder `changeMode = 0` to before the `|=`/before
 * OSDisableInterrupts(), both of which discard shdwChangeMode's real
 * accumulated bits instead of OR-ing them in (confirmed wrong via
 * target.o disasm: retail's real 0x28-0x40 block does the OR into
 * shdwChangeMode THEN zeroes changeMode); others read `regIndex`
 * uninitialized before its first real assignment (via a `* 0` no-op
 * multiply meant to be dead but still evaluated, or an uninitialized
 * `VIPositionInfo*`/`u64` local used before being set) - genuine UB, not
 * just cosmetic; one moved `changeMode = 0` inside the while loop so it
 * never executes at all if `changed` starts at 0; one changed the loop
 * condition to key off `shdwChanged` instead of `changed`, which can
 * both loop when it shouldn't and index `regs[]`/`shdwRegs[]` out of
 * bounds via `cntlzd(0)`; one added an early duplicate `NextBufAddr =
 * p->bufAddr` store that retail's real disasm confirms doesn't exist
 * (only one store, right before OSRestoreInterrupts). Do not re-land
 * from this scaffold without re-verifying against target.o disasm
 * line-by-line first - see kero_permuter_playbook memory. */
void VIFlush(void) {
    VIPositionInfo* p = &HorVer;
    BOOL enabled;
    s32 regIndex;

    enabled = OSDisableInterrupts();
    shdwChangeMode |= changeMode;
    changeMode = 0;
    shdwChanged |= changed;

    while (changed != 0) {
        regIndex = cntlzd(changed);
        p->shdwRegs[regIndex] = p->regs[regIndex];
        changed &= ~((u64)1 << (63 - regIndex));
    }

    flushFlag = 1;
    NextBufAddr = p->bufAddr;
    OSRestoreInterrupts(enabled);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * same setFbbRegs call convention already confirmed by VIConfigure above
 * (pikmin2-relative `(u8*)&HorVer + 0xF0` first argument, not this struct's
 * Kero-absolute addressing). TRUE 100% (raw_bytes_match confirmed): retail
 * computes `&HorVer` into a saved register (r31) BEFORE OSDisableInterrupts(),
 * keeping `fb` itself in a second saved register (r30) across that call -
 * declaring the local `p = &HorVer` pointer before OSDisableInterrupts()
 * (not after, and not as a bare `HorVer.bufAddr = fb` field access, both of
 * which recompute the address later using a scratch reg) reproduces this
 * exact register-allocation order with zero other source changes. */
void VISetNextFrameBuffer(void* fb) {
    VIPositionInfo* p = &HorVer;
    BOOL enabled = OSDisableInterrupts();
    p->bufAddr = (u32) fb;
    FBSet = 1;
    setFbbRegs((u8*) p + 0xF0, &p->tfbb, &p->bfbb, &p->rtfbb, &p->rbfbb);
    OSRestoreInterrupts(enabled);
}

/* real SDK name, verbatim (tww/ac-decomp vi.c) - merged from vi_1.c (adjacent
 * 0x800DD574-0x800DD57C block, immediately following this file's own range) */
u32 VIGetRetraceCount(void) {
    return retraceCount;
}

/* 100% byte-match, found via decomp-permuter (see tools/permuter_work/VISetBlack/output-0-1)
 * once the real GC/1.2.5n compiler was used (this file's real mw_version - see
 * kero_permuter_setup memory) - the VIPositionInfo* alias is pure register-allocation
 * shaping, not a real semantic difference. */
void VISetBlack(BOOL black) {
    VITiming* tm;
    VIPositionInfo* p;
    BOOL wasEnabled;
    BOOL enabled;
    p = &HorVer;
    wasEnabled = OSDisableInterrupts();
    HorVer.isBlack = black;
    enabled = wasEnabled;
    tm = p->timing;
    setVerticalRegs(p->adjDispPosY, p->dispSizeY,
                tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven,
                p->isBlack);
    OSRestoreInterrupts(enabled);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * a real, STANDALONE function here (unlike __VIGetCurrentPosition's own
 * call site below: that site inlines this same body instead of calling it).
 * Real name/size confirmed by the exact 0x3C-byte gap this fills between
 * VIGetRetraceCount above (ends 0x800DD57C) and getCurrentFieldEvenOdd below
 * (starts 0x800DD5B8) - matches pikmin2's own GetCurrentDisplayPosition size
 * (0x3C) exactly, and is a real (not inlined) call from getCurrentHalfLine
 * below, confirmed by that address math working out with no slack left
 * over. */
static void GetCurrentDisplayPosition(u32* hct, u32* vct) {
    u32 hcount, vcount0, vcount;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);

    *hct = hcount;
    *vct = vcount;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) - has no standalone
 * address in pikmin2's own build either (its doc comment there also reads
 * "Address: N/A"), so this project's -O4 build inlining it into both real
 * callers below (getCurrentFieldEvenOdd/VIGetCurrentLine) matches pikmin2's
 * own compiler behavior, not a Kero-specific quirk. */
/* `static inline` (not plain `static`): the retail vi.o has NO getCurrentHalfLine
 * symbol - the 2003 SDK inlines it into both callers (getCurrentFieldEvenOdd/
 * VIGetCurrentLine) and emits no out-of-line copy. A plain `static` definition
 * makes MWCC 1.2.5n keep a dead 0x50 out-of-line copy in our vi.o; `static
 * inline` suppresses it while preserving the identical inlined codegen. */
static inline u32 getCurrentHalfLine(void) {
    u32 hcount, vcount;
    GetCurrentDisplayPosition(&hcount, &vcount);
    return ((vcount - 1) << 1) + ((hcount - 1) / CurrTiming->hlw);
}

/**
 * @note Address: 0x800DD5B8
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Real SDK name/body, verbatim (projectPiki/pikmin2 vi.c). Returns u32 (not
 * BOOL) so callers comparing the result emit cmplwi (unsigned) like retail. */
u32 getCurrentFieldEvenOdd(void) {
    return (getCurrentHalfLine() < CurrTiming->nhlines) ? 1 : 0;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c). Only remaining
 * gap (objdiff-cli confirmed, see this project's own verification
 * standard): retail's real compiled HorVer.adjDispPosY access splits its
 * address as a materialized `HorVer+0xf0` intermediate (lis/addi) then a
 * +0xa D-form load offset, exactly the same final address (HorVer+0xfa)
 * this file's own direct `HorVer.adjDispPosY` produces as a single
 * `HorVer@ha/@l` + 0xfa load - tried both an inline
 * `((VIPositionInfo*)((u8*)&HorVer+0xF0))->adjDispPosY` cast (pikmin2's own
 * no-prefix field offset, mirroring setFbbRegs' own call convention above)
 * and the same cast stored in an explicit local pointer variable (both
 * right after OSRestoreInterrupts, matching source order) - MWCC
 * constant-folds the +0xF0/+0xA split back into one +0xfa offset either
 * way, so this exact retail split isn't reachable via source
 * restructuring alone. Only 3 real diffs (2 DIFF_ARG_MISMATCH relocation
 * addends + the resulting load immediate byte), same final semantic
 * address on both sides - a genuine addressing-split residual, not a
 * logic gap. */
u32 VIGetNextField(void) {
    u32 nextField;
    BOOL interrupt;

    interrupt = OSDisableInterrupts();
    nextField = getCurrentFieldEvenOdd() ^ 1;
    OSRestoreInterrupts(interrupt);
    return nextField ^ (HorVer.adjDispPosY & 1);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) */
u32 VIGetCurrentLine(void) {
    u32 line;
    VITiming* tm;
    BOOL interrupt;

    tm = CurrTiming;
    interrupt = OSDisableInterrupts();
    line = getCurrentHalfLine();
    OSRestoreInterrupts(interrupt);

    if (line >= tm->nhlines) {
        line -= tm->nhlines;
    }

    return (line >> 1);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) */
u32 VIGetTvFormat(void) {
    u32 fmt;
    int interrupt;

    interrupt = OSDisableInterrupts();

    switch (CurrTvMode) {
    case VI_NTSC:
    case VI_DEBUG:
    case VI_GCA:
        fmt = VI_NTSC;
        break;
    case VI_PAL:
    case VI_DEBUG_PAL:
        fmt = VI_PAL;
        break;
    case VI_EURGB60:
    case VI_MPAL:
        fmt = CurrTvMode;
        break;
    }

    OSRestoreInterrupts(interrupt);
    return fmt;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * real address/size independently confirmed via disasm (0x800DD7BC/0x21C,
 * immediately after VIGetTvFormat above) before this body was ported;
 * __VIGetCurrentPosition below is this function's one real caller. 99.92%
 * fuzzy (objdiff-cli confirmed, only 3/135 instructions flagged): same
 * addressing-split residual class as VIGetNextField above - retail's first
 * `HorVer.nonInter` read materializes `HorVer+0xf0` as its own relocation
 * then a +0x24 load offset, this file's direct access folds the same final
 * address (HorVer+0x114) into one `HorVer@ha/@l` + 0x114 load. Tried
 * hoisting a local `VIPositionInfo* p = &HorVer;` to the top (same
 * technique that fixed VISetNextFrameBuffer's own real register-order gap
 * above) and rewriting all 3 `HorVer.nonInter` reads through it - MWCC
 * folds the split back to +0x114 either way here (no intervening call
 * forces the address to survive in a saved register the way
 * VISetNextFrameBuffer's OSDisableInterrupts() call does), so this exact
 * retail split isn't reachable via source restructuring alone. Same final
 * semantic address both sides - not a logic gap. */
void __VIDisplayPositionToXY(u32 hcount, u32 vcount, s16* x, s16* y) {
    u32 halfLine = ((vcount - 1) << 1) + ((hcount - 1) / CurrTiming->hlw);

    if (HorVer.nonInter == VI_INTERLACE) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
            }
        } else {
            halfLine -= CurrTiming->nhlines;

            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = (s16) (((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1) + 1);
            }
        }
    } else if (HorVer.nonInter == VI_NON_INTERLACE) {
        if (halfLine >= CurrTiming->nhlines) {
            halfLine -= CurrTiming->nhlines;
        }

        if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
            *y = -1;
        } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
            *y = -1;
        } else {
            *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
        }
    } else if (HorVer.nonInter == VI_PROGRESSIVE) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = (s16) (halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd);
            }
        } else {
            halfLine -= CurrTiming->nhlines;

            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1);
            }
        }
    }

    *x = (s16) (hcount - 1);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * GetCurrentDisplayPosition is confirmed inlined here (not a real call) via
 * disasm: this function reads __VIRegs[VI_VERT_COUNT]/[VI_HORIZ_COUNT]
 * directly with the same stable-read retry loop as pikmin2's real
 * GetCurrentDisplayPosition body above, rather than calling it.
 *
 * 2026-09-04: retail materializes the loop's final hcount/vcount values
 * into 2 explicit `mr`s right before the __VIDisplayPositionToXY call
 * (not a fresh recompute) - adding named `finalH`/`finalV` locals
 * assigned right after the loop, passed to the call instead of
 * hcount/vcount directly, matches this and also fixes a real 2-
 * instruction length gap (was 18/24 raw diffs incl. a length mismatch,
 * now 8/24, same length as retail). Remaining gap is a pure r8/r9
 * register-number swap - tried both declaration orders for the new
 * locals and both statement orders for their assignment, no further
 * effect; ran the permuter (~4200 iterations, base score 295) with only
 * a marginal improvement, not chased further. */
void __VIGetCurrentPosition(s16* x, s16* y) {
    u32 hcount, vcount0, vcount;
    u32 finalH, finalV;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);

    finalH = hcount;
    finalV = vcount;
    __VIDisplayPositionToXY(finalH, finalV, x, y);
}
