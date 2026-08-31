#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EC4E4
 * @note Size: 0x40
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetLineWidth. Prepended
 * here since contiguous with GXSetPointSize below.
 */
void GXSetLineWidth(u8 width, s32 offsets) {
    GX_SET_REG(__GXData->lpSize, width, 24, 31);
    GX_SET_REG(__GXData->lpSize, offsets, 13, 15);

    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC524
 * @note Size: 0x40
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetPointSize. Contiguous
 * with GXSetLineWidth above.
 */
void GXSetPointSize(u8 size, s32 offsets) {
    GX_SET_REG(__GXData->lpSize, size, 16, 23);
    GX_SET_REG(__GXData->lpSize, offsets, 10, 12);

    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC564
 * @note Size: 0x48
 *
 * Direct port of pikmin2's real GXGeometry.c GXEnableTexOffsets.
 * Contiguous with GXSetPointSize above.
 */
void GXEnableTexOffsets(s32 coord, u8 line, u8 point) {
    GX_SET_REG(__GXData->suTs0[coord], line, 13, 13);
    GX_SET_REG(__GXData->suTs0[coord], point, 12, 12);

    GX_BP_LOAD_REG(__GXData->suTs0[coord]);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC5AC
 * @note Size: 0x44
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetCullMode (front/back
 * swapped, matching pikmin2's own real body exactly). Prepended here since
 * contiguous with this file's existing __GXSetGenMode claim.
 */
void GXSetCullMode(s32 mode) {
    switch (mode) {
    case 1: /* GX_CULL_FRONT */
        mode = 2; /* GX_CULL_BACK */
        break;
    case 2: /* GX_CULL_BACK */
        mode = 1; /* GX_CULL_FRONT */
        break;
    }

    GX_SET_REG(__GXData->genMode, mode, 16, 17);
    __GXData->dirtyState |= 4;
}

/**
 * @note Address: 0x800EC5F0
 * @note Size: 0x34
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetCoPlanar. Contiguous
 * with GXSetCullMode above.
 */
void GXSetCoPlanar(u8 enable) {
    GX_SET_REG(__GXData->genMode, enable, 12, 12);
    GX_BP_LOAD_REG(0xFE080000);
    GX_BP_LOAD_REG(__GXData->genMode);
}

void __GXSetGenMode(void) {
    GXData *p = __GXData;
    GX_BP_LOAD_REG(p->genMode);
    p->bpSentNot = GX_FALSE;
}
