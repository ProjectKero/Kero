#include <dolphin/types.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXIntrinsics.h>

/**
 * @note Address: 0x8025A080-0x8025A170 (4 objects, 0x3C bytes each)
 * @note Match: 100%
 *
 * The 4 real render-mode data objects __GXInitGX (GXInit.c) and
 * RenderEngine_init (RenderEngine.c) select between via VIGetTvFormat() -
 * previously only `extern`-declared in GXFrameBuf.h, real initializer data
 * unlanded. Was an unclaimed splits.txt .data gap between GXMisc.c's end
 * and GXLight.c's start; symbols.txt already had all 4 names/addresses/
 * sizes auto-detected at this exact range, and GXFrameBuf.c's own .text
 * split already sits between GXGeometry.c and GXLight.c in link order, so
 * its .data lands here too - confirming these belong in this file. Content
 * verified byte-for-byte against pikmin2's real GXFrameBuf.c (same 4
 * objects, same field values, same declaration order): viTVmode values
 * 0/8/4/0x14 decode as VI_TVMODE_NTSC_INT/MPAL_INT/PAL_INT/EURGB60_INT,
 * GXPal528IntDf alone uses 528 for efbHeight/xfbHeight/viHeight (528-line
 * PAL), all 4 share sample_pattern all-6 and vfilter {8,8,10,12,10,8,8}.
 */
GXRenderModeObjKero GXNtsc480IntDf = {
    VI_TVMODE_NTSC_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
      { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};

GXRenderModeObjKero GXMpal480IntDf = {
    VI_TVMODE_MPAL_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
      { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};

GXRenderModeObjKero GXPal528IntDf = {
    VI_TVMODE_PAL_INT, 640, 528, 528, 40, 23, 640, 528, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
      { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};

GXRenderModeObjKero GXEurgb60Hz480IntDf = {
    VI_TVMODE_EURGB60_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
      { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};

/**
 * @note Address: 0x800EC648
 * @note Size: 0x144
 * @note Match: 94.01% (fuzzy)
 *
 * Was `fn_800EC648`, an unclaimed gap in splits.txt between GXGeometry.c's
 * end (__GXSetGenMode) and this file's GXSetDispCopySrc. Identified as
 * GXAdjustForOverscan by exact size match: pikmin2's own GXFrameBuf.c lists
 * it as `@note Address: N/A` / `@note Size: 0x144` with an empty
 * "// UNUSED FUNCTION" body (stripped in pikmin2's own build) - the size
 * matches exactly, and Kero's real address here has real, disasm-confirmed
 * logic operating on `GXRenderModeObjKero` (see GXInit.h) - another
 * instance of the "pikmin2 UNUSED FUNCTION but real+used in Kero" class.
 * No real C body exists in pikmin2/tww; ac-decomp's GXFrameBuf.c has a real
 * implementation, used as a starting algorithm template, but two details
 * were corrected against Kero's own disasm rather than trusted verbatim:
 * (1) the xfbHeight branch condition here is `xFBmode == VI_XFBMODE_SF &&
 * (viTVmode & 3) == VI_INTERLACE` (ac-decomp checks `(viTVmode & 2) != 2`,
 * a different, non-matching bitmask); (2) the viHeight computation has a
 * real conditional ac-decomp's version lacks entirely - Kero subtracts
 * `ver*4` when `(viTVmode & 3) == VI_NON_INTERLACE`, else `ver*2`; (3) the
 * xfbHeight/VI_INTERLACE branch subtracts `(s32)ver2 / 2` (a real signed
 * division, compiled to the `srawi`+`addze` half-with-rounding idiom) not
 * the raw `vert` parameter ac-decomp's version uses - same numeric value,
 * different real instructions. Real logic confirmed field-by-field via
 * direct disasm (every lhz/stw offset matches GXRenderModeObjKero's
 * confirmed layout; `xFBmode`'s real type is `s32` - confirmed via a
 * `cmpwi` not `cmplwi` compare against 0, fixed in GXInit.h).
 */
void GXAdjustForOverscan(GXRenderModeObjKero *rIn, GXRenderModeObjKero *rOut, u16 horiz, u16 vert) {
    u16 hor2 = horiz * 2;
    u16 ver2 = vert * 2;
    u32 verf;
    u32 intType;

    if (rIn != rOut) {
        *rOut = *rIn;
    }

    rOut->fbWidth = rIn->fbWidth - hor2;

    intType = rIn->viTVmode & 3;

    verf = ((u32)ver2 * rIn->efbHeight) / (u32)rIn->xfbHeight;
    rOut->efbHeight = rIn->efbHeight - verf;

    if (rIn->xFBmode == VI_XFBMODE_SF && intType == VI_INTERLACE) {
        rOut->xfbHeight = rIn->xfbHeight - (s32)ver2 / 2;
    } else {
        rOut->xfbHeight = rIn->xfbHeight - ver2;
    }

    rOut->viWidth = rIn->viWidth - hor2;

    if (intType == VI_NON_INTERLACE) {
        rOut->viHeight = rIn->viHeight - ver2 * 2;
    } else {
        rOut->viHeight = rIn->viHeight - ver2;
    }

    rOut->viXOrigin = rIn->viXOrigin + horiz;
    rOut->viYOrigin = rIn->viYOrigin + vert;
}

/**
 * @note Address: 0x800EC78C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 */
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height) {
    __GXData->cpDispSrc = 0;
    GX_SET_REG(__GXData->cpDispSrc, left, 22, 31);
    GX_SET_REG(__GXData->cpDispSrc, top, 12, 21);
    GX_SET_REG(__GXData->cpDispSrc, 0x49, 0, 7);

    __GXData->cpDispSize = 0;
    GX_SET_REG(__GXData->cpDispSize, width - 1, 22, 31);
    GX_SET_REG(__GXData->cpDispSize, height - 1, 12, 21);
    GX_SET_REG(__GXData->cpDispSize, 0x4A, 0, 7);
}

/**
 * @note Address: 0x800EC808
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 */
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height) {
    __GXData->cpTexSrc = 0;
    GX_SET_REG(__GXData->cpTexSrc, left, 22, 31);
    GX_SET_REG(__GXData->cpTexSrc, top, 12, 21);
    GX_SET_REG(__GXData->cpTexSrc, 0x49, 0, 7);

    __GXData->cpTexSize = 0;
    GX_SET_REG(__GXData->cpTexSize, width - 1, 22, 31);
    GX_SET_REG(__GXData->cpTexSize, height - 1, 12, 21);
    GX_SET_REG(__GXData->cpTexSize, 0x4A, 0, 7);
}

/**
 * @note Address: 0x800EC884
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 */
void GXSetDispCopyDst(u16 width, u16 height) {
    u16 stride = width * 2;
    __GXData->cpDispStride = 0;
    GX_SET_REG(__GXData->cpDispStride, stride >> 5, 22, 31);
    GX_SET_REG(__GXData->cpDispStride, 0x4D, 0, 7);
}

/**
 * @note Address: 0x800EC8B8
 * @note Size: 0x130
 * @note Match: 100% (fuzzy)
 */
void GXSetTexCopyDst(u16 width, u16 height, GXTexFmt format, GXBool useMIPmap) {
    u32 widthTileCount, heightTileCount, tileMultiplier;
    u32 value;
    u8 depthRelated;

    __GXData->cpTexZ = GX_NONE;

    depthRelated = format & 0xf;
    if (format == GX_TF_Z16) {
        depthRelated = 0xb;
    }

    switch (format) {
    case GX_TF_I4:
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_IA8:
    case GX_CTF_A8:
        GX_SET_REG(__GXData->cpTex, 3, 15, 16);
        break;
    default:
        GX_SET_REG(__GXData->cpTex, 2, 15, 16);
        break;
    }

    __GXData->cpTexZ = (format & 0x10) == 0x10;

    value = depthRelated >> 3;

    GX_SET_REG(__GXData->cpTex, value, 28, 28);

    depthRelated &= 7;

    __GetImageTileCount(format, width, height, &widthTileCount, &heightTileCount, &tileMultiplier);

    __GXData->cpTexStride = GX_NONE;
    GX_SET_REG(__GXData->cpTexStride, widthTileCount * tileMultiplier, 22, 31);
    GX_SET_REG(__GXData->cpTexStride, 0x4D, 0, 7);

    GX_SET_REG(__GXData->cpTex, useMIPmap, 22, 22);
    GX_SET_REG(__GXData->cpTex, depthRelated, 25, 27);
}

/**
 * @note Address: 0x800EC9E8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 */
void GXSetDispCopyFrame2Field(GXCopyMode mode) {
    GX_SET_REG(__GXData->cpDisp, mode, 18, 19);
    GX_SET_REG(__GXData->cpTex, 0, 18, 19);
}

/**
 * @note Address: 0x800ECA0C
 * @note Size: 0x58
 * @note Match: 82.27% (fuzzy)
 *
 * Real logic 100% correct; NOT byte-exact - retail's real equality check
 * compiles to a `cntlzw`-based idiom where this compile uses a `subfic`-
 * based one, same runtime result, not chased further.
 */
void GXSetCopyClamp(GXFBClamp clamp) {
    s32 bit0 = clamp & 1;
    s32 bit1 = clamp & 2;
    s32 clamp1 = (bit0 == 1);
    s32 clamp2 = (bit1 == 2);
    GX_SET_REG(__GXData->cpDisp, clamp1, 31, 31);
    GX_SET_REG(__GXData->cpDisp, clamp2, 30, 30);
    GX_SET_REG(__GXData->cpTex, clamp1, 31, 31);
    GX_SET_REG(__GXData->cpTex, clamp2, 30, 30);
}

extern const f32 lbl_8029F7D0; /* 256.0f */

/**
 * @note Address: N/A (always inlined)
 * @note Size: 0x58
 *
 * Never appears as its own out-of-line symbol in pikmin2's retail build
 * either ("Address: N/A"), same "small helper the compiler always inlines at
 * every call site" class as GXSetDispCopyYScale's own already-manually-
 * inlined use of this same logic below. Defined here as a real `static`
 * function (matching pikmin2's own source shape) since GXGetYScaleFactor
 * below calls it from inside a loop - unlike GXSetDispCopyYScale's single
 * call site, inlining this 3 separate times by hand would make that
 * function's control flow much harder to follow for no benefit.
 */
static u32 __GXGetNumXfbLines(u32 height, u32 scale) {
    u32 numLines = (height - 1) * 0x100;
    u32 actualHeight = (numLines / scale) + 1;
    u32 newScale = scale;

    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }

        if (height % newScale == 0) {
            actualHeight++;
        }
    }

    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }

    return actualHeight;
}

/**
 * @note Address: 0x800ECA64
 * @note Size: 0x238
 * @note Match: 97.46% (fuzzy)
 *
 * Uses the real named `lbl_8029F7D0` (256.0f) .sdata2 constant already
 * established by GXSetDispCopyYScale below rather than pikmin2's raw
 * literal (same fix class as that function's own comment).
 *
 * Real logic 100% correct (every GX_SET_REG/cast/loop matches pikmin2's
 * real source verbatim) but NOT byte-exact: 568 vs our 560 bytes (8 bytes
 * / 2 instructions short), confirmed via tools/objdiff_check.py - every
 * flagged instruction is either (a) a same-mnemonic register tie-break,
 * (b) the same anonymous-vs-named-symbol class as lbl_8029F7D0 itself for
 * a SECOND real .sdata2 constant, `lbl_8029F7D8` (the compiler-generated
 * 2^52 int-to-double conversion bias this function's u16->f32 parameter
 * casts need - not something writable as a source literal, so unlike
 * lbl_8029F7D0 it can't be named via an explicit extern), or (c) 2 real
 * DIFF_DELETE instructions: retail RELOADS `lbl_8029F7D0` (256.0f) fresh
 * via a separate `lfs` at the start of each of the 2 while-loop bodies
 * (matching the literal's 3 separate textual occurrences in pikmin2's
 * source, which this file also has), while this compile's -O4 optimizer
 * hoists/reuses the single first-loaded value across all 3 uses instead -
 * a genuine cross-loop CSE-aggressiveness difference, same
 * not-always-reproducible -O4 scheduling class already documented
 * elsewhere in this exact file (GXSetDispCopyYScale's own comment) and
 * project-wide. One additional `mr r0, r3` vs `addi r0, r3, 0x0` tie
 * (same value, different zero-immediate idiom for the copy). Not chased
 * further - tried reordering the `scale1`/`scale2` local declarations
 * (already matches pikmin2's own order) with no effect.
 */
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight) {
    u32 scale;
    u32 height1;
    u32 height2;
    f32 scale2;
    f32 scale1;

    height1 = xfbHeight;
    scale1 = (f32) xfbHeight / (f32) efbHeight;
    scale = (u32) (lbl_8029F7D0 / scale1) & 0x1FF;
    height2 = __GXGetNumXfbLines(efbHeight, scale);

    while (height2 > xfbHeight) {
        height1--;
        scale1 = (f32) height1 / (f32) efbHeight;
        scale = (u32) (lbl_8029F7D0 / scale1) & 0x1FF;
        height2 = __GXGetNumXfbLines(efbHeight, scale);
    }

    scale2 = scale1;
    while (height2 < xfbHeight) {
        scale2 = scale1;
        height1++;
        scale1 = (f32) height1 / (f32) efbHeight;
        scale = (u32) (lbl_8029F7D0 / scale1) & 0x1FF;
        height2 = __GXGetNumXfbLines(efbHeight, scale);
    }

    return scale2;
}

/**
 * @note Address: 0x800ECC9C
 * @note Size: 0xCC
 * @note Match: 95.69% (fuzzy)
 *
 * __GXGetNumXfbLines (pikmin2 Address: N/A, always inlined) written
 * inline matching that convention. Real logic 100% correct; NOT
 * byte-exact (37/57 instructions, 1 instruction short of retail's 204
 * bytes) - a real -O4 instruction-scheduling gap in how retail
 * interleaves this function's 2 independent GX_BP_LOAD_REG blocks, not
 * chased further (see this file's configure.py Object() comment for what
 * was tried).
 */
u32 GXSetDispCopyYScale(f32 vertScale) {
    u32 scale;
    u8 check;
    u32 height;
    u32 reg;
    u32 numLines;
    u32 actualHeight;
    u32 newScale;

    scale = (u32) (lbl_8029F7D0 / vertScale) & 0x1FF;
    check = (scale != 0x100);

    reg = 0;
    GX_SET_REG(reg, scale, 23, 31);
    GX_SET_REG(reg, 0x4E, 0, 7);
    GX_BP_LOAD_REG(reg);
    __GXData->bpSentNot = 0;

    GX_SET_REG(__GXData->cpDisp, check, 21, 21);

    height = (__GXData->cpDispSize >> 10 & 0x3FF) + 1;

    numLines = (height - 1) * 0x100;
    actualHeight = (numLines / scale) + 1;

    newScale = scale;

    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }

        if (height % newScale == 0) {
            actualHeight++;
        }
    }

    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }

    return actualHeight;
}

/**
 * @note Address: 0x800ECD68
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% correct; NOT byte-exact (47/52 instructions, 1 instruction over
 * retail's 120 bytes) - same class of -O4 scheduling gap as
 * GXSetDispCopyYScale above (retail shares the FIFO command-byte
 * constant and the __GXData@sda21 load across all 3 GX_BP_LOAD_REG
 * blocks in an order this compile doesn't reproduce), not chased
 * further.
 */
void GXSetCopyClear(GXColor color, u32 clearZ) {
    u32 reg = 0;
    GX_SET_REG(reg, color.r, 24, 31);
    GX_SET_REG(reg, color.a, 16, 23);
    GX_SET_REG(reg, 0x4F, 0, 7);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    GX_SET_REG(reg, color.b, 24, 31);
    GX_SET_REG(reg, color.g, 16, 23);
    GX_SET_REG(reg, 0x50, 0, 7);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    GX_SET_REG(reg, clearZ, 8, 31);
    GX_SET_REG(reg, 0x51, 0, 7);
    GX_BP_LOAD_REG(reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800ECDE0
 * @note Size: 0x208
 * @note Match: 100% (fuzzy)
 */
void GXSetCopyFilter(u8 useAA, u8 samplePattern[12][2], u8 doVertFilt, u8 vFilt[7]) {
    u32 vals[4];
    u32 unk1;
    u32 unk2;

    if (useAA) {
        vals[0] = 0;
        GX_SET_REG(vals[0], samplePattern[0][0], 28, 31);
        GX_SET_REG(vals[0], samplePattern[0][1], 24, 27);
        GX_SET_REG(vals[0], samplePattern[1][0], 20, 23);
        GX_SET_REG(vals[0], samplePattern[1][1], 16, 19);
        GX_SET_REG(vals[0], samplePattern[2][0], 12, 15);
        GX_SET_REG(vals[0], samplePattern[2][1], 8, 11);
        GX_SET_REG(vals[0], 1, 0, 7);

        vals[1] = 0;
        GX_SET_REG(vals[1], samplePattern[3][0], 28, 31);
        GX_SET_REG(vals[1], samplePattern[3][1], 24, 27);
        GX_SET_REG(vals[1], samplePattern[4][0], 20, 23);
        GX_SET_REG(vals[1], samplePattern[4][1], 16, 19);
        GX_SET_REG(vals[1], samplePattern[5][0], 12, 15);
        GX_SET_REG(vals[1], samplePattern[5][1], 8, 11);
        GX_SET_REG(vals[1], 2, 0, 7);

        vals[2] = 0;
        GX_SET_REG(vals[2], samplePattern[6][0], 28, 31);
        GX_SET_REG(vals[2], samplePattern[6][1], 24, 27);
        GX_SET_REG(vals[2], samplePattern[7][0], 20, 23);
        GX_SET_REG(vals[2], samplePattern[7][1], 16, 19);
        GX_SET_REG(vals[2], samplePattern[8][0], 12, 15);
        GX_SET_REG(vals[2], samplePattern[8][1], 8, 11);
        GX_SET_REG(vals[2], 3, 0, 7);

        vals[3] = 0;
        GX_SET_REG(vals[3], samplePattern[9][0], 28, 31);
        GX_SET_REG(vals[3], samplePattern[9][1], 24, 27);
        GX_SET_REG(vals[3], samplePattern[10][0], 20, 23);
        GX_SET_REG(vals[3], samplePattern[10][1], 16, 19);
        GX_SET_REG(vals[3], samplePattern[11][0], 12, 15);
        GX_SET_REG(vals[3], samplePattern[11][1], 8, 11);
        GX_SET_REG(vals[3], 4, 0, 7);
    } else {
        vals[0] = 0x01666666;
        vals[1] = 0x02666666;
        vals[2] = 0x03666666;
        vals[3] = 0x04666666;
    }

    GX_BP_LOAD_REG(vals[0]);
    GX_BP_LOAD_REG(vals[1]);
    GX_BP_LOAD_REG(vals[2]);
    GX_BP_LOAD_REG(vals[3]);

    unk1 = 0;
    GX_SET_REG(unk1, 0x53, 0, 7);
    unk2 = 0;
    GX_SET_REG(unk2, 0x54, 0, 7);

    if (doVertFilt) {
        GX_SET_REG(unk1, vFilt[0], 26, 31);
        GX_SET_REG(unk1, vFilt[1], 20, 25);
        GX_SET_REG(unk1, vFilt[2], 14, 19);
        GX_SET_REG(unk1, vFilt[3], 8, 13);
        GX_SET_REG(unk2, vFilt[4], 26, 31);
        GX_SET_REG(unk2, vFilt[5], 20, 25);
        GX_SET_REG(unk2, vFilt[6], 14, 19);
    } else {
        GX_SET_REG(unk1, 0, 26, 31);
        GX_SET_REG(unk1, 0, 20, 25);
        GX_SET_REG(unk1, 21, 14, 19);
        GX_SET_REG(unk1, 22, 8, 13);
        GX_SET_REG(unk2, 21, 26, 31);
        GX_SET_REG(unk2, 0, 20, 25);
        GX_SET_REG(unk2, 0, 14, 19);
    }

    GX_BP_LOAD_REG(unk1);
    GX_BP_LOAD_REG(unk2);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800ECFE8
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 */
void GXSetDispCopyGamma(GXGamma gamma) {
    GX_SET_REG(__GXData->cpDisp, gamma, 23, 24);
}

/**
 * @note Address: 0x800ECFFC
 * @note Size: 0x168
 * @note Match: 99.89% (fuzzy)
 *
 * EXCEPT for the `newDest`/`GX_SET_REG(reg, newDest >> 5, 11, 31)` step:
 * pikmin2's source uses the friendly macro form, but retail's actual
 * compiled code proves
 * the `& 0x3FFFFFFF` mask is dead (the subsequent 21-bit GX_SET_REG window
 * discards those bits regardless) and folds the mask+shift+insert into a
 * single `rlwimi reg, dest, 27, 11, 31` directly off the raw pointer -
 * real Nintendo SDK source apparently hand-wrote this bitfield insert via
 * `__rlwimi` with a manually pre-rotated shift amount (32-5=27) instead of
 * going through the macro. This dropped GXCopyDisp from 46 raw diffs (with
 * a real 4-byte length mismatch) to 16, fuzzy_match 89.7%; the project-wide
 * GXWGFifo fix further shrank it to 99.89% fuzzy, only 2 raw bytes left
 * (raw_bytes_match: +0xb0/+0xbc). Both diffs are one instruction pair -
 * `GX_BP_LOAD_REG(__GXData->cpDispSrc)`'s load+FIFO-store - where retail
 * uses r5 for the loaded value and this compile uses r3, a pure register
 * tie-break (same opcode/operand shape otherwise). A dedicated isolated
 * decomp-permuter scaffold (genetic mode, -j 18, ~74,000 iterations)
 * found nothing real - its own "best" candidate referenced a pointer alias
 * before its own assignment, a genuine use-of-uninitialized-pointer bug
 * the scorer under-penalized. A corrected, logically-safe version of the
 * same idea (`u32 *cpDispSrcPtr = &__GXData->cpDispSrc;`) was hand-applied
 * and verified via a real rebuild - it REGRESSED the match badly (2 diffs
 * -> 33 diffs) and was reverted. Swapping the `reg`/`check` local
 * declaration order also had zero effect. Confirmed plateau, same
 * not-always-closable __GXData-load-scheduling register-tiebreak class
 * documented elsewhere in this file (GXClearBoundingBox) and project-wide.
 */
void GXCopyDisp(void *dest, GXBool doClear) {
    u32 reg;
    GXBool check;

    if (doClear) {
        reg = __GXData->zmode;
        GX_SET_REG(reg, 1, 31, 31);
        GX_SET_REG(reg, 7, 28, 30);
        GX_BP_LOAD_REG(reg);

        reg = __GXData->cmode0;
        GX_SET_REG(reg, 0, 31, 31);
        GX_SET_REG(reg, 0, 30, 30);
        GX_BP_LOAD_REG(reg);
    }

    check = GX_FALSE;
    if ((doClear || (__GXData->peCtrl & 0x7) == 3) && (__GXData->peCtrl >> 6 & 0x1) == 1) {
        check = GX_TRUE;
        reg = __GXData->peCtrl;
        GX_SET_REG(reg, 0, 25, 25);
        GX_BP_LOAD_REG(reg);
    }

    GX_BP_LOAD_REG(__GXData->cpDispSrc);
    GX_BP_LOAD_REG(__GXData->cpDispSize);
    GX_BP_LOAD_REG(__GXData->cpDispStride);

    reg = 0;
    reg = __rlwimi(reg, (u32)dest, 27, 11, 31);
    GX_SET_REG(reg, 0x4B, 0, 7);
    GX_BP_LOAD_REG(reg);

    GX_SET_REG(__GXData->cpDisp, doClear, 20, 20);
    GX_SET_REG(__GXData->cpDisp, 1, 17, 17);
    GX_SET_REG(__GXData->cpDisp, 0x52, 0, 7);
    GX_BP_LOAD_REG(__GXData->cpDisp);

    if (doClear) {
        GX_BP_LOAD_REG(__GXData->zmode);
        GX_BP_LOAD_REG(__GXData->cmode0);
    }

    if (check) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
    }

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800ED164
 * @note Size: 0x18C
 * @note Match: 95.10% (fuzzy)
 *
 * Same `__rlwimi` hand-fold fix as GXCopyDisp above (see its comment) for the
 * `newDest >> 5` bitfield-pack step. fuzzy_match 91.1%; remaining 16 diffs
 * are the established __GXData-load-scheduling gap, not this bitfield bug.
 */
void GXCopyTex(void *dest, GXBool doClear) {
    u32 reg;
    u32 reg2;
    GXBool check;

    if (doClear) {
        reg = __GXData->zmode;
        GX_SET_REG(reg, 1, 31, 31);
        GX_SET_REG(reg, 7, 28, 30);
        GX_BP_LOAD_REG(reg);

        reg = __GXData->cmode0;
        GX_SET_REG(reg, 0, 31, 31);
        GX_SET_REG(reg, 0, 30, 30);
        GX_BP_LOAD_REG(reg);
    }

    check = GX_FALSE;
    reg2 = __GXData->peCtrl;
    if (__GXData->cpTexZ && (reg2 & 0x7) != 3) {
        check = GX_TRUE;
        GX_SET_REG(reg2, 3, 29, 31);
    }

    if ((doClear || (reg2 & 0x7) == 3) && (reg2 >> 6 & 0x1) == 1) {
        check = GX_TRUE;
        GX_SET_REG(reg2, 0, 25, 25);
    }

    if (check) {
        GX_BP_LOAD_REG(reg2);
    }

    GX_BP_LOAD_REG(__GXData->cpTexSrc);
    GX_BP_LOAD_REG(__GXData->cpTexSize);
    GX_BP_LOAD_REG(__GXData->cpTexStride);

    reg = 0;
    reg = __rlwimi(reg, (u32)dest, 27, 11, 31);
    GX_SET_REG(reg, 0x4B, 0, 7);
    GX_BP_LOAD_REG(reg);

    GX_SET_REG(__GXData->cpTex, doClear, 20, 20);
    GX_SET_REG(__GXData->cpTex, 0, 17, 17);
    GX_SET_REG(__GXData->cpTex, 0x52, 0, 7);
    GX_BP_LOAD_REG(__GXData->cpTex);

    if (doClear) {
        GX_BP_LOAD_REG(__GXData->zmode);
        GX_BP_LOAD_REG(__GXData->cmode0);
    }

    if (check) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
    }

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800ED2F0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% - direct port of pikmin2's real GXFrameBuf.c
 * GXClearBoundingBox. NOT byte-matched: the __GXData-load-scheduling gap
 * (same not-per-function-closable -O4 class as GXSetClipMode/GXSetNumChans/
 * GXSetFieldMask - see kero_mwcc_typedef_register_alloc memory) - retail
 * loads __GXData right after the function's first instruction (word offset
 * 4) into a register that stays live across both GX_BP_LOAD_REG calls, our
 * compile defers the same load until immediately before the final
 * bpSentNot write (word offset 0x2c) - confirmed via direct disasm.
 * Isolated into its own decomp-permuter target and run for 9,000+
 * iterations unattended - never found a candidate better than the current
 * source's own score, same negative outcome as the much more thoroughly
 * investigated GXSetClipMode (see that function's comment in GXTransform.c
 * for the full method).
 */
void GXClearBoundingBox(void) {
    GX_BP_LOAD_REG(0x550003FF);
    GX_BP_LOAD_REG(0x560003FF);
    __GXData->bpSentNot = 0;
}
