#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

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
