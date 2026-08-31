#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EEC9C
 * @note Size: 0x24
 *
 * Direct port of pikmin2's real GXBump.c GXSetNumIndStages. Own file since
 * not contiguous with GXBump.c's existing claim.
 */
void GXSetNumIndStages(u8 num) {
    GX_SET_REG(__GXData->genMode, num, 13, 15);
    __GXData->dirtyState |= 0x6;
}
