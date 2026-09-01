#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>

/**
 * @note Address: 0x800ED2F0
 * @note Size: 0x38
 *
 * Real logic 100% - direct port of pikmin2's real GXFrameBuf.c
 * GXClearBoundingBox. NOT byte-matched: the __GXData-load-scheduling gap
 * (same not-per-function-closable -O4 class as GXSetClipMode/GXSetNumChans/
 * GXSetFieldMask - see kero_mwcc_typedef_register_alloc memory) - retail
 * defers the __GXData load until the final bpSentNot write, ours hoists it
 * to the top since __GXData is used later in the function. Own file since
 * it isn't address-contiguous with GXFrameBuf.c's GXSetDispCopyGamma claim
 * or GXFrameBuf_2.c's cluster.
 */
void GXClearBoundingBox(void) {
    GX_BP_LOAD_REG(0x550003FF);
    GX_BP_LOAD_REG(0x560003FF);
    __GXData->bpSentNot = 0;
}
