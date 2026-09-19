#include <dolphin/types.h>
#include <string.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXBump.h>

#define GET_TILE_COUNT(a, b) (((a) + (1 << (b)) - 1) >> (b))
#define GX_DIRTY_SU_TEX (1 << 0)

/* Real GXTexFilter -> hw-filter table, immediately before GXGetTexObjLODAll's
 * own HW2GXFiltConv table below (the inverse direction) - real address
 * 0x8029BF30, landed 2026-09-12 (previously a passthrough
 * `extern const u8 lbl_8029BF30[6]` into the still-unclaimed gap). Matches
 * pikmin2's real `u8 GX2HWFiltConv[6] = {0,4,1,5,2,6}` verbatim (confirmed
 * via GXInitTexObjLOD's own lbzx table lookup below), plus 2 bytes of
 * link-time padding out to the following HW2GXFiltConv table's own 8-byte
 * alignment - real trailing bytes at 0x8029BF36-0x8029BF38 are 0x00 0x00,
 * not part of the 6-element array itself. Non-const/non-static so it lands
 * in .sdata (r13-based), not .sdata2 - same fix class as GXTexMode0Ids etc.
 * above. */
static u8 GX2HWFiltConv[6] = { 0x00, 0x04, 0x01, 0x05, 0x02, 0x06 };

/**
 * @note Address: N/A
 * @note Size: 0x64
 *
 * Direct port of pikmin2's real __GXGetTexTileShift - inlined into
 * __GetImageTileCount below (no bl relocation at the real call site),
 * matching pikmin2's own `inline` declaration.
 */
static inline void __GXGetTexTileShift(GXTexFmt format, u32 *widthTiles, u32 *heightTiles) {
    switch (format) {
    case GX_TF_I4:
    case GX_TF_C4:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *widthTiles = 3;
        *heightTiles = 3;
        break;

    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_C8:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_RG8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *widthTiles = 3;
        *heightTiles = 2;
        break;

    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case GX_TF_C14X2:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_GB8:
    case 44:
    case GX_CTF_Z16L:
        *widthTiles = 2;
        *heightTiles = 2;
        break;

    default:
        *heightTiles = 0;
        *widthTiles = 0;
        break;
    }
}

/**
 * @note Address: 0x800EDA14
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real __GetImageTileCount.
 */
void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32 *a, u32 *b, u32 *c) {
    u32 widthTiles, heightTiles;

    __GXGetTexTileShift(format, &widthTiles, &heightTiles);

    if (width <= 0) {
        width = 1;
    }

    if (height <= 0) {
        height = 1;
    }

    *a = GET_TILE_COUNT(width, widthTiles);
    *b = GET_TILE_COUNT(height, heightTiles);
    *c = (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) ? 2 : 1;
}

/**
 * @note Address: 0x800EDADC
 * @note Size: 0x24C
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXInitTexObj.
 */
void GXInitTexObj(GXTexObj *obj, void *imagePtr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap) {
    u32 imageBase;
    u16 a, b;
    u32 c, d;

    GXTexObjPriv *internal = (GXTexObjPriv *) obj;
    memset(internal, 0, sizeof(*internal));

    GX_SET_REG(internal->mode0, sWrap, 30, 31);
    GX_SET_REG(internal->mode0, tWrap, 28, 29);
    GX_SET_REG(internal->mode0, GX_TRUE, 27, 27);

    if (useMIPmap) {
        u32 maxDimSize;
        internal->flags |= 1;
        if (format == 8 || format == 9 || format == 10) {
            GX_SET_REG(internal->mode0, 5, 24, 26);
        } else {
            GX_SET_REG(internal->mode0, 6, 24, 26);
        }

        maxDimSize = width > height ? 31 - __cntlzw(width) : 31 - __cntlzw(height);

        GX_SET_REG(internal->mode1, (maxDimSize) * 16.f, 16, 23);
    } else {
        GX_SET_REG(internal->mode0, 4, 24, 26);
    }

    internal->format = format;
    GX_SET_REG(internal->image0, width - 1, 22, 31);
    GX_SET_REG(internal->image0, height - 1, 12, 21);

    GX_SET_REG(internal->image0, format & 0xf, 8, 11);
    imageBase = (u32) imagePtr >> 5;
    GX_SET_REG(internal->image3, imageBase, 11, 31);

    switch (format & 0xf) {
    case 0:
    case 8:
        internal->loadFormat = 1;
        a = 3;
        b = 3;
        break;
    case 1:
    case 2:
    case 9:
        internal->loadFormat = 2;
        a = 3;
        b = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    case 6:
        internal->loadFormat = 3;
        a = 2;
        b = 2;
        break;
    case 0xe:
        internal->loadFormat = 0;
        a = 3;
        b = 3;
        break;
    default:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    }

    internal->loadCount = (GET_TILE_COUNT(width, a) * GET_TILE_COUNT(height, b)) & 0x7fff;

    internal->flags |= 2;
}

/**
 * @note Address: 0x800EDD28
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXInitTexObjLOD. GX2HWFiltConv (real address
 * 0x8029BF30, see above) is the same minFilt hw-lookup table class as
 * GXGetTexObjLODAll's own HW2GXFiltConv below (the inverse mapping).
 */
void GXInitTexObjLOD(GXTexObj *obj, GXTexFilter minFilter, GXTexFilter maxFilter, f32 minLOD, f32 maxLOD, f32 lodBias, GXBool doBiasClamp, GXBool doEdgeLOD, GXAnisotropy maxAniso) {
    GXTexObjPriv *internal = (GXTexObjPriv *) obj;
    u8 reg1, reg2;
    if (lodBias < -4.0f) {
        lodBias = -4.0f;
    } else if (lodBias >= 4.0f) {
        lodBias = 3.99f;
    }

    GX_SET_REG(internal->mode0, lodBias * 32.0f, 15, 22);
    GX_SET_REG(internal->mode0, maxFilter == 1 ? 1 : 0, 27, 27);
    GX_SET_REG(internal->mode0, GX2HWFiltConv[minFilter], 24, 26);
    GX_SET_REG(internal->mode0, doEdgeLOD ? 0 : 1, 23, 23);
    GX_SET_REG(internal->mode0, 0, 14, 14);
    GX_SET_REG(internal->mode0, 0, 13, 13);
    GX_SET_REG(internal->mode0, maxAniso, 11, 12);
    GX_SET_REG(internal->mode0, doBiasClamp, 10, 10);

    if (minLOD < 0.0f) {
        minLOD = 0.0f;
    } else if (minLOD > 10.0f) {
        minLOD = 10.0f;
    }
    reg1 = minLOD * 16.0f;

    if (maxLOD < 0.0f) {
        maxLOD = 0.0f;
    } else if (maxLOD > 10.0f) {
        maxLOD = 10.0f;
    }
    reg2 = maxLOD * 16.0f;

    GX_SET_REG(internal->mode1, reg1, 24, 31);
    GX_SET_REG(internal->mode1, reg2, 16, 23);
}

/**
 * @note Address: 0x800EDE8C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function - sets the s/t wrap mode 2-bit fields of
 * a GXTexObjPriv's mode0 register word (bits [0:1]=sWrap, bits
 * [2:3]=tWrap).
 */
void GXInitTexObjWrapMode(GXTexObj *obj, GXTexWrapMode sWrap, GXTexWrapMode tWrap) {
    GXTexObjPriv *pObj = (GXTexObjPriv *) obj;

    GX_SET_REG(pObj->mode0, sWrap, 30, 31);
    GX_SET_REG(pObj->mode0, tWrap, 28, 29);
}

/* Real Dolphin SDK globals, verbatim from pikmin2's own GXTexture.c (exact
 * SDK build match, see kero_pikmin2_sdk_match memory) - non-const, external
 * linkage, matching pikmin2's own `u8 GXTexMode0Ids[8] = {...}` declarations
 * exactly. Landed 2026-09-12: previously declared here as `static const`,
 * which promotes them into .sdata2 (r2-based, read-only small data) instead
 * of the real retail placement in .sdata (r13-based, writable small data,
 * confirmed real addresses 0x8029BEF8-0x8029BF30 via a direct
 * orig/GKREB2/sys/main.dol read against symbols.txt's own already-correct
 * names/addresses for this range) - dropping `const`/`static` moves them
 * back to .sdata, matching retail's section AND fixing the sda21 base
 * register (r13, not r2) in every referencing GX_SET_REG/GXTexMode0Ids[map]
 * site below. */
u8 GXTexMode0Ids[8] = { 0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3 };
u8 GXTexMode1Ids[8] = { 0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7 };
u8 GXTexImage0Ids[8] = { 0x88, 0x89, 0x8a, 0x8b, 0xA8, 0xA9, 0xAa, 0xAb };
u8 GXTexImage1Ids[8] = { 0x8c, 0x8d, 0x8e, 0x8f, 0xAc, 0xAd, 0xAe, 0xAf };
u8 GXTexImage2Ids[8] = { 0x90, 0x91, 0x92, 0x93, 0xB0, 0xB1, 0xB2, 0xB3 };
u8 GXTexImage3Ids[8] = { 0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7 };
u8 GXTexTlutIds[8] = { 0x98, 0x99, 0x9a, 0x9b, 0xB8, 0xB9, 0xBa, 0xBb };

/**
 * @note Address: 0x800EDEA8
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGetTexObjFmt.
 */
s32 GXGetTexObjFmt(GXTexObj *obj) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;
    return pObj->format;
}

/**
 * @note Address: 0x800EDEB0
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGetTexObjMipMap. Byte-identical.
 * Landed via decomp-permuter (129k+ iterations, genetic mode) after two
 * hand-written variants failed to close a 1-instruction residual: retail
 * extracts the boolean via `extrwi r3,r0,8,19`, and plain `(pObj->flags &
 * 1) == 1` compiled to a `srwi r3,r0,5` instead - same value, different
 * MWCC instruction-selection choice. Masking the comparison result with
 * `& 0xFFu` is what tips MWCC into retail's exact idiom; this is an
 * artificial register-allocator perturbation with no confirmed basis in
 * retail's real source - it changes codegen only, not the boolean value
 * (0/1 is unaffected by an `& 0xFF` mask).
 */
BOOL GXGetTexObjMipMap(GXTexObj *obj) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;
    return ((pObj->flags & 1) == 1) & 0xFFu;
}

/**
 * @note Address: 0x800EDEC8
 * @note Size: 0xE4
 * @note Match: 98.00% (fuzzy, ceiling)
 *
 * Was `fn_800EDEC8`. No reference source exists (pikmin2 marks
 * GXGetTexObjLODAll "UNUSED FUNCTION"/N/A, tww/ac-decomp don't have GX at
 * all) - reconstructed directly from disasm's bitfield extractions (each
 * `rlwinm`'s rotate+mask maps to a `GX_GET_REG(reg, pos, end)` call via
 * the same pos/size<->rotate relationship `GX_SET_REG` itself uses).
 * CORRECTED 2026-09-10 after re-deriving every field directly from a
 * fresh disasm read (previous bit ranges below were wrong on 5 of the 7
 * fields, not just an unverified starting point): `minFilt` really IS
 * remapped through a real hardware->SDK lookup table, now landed as
 * HW2GXFiltConv below (real bytes {0,2,4,0,1,3,5,0} read directly from
 * 0x8029BF38 in orig/GKREB2/sys/main.dol) - the file's previous comment
 * doubted this table existed; it does, and it's the real SDK's own name:
 * confirmed 2026-09-12 via ac-decomp's real dolphin/gx/GXTexture.c (the one
 * reference decomp that still has GXGetTexObjLODAll's real body - pikmin2
 * strips it as "UNUSED FUNCTION"), which declares
 * `static u8 HW2GXFiltConv[8] = {0,2,4,0,1,3,5,0}` verbatim, the exact
 * inverse of this file's own GX2HWFiltConv above. `edgeLODEnable` is a real logical NOT of the
 * raw bit (confirmed via the extrwi+cntlzw+extrwi boolean-invert idiom
 * in the disasm), not a plain field read. `maxLOD`/`lodBias`/
 * `biasClampEnable`/`maxAniso` all had wrong bit-position arguments
 * (right shape, wrong numbers). `maxAniso` is still left as a raw
 * hardware field value (real logic confirmed via disasm - no table
 * lookup there, unlike minFilt). Every extrwi/cntlzw bitfield
 * instruction and the lbzx table lookup now match retail exactly
 * (confirmed instruction-by-instruction). UPDATE 2026-09-12: the
 * remaining "stack-frame/register-allocation" gap this comment used to
 * describe (228 vs 216 bytes) was actually this file compiling under the
 * WRONG compiler version - this whole file was misplaced in
 * `game/sweep`'s default GC/2.7 despite being real dolphin/gx SDK content.
 * Fixing the `mw_version` to GC/1.2.5n jumped this function 68.3% -> 98.0%
 * fuzzy on its own, with zero source changes - the frame-size/register
 * story above was a real symptom, just misattributed to a source-level
 * gap instead of the build-config mismatch that actually caused it.
 *
 * IDENTIFIED 2026-09-18: the remaining residual (34 raw bytes, retail's
 * frame is 8 bytes larger: 0x50 vs our 0x48) is the `minLOD`/`maxLOD`
 * unsigned-to-float conversions' own MWCC-synthesized magic-double bias
 * constants (`lbl_8029F830`=0x4330000000000000, `lbl_8029F858`=
 * 0x4330000080000000 - confirmed via direct DOL byte reads) landing in
 * our compile's own anonymous local pool instead of retail's named
 * addresses. This is the well-known unfixable class (see the
 * register-tiebreak skill's "double-sized relocation hit ... compiler-
 * synthesized int-to-double magic bias constant" note): there is no
 * C-level literal to attach an `extern const` to, since the compiler
 * invents this constant itself as part of lowering `(f32)(u32)x` - not
 * chased further.
 */
/* Real hw minFilt field -> GXTexFilter enum table, landed 2026-09-12 (real
 * address 0x8029BF38, was a passthrough `extern const u8 lbl_8029BF38[8]`
 * into the still-unclaimed gap) - see this function's own doc comment above
 * for how the real name/content was confirmed (ac-decomp's real
 * GXGetTexObjLODAll body, the inverse table of GX2HWFiltConv above).
 * Non-const/non-static so it lands in .sdata (r13-based), matching retail -
 * same fix class as GXTexMode0Ids/GX2HWFiltConv above. */
static u8 HW2GXFiltConv[8] = { 0x00, 0x02, 0x04, 0x00, 0x01, 0x03, 0x05, 0x00 };
extern const f32 lbl_8029F850; /* 0.0625f = 1/16 */
extern const f32 lbl_8029F854; /* 0.03125f = 1/32 */

void GXGetTexObjLODAll(GXTexObj *obj, u32 *minFilt, u32 *magFilt, f32 *minLOD, f32 *maxLOD, f32 *lodBias, GXBool *biasClampEnable, GXBool *edgeLODEnable, u32 *maxAniso) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;

    *minFilt = HW2GXFiltConv[GX_GET_REG(pObj->mode0, 24, 26)];
    *magFilt = GX_GET_REG(pObj->mode0, 27, 27);
    *minLOD = (f32)GX_GET_REG(pObj->mode1, 24, 31) * lbl_8029F850;
    *maxLOD = (f32)GX_GET_REG(pObj->mode1, 16, 23) * lbl_8029F850;
    *lodBias = (f32)(s8)GX_GET_REG(pObj->mode0, 15, 22) * lbl_8029F854;
    *biasClampEnable = GX_GET_REG(pObj->mode0, 10, 10);
    *edgeLODEnable = !GX_GET_REG(pObj->mode0, 23, 23);
    *maxAniso = GX_GET_REG(pObj->mode0, 11, 12);
}

/**
 * @note Address: 0x800EDFAC
 * @note Size: 0x17C
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXLoadTexObjPreLoaded. Contiguous with
 * GXGetTexObjLODAll above. Real logic matches (same fields, same table
 * lookups, same conditional tlut load). UPDATE 2026-09-12: this file was
 * compiling under the wrong compiler version (see GXGetTexObjLODAll's own
 * comment) - fixing `mw_version` to the correct GC/1.2.5n jumped this
 * function 70.4% -> 99.9% fuzzy on its own. The remaining residual (11
 * real word diffs, all in the stack frame size/prologue-epilogue offsets)
 * was NOT a CSE/scheduling gap as previously theorized here - it was a
 * missing unused local: pikmin2's real source declares a dead
 * `u8 stackManipulation[0x18]` local (never read) that pads the frame by
 * exactly the observed 0x18-byte gap (0x40 vs 0x28). Byte-identical once
 * ported verbatim.
 */
void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 map) {
    u8 stackManipulation[0x18];

    GXTexObjPriv *internalObj = (GXTexObjPriv *)obj;
    GXTexRegionPriv *internalRegion = (GXTexRegionPriv *)region;

    GX_SET_REG(internalObj->mode0, GXTexMode0Ids[map], 0, 7);
    GX_SET_REG(internalObj->mode1, GXTexMode1Ids[map], 0, 7);
    GX_SET_REG(internalObj->image0, GXTexImage0Ids[map], 0, 7);

    GX_SET_REG(internalRegion->unk0, GXTexImage1Ids[map], 0, 7);
    GX_SET_REG(internalRegion->unk4, GXTexImage2Ids[map], 0, 7);

    GX_SET_REG(internalObj->image3, GXTexImage3Ids[map], 0, 7);

    GX_BP_LOAD_REG(internalObj->mode0);
    GX_BP_LOAD_REG(internalObj->mode1);
    GX_BP_LOAD_REG(internalObj->image0);
    GX_BP_LOAD_REG(internalRegion->unk0);
    GX_BP_LOAD_REG(internalRegion->unk4);
    GX_BP_LOAD_REG(internalObj->image3);

    if ((internalObj->flags & 2) == 0) {
        GXTlutObjPriv *tlut = (GXTlutObjPriv *)__GXData->tlutRegionCallback(internalObj->tlutName);
        GX_SET_REG(tlut->unk4, GXTexTlutIds[map], 0, 7);

        GX_BP_LOAD_REG(tlut->unk4);
    }

    __GXData->tImage0[map] = internalObj->image0;
    __GXData->tMode0[map] = internalObj->mode0;

    __GXData->dirtyState |= GX_DIRTY_SU_TEX;
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EE128
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real GXTexture.c
 * GXLoadTexObj (exact 0x54-byte size match): looks up the texture's cache
 * region via the currently-installed texRegionCallback, then hands off to
 * GXLoadTexObjPreLoaded above to actually load it.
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
