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
 * loads __GXData right after the function's first instruction (word offset
 * 4) into a register that stays live across both GX_BP_LOAD_REG calls, our
 * compile defers the same load until immediately before the final
 * bpSentNot write (word offset 0x2c) - confirmed via direct disasm; an
 * earlier version of this comment had the direction backwards. Isolated
 * into its own decomp-permuter target and run for 9,000+ iterations
 * unattended (target.o assembled from the dtk asm dump so the permuter
 * scores against just this symbol) - never found a candidate better than
 * the current source's own score, same negative outcome as the much more
 * thoroughly investigated GXSetClipMode (see that function's comment in
 * GXTransform.c for the full method and the ~70 hand variants that were
 * also tried there and apply equally to this shape). Own file since it
 * isn't address-contiguous with GXFrameBuf.c's GXSetDispCopyGamma claim or
 * GXFrameBuf_2.c's cluster.
 */
void GXClearBoundingBox(void) {
    GX_BP_LOAD_REG(0x550003FF);
    GX_BP_LOAD_REG(0x560003FF);
    __GXData->bpSentNot = 0;
}
