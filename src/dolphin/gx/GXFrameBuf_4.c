#include <dolphin/types.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EC648
 * @note Size: 0x144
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
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopySrc. Own file
 * since not contiguous with GXFrameBuf.c/_2.c/_3.c's claims.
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
 *
 * Not a GXInit.c dependency, but confirmed real identity via exact-size
 * match against pikmin2's GXSetTexCopySrc (also 0x7C, right after
 * GXSetDispCopySrc in pikmin2's own source order too) - landed as a bonus
 * while in this file. Contiguous with GXSetDispCopySrc above.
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
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopyDst. Contiguous
 * with GXSetTexCopySrc above.
 */
void GXSetDispCopyDst(u16 width, u16 height) {
    u16 stride = width * 2;
    __GXData->cpDispStride = 0;
    GX_SET_REG(__GXData->cpDispStride, stride >> 5, 22, 31);
    GX_SET_REG(__GXData->cpDispStride, 0x4D, 0, 7);
}
