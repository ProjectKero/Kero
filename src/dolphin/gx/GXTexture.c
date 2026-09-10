#include <dolphin/types.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXBump.h>

/**
 * @note Address: 0x800EE128
 * @note Size: 0x54
 *
 * Confirmed real name/behavior via m2c against pikmin2's real GXTexture.c
 * GXLoadTexObj (exact 0x54-byte size match): looks up the texture's cache
 * region via the currently-installed texRegionCallback, then hands off to
 * GXLoadTexObjPreLoaded (GXTexture_3.c) to actually load it. Address-
 * contiguous with this file's own range immediately after (GXLoadTexObj
 * ends exactly where this file's existing GXInitTlutRegion claim begins,
 * 0x800EE128+0x54 == 0x800EE17C) - prepended here rather than a new
 * sibling, same pattern as dvd.c's own stateCoverClosed.
 */
void GXLoadTexObj(GXTexObj *obj, GXTexMapID map) {
    GXTexRegion *region = __GXData->texRegionCallback(obj, map);
    GXLoadTexObjPreLoaded(obj, region, map);
}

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
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback func) {
    GXTexRegionCallback oldFunc = __GXData->texRegionCallback;
    __GXData->texRegionCallback = func;
    return oldFunc;
}

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback func) {
    GXTlutRegionCallback oldFunc = __GXData->tlutRegionCallback;
    __GXData->tlutRegionCallback = func;
    return oldFunc;
}

void __SetSURegs(u32 texImgIndex, u32 setUpRegIndex) {
    u16 a1, a2;
    GXBool b, c;

    a1 = GX_GET_REG(__GXData->tImage0[texImgIndex], 22, 31);
    a2 = (__GXData->tImage0[texImgIndex] & (0x3ff << 10)) >> 10;

    GX_SET_REG(__GXData->suTs0[setUpRegIndex], a1, 16, 31);
    GX_SET_REG(__GXData->suTs1[setUpRegIndex], a2, 16, 31);

    b = GX_GET_REG(__GXData->tMode0[texImgIndex], 30, 31) == 1;
    c = GX_GET_REG(__GXData->tMode0[texImgIndex], 28, 29) == 1;

    GX_SET_REG(__GXData->suTs0[setUpRegIndex], b, 15, 15);
    GX_SET_REG(__GXData->suTs1[setUpRegIndex], c, 15, 15);

    GX_BP_LOAD_REG(__GXData->suTs0[setUpRegIndex]);
    GX_BP_LOAD_REG(__GXData->suTs1[setUpRegIndex]);

    __GXData->bpSentNot = GX_FALSE;
}

/* #pragma dont_inline on/reset is present around this in the reference
 * decomp - carried over since it has exactly one caller (__GXSetDirtyState)
 * in the same address neighborhood, the case -inline auto is most eager to
 * collapse (see kero_pikmin2_port_worklist's ErrorCode2Num lesson). */
#pragma dont_inline on
void __GXSetSUTexRegs(void) {
    u32 i;
    u32 b;
    u32 a;
    u32 c;
    u32 d;
    u32 stackFiller;

    if (__GXData->tcsManEnab != 0xff) {
        a = GX_GET_REG(__GXData->genMode, 18, 21) + 1;
        b = GX_GET_REG(__GXData->genMode, 13, 15);
        for (i = 0; i < b; i++) {
            switch (i) {
            case 0:
                c = GX_GET_REG(__GXData->iref, 29, 31);
                d = GX_GET_REG(__GXData->iref, 26, 28);
                break;
            case 1:
                c = GX_GET_REG(__GXData->iref, 23, 25);
                d = GX_GET_REG(__GXData->iref, 20, 22);
                break;
            case 2:
                c = GX_GET_REG(__GXData->iref, 17, 19);
                d = GX_GET_REG(__GXData->iref, 14, 16);
                break;
            case 3:
                c = GX_GET_REG(__GXData->iref, 11, 13);
                d = GX_GET_REG(__GXData->iref, 8, 10);
                break;
            }

            if (!(__GXData->tcsManEnab & (1 << d))) {
                __SetSURegs(c, d);
            }
        }

        for (i = 0; i < a; i++) {
            u32 *g = &__GXData->tref[i / 2];

            c = __GXData->texmapId[i] & ~0x100;

            if (i & 1) {
                d = GX_GET_REG(*g, 14, 16);
            } else {
                d = GX_GET_REG(*g, 26, 28);
            }

            if (c != 0xff && !(__GXData->tcsManEnab & (1 << d)) && __GXData->tevTcEnab & (1 << i)) {
                __SetSURegs(c, d);
            }
        }
    }
}
#pragma dont_inline reset

void __GXSetTmemConfig(u32 config) {
    switch (config) {
    case 2:
        GX_BP_LOAD_REG(0x8c0d8000);
        GX_BP_LOAD_REG(0x900dc000);

        GX_BP_LOAD_REG(0x8d0d8800);
        GX_BP_LOAD_REG(0x910dc800);

        GX_BP_LOAD_REG(0x8e0d9000);
        GX_BP_LOAD_REG(0x920dd000);

        GX_BP_LOAD_REG(0x8f0d9800);
        GX_BP_LOAD_REG(0x930dd800);

        GX_BP_LOAD_REG(0xac0da000);
        GX_BP_LOAD_REG(0xb00dc400);

        GX_BP_LOAD_REG(0xad0da800);
        GX_BP_LOAD_REG(0xb10dcc00);

        GX_BP_LOAD_REG(0xae0db000);
        GX_BP_LOAD_REG(0xb20dd400);

        GX_BP_LOAD_REG(0xaf0db800);
        GX_BP_LOAD_REG(0xb30ddc00);
        break;
    case 1:
        GX_BP_LOAD_REG(0x8c0d8000);
        GX_BP_LOAD_REG(0x900dc000);

        GX_BP_LOAD_REG(0x8d0d8800);
        GX_BP_LOAD_REG(0x910dc800);

        GX_BP_LOAD_REG(0x8e0d9000);
        GX_BP_LOAD_REG(0x920dd000);

        GX_BP_LOAD_REG(0x8f0d9800);
        GX_BP_LOAD_REG(0x930dd800);

        GX_BP_LOAD_REG(0xac0da000);
        GX_BP_LOAD_REG(0xb00de000);

        GX_BP_LOAD_REG(0xad0da800);
        GX_BP_LOAD_REG(0xb10de800);

        GX_BP_LOAD_REG(0xae0db000);
        GX_BP_LOAD_REG(0xb20df000);

        GX_BP_LOAD_REG(0xaf0db800);
        GX_BP_LOAD_REG(0xb30df800);

        break;
    case 0:
    default:
        GX_BP_LOAD_REG(0x8c0d8000);
        GX_BP_LOAD_REG(0x900dc000);

        GX_BP_LOAD_REG(0x8d0d8400);
        GX_BP_LOAD_REG(0x910dc400);

        GX_BP_LOAD_REG(0x8e0d8800);
        GX_BP_LOAD_REG(0x920dc800);

        GX_BP_LOAD_REG(0x8f0d8c00);
        GX_BP_LOAD_REG(0x930dcc00);

        GX_BP_LOAD_REG(0xac0d9000);
        GX_BP_LOAD_REG(0xb00dd000);

        GX_BP_LOAD_REG(0xad0d9400);
        GX_BP_LOAD_REG(0xb10dd400);

        GX_BP_LOAD_REG(0xae0d9800);
        GX_BP_LOAD_REG(0xb20dd800);

        GX_BP_LOAD_REG(0xaf0d9c00);
        GX_BP_LOAD_REG(0xb30ddc00);

        break;
    }
}
