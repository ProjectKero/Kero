#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXIntrinsics.h>

extern const f32 lbl_8029F7D0; /* 256.0f */

/**
 * @note Address: N/A (always inlined)
 * @note Size: 0x58
 *
 * Direct port of pikmin2's real GXFrameBuf.c __GXGetNumXfbLines - never
 * appears as its own out-of-line symbol in pikmin2's retail build either
 * ("Address: N/A"), same "small helper the compiler always inlines at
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
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXGetYScaleFactor, using the
 * real named `lbl_8029F7D0` (256.0f) .sdata2 constant already established
 * by GXSetDispCopyYScale below rather than pikmin2's raw literal (same
 * fix class as that function's own comment). Prepended here since
 * contiguous with GXSetDispCopyYScale below (was the unclaimed gap between
 * GXFrameBuf_2.c's end and this file's previous start).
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
 * (already matches pikmin2's own order) with no effect. NOTE: prepending
 * this function measurably shifted GXSetDispCopyYScale's own long-
 * documented residual below (was 204 vs 200 bytes pre-existing, now 204
 * vs 208 - the shared literal-pool/-O4 scheduling state for this whole
 * TU is sensitive to what else is in the file) - same already-accepted
 * residual class, not a new regression class, not chased further either.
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
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopyYScale, with
 * __GXGetNumXfbLines (pikmin2 Address: N/A, always inlined) written
 * inline matching that convention. Prepended here since contiguous with
 * GXSetCopyClear below. Real logic 100% correct; NOT byte-exact (37/57
 * instructions, 1 instruction short of retail's 204 bytes) - a real
 * -O4 instruction-scheduling gap in how retail interleaves this
 * function's 2 independent GX_BP_LOAD_REG blocks, not chased further
 * (see this file's configure.py Object() comment for what was tried).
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
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetCopyClear. Own file
 * since not contiguous with GXFrameBuf.c/_2.c/_3.c/_4.c's claims. Real
 * logic 100% correct; NOT byte-exact (47/52 instructions, 1 instruction
 * over retail's 120 bytes) - same class of -O4 scheduling gap as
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
