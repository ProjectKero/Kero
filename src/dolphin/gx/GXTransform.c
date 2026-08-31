#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EFEF4
 * @note Size: 0x78
 *
 * Direct port of pikmin2's real GXTransform.c GXSetScissor. Prepended here
 * since contiguous with GXSetScissorBoxOffset below.
 */
void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
    u32 y1, x1, y2, x2;

    y1 = top + 342;
    x1 = left + 342;

    GX_SET_REG(__GXData->suScis0, y1, 21, 31);
    GX_SET_REG(__GXData->suScis0, x1, 9, 19);

    y2 = y1 + height - 1;
    x2 = x1 + width - 1;

    GX_SET_REG(__GXData->suScis1, y2, 21, 31);
    GX_SET_REG(__GXData->suScis1, x2, 9, 19);

    GX_BP_LOAD_REG(__GXData->suScis0);
    GX_BP_LOAD_REG(__GXData->suScis1);
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFF6C
 * @note Size: 0x40
 *
 * Direct port of pikmin2's real GXTransform.c GXSetScissorBoxOffset.
 * Contiguous with GXSetScissor above.
 */
void GXSetScissorBoxOffset(s32 x, s32 y) {
    u32 cmd = 0;
    u32 x1;
    u32 y1;

    x1 = (u32) (x + 342) / 2;
    y1 = (u32) (y + 342) / 2;
    GX_SET_REG(cmd, x1, 22, 31);
    GX_SET_REG(cmd, y1, 12, 21);

    GX_SET_REG(cmd, 0x59, 0, 7);

    GX_BP_LOAD_REG(cmd);
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFFAC
 * @note Size: 0x28
 *
 * Real logic 100% verbatim - GX_XF_LOAD_REG(GX_XF_REG_CLIPDISABLE, mode);
 * __GXData->bpSentNot = GX_TRUE;, matching pikmin2's GXTransform.c exactly.
 * Remaining gap: retail loads the __GXData pointer early (right after the
 * FIFO command byte write) into a different register than this compile
 * chooses - same __GXData-load-scheduling -O4 class as GXBump.c's
 * __GXFlushTextureState/GXGeometry.c's __GXSetGenMode elsewhere in this
 * project. Tried an explicit `GXData *gx = __GXData;` local (made it
 * closer but not exact) and the permuter (~2500 iterations, best candidates
 * were degenerate/incorrect-looking mutations exploiting the scorer, not
 * real fixes) - not chased further. Landed as one of GXInit.c/__GXInitGX's
 * ~65 real-named-but-unimplemented dependencies.
 */
void GXSetClipMode(s32 mode) {
    GX_XF_LOAD_REG(0x1005, mode);
    __GXData->bpSentNot = 1;
}
