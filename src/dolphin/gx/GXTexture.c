#include <dolphin/types.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXInit.h>

extern void __GXFlushTextureState(void);

void GXInitTlutRegion(GXTlutRegion *region, u32 memAddr, GXTlutSize tlutSize) {
    GXTlutRegionPriv *internal = (GXTlutRegionPriv *)region;

    internal->unk0 = 0;
    GX_SET_REG(internal->unk0, (memAddr - 0x80000) >> 9, 22, 31);
    GX_SET_REG(internal->unk0, tlutSize, 11, 21);
    GX_SET_REG(internal->unk0, 0x65, 0, 7);
}

/* not pikmin2-verbatim in one respect: the reference decomp's `switch
 * (sizeEven)` has no case for GX_TEXCACHE_NONE(3) and no default - real
 * Kero disasm confirms retail's own compiled code has the exact same gap
 * (falls through with `reg` unset when sizeEven==3), so this is ported
 * as-is, not "fixed" with an extra case. */
void GXInitTexCacheRegion(GXTexRegion *region, GXBool is32bMIPmap, u32 memEven, GXTexCacheSize sizeEven, u32 memOdd, GXTexCacheSize sizeOdd) {
    GXTexRegionPriv *internal = (GXTexRegionPriv *)region;

    u32 reg;
    switch (sizeEven) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    }

    internal->unk0 = 0;

    GX_SET_REG(internal->unk0, memEven >> 5, 17, 31);
    GX_SET_REG(internal->unk0, reg, 14, 16);
    GX_SET_REG(internal->unk0, reg, 11, 13);
    GX_SET_REG(internal->unk0, 0, 10, 10);

    switch (sizeOdd) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    case 3:
        reg = 0;
        break;
    }

    internal->unk4 = 0;
    GX_SET_REG(internal->unk4, memOdd >> 5, 17, 31);
    GX_SET_REG(internal->unk4, reg, 14, 16);
    GX_SET_REG(internal->unk4, reg, 11, 13);

    internal->unkC = is32bMIPmap;
    internal->unkD = 1;
}

/**
 * GXInvalidateTexAll: direct port of pikmin2's real GXTexture.c body
 * (__GXFlushTextureState(); GX_BP_LOAD_REG(0x66001000);
 * GX_BP_LOAD_REG(0x66001100); __GXFlushTextureState();). Real address
 * 0x800EE2A8, size 0x48, contiguous with this file's existing claim.
 */
void GXInvalidateTexAll(void) {
    __GXFlushTextureState();
    GX_BP_LOAD_REG(0x66001000);
    GX_BP_LOAD_REG(0x66001100);
    __GXFlushTextureState();
}

/**
 * GXSetTexRegionCallback/GXSetTlutRegionCallback: confirmed via disasm of
 * the retail DOL (0x800EE2F0/0x800EE304, both size 0x14) - both return the
 * OLD callback value, not void (GXInit.c's original extern decls were
 * wrong). Real bodies just swap the GXData field and return the prior
 * value, matching pikmin2's GXTexture.c exactly.
 */
GXTexRegion* (*GXSetTexRegionCallback(GXTexRegion* (*func)(const GXTexObj*, s32)))(const GXTexObj*, s32) {
    GXTexRegion* (*oldFunc)(const GXTexObj*, s32) = __GXData->texRegionCallback;
    __GXData->texRegionCallback = func;
    return oldFunc;
}

GXTlutRegion* (*GXSetTlutRegionCallback(GXTlutRegion* (*func)(u32)))(u32) {
    GXTlutRegion* (*oldFunc)(u32) = __GXData->tlutRegionCallback;
    __GXData->tlutRegionCallback = func;
    return oldFunc;
}
