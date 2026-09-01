#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXTexture.h>

#define GX_DIRTY_SU_TEX (1 << 0)

static const u8 GXTexMode0Ids[8] = { 0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3 };
static const u8 GXTexMode1Ids[8] = { 0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7 };
static const u8 GXTexImage0Ids[8] = { 0x88, 0x89, 0x8a, 0x8b, 0xA8, 0xA9, 0xAa, 0xAb };
static const u8 GXTexImage1Ids[8] = { 0x8c, 0x8d, 0x8e, 0x8f, 0xAc, 0xAd, 0xAe, 0xAf };
static const u8 GXTexImage2Ids[8] = { 0x90, 0x91, 0x92, 0x93, 0xB0, 0xB1, 0xB2, 0xB3 };
static const u8 GXTexImage3Ids[8] = { 0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7 };
static const u8 GXTexTlutIds[8] = { 0x98, 0x99, 0x9a, 0x9b, 0xB8, 0xB9, 0xBa, 0xBb };

/**
 * @note Address: 0x800EDEA8
 * @note Size: 0x8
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
 *
 * Same real identity as pikmin2's GXGetTexObjMipMap (`return
 * (internal->flags & 1) == 1;`), but that clean form compiles to half the
 * real size here (12 vs 24 bytes) - retail's actual compile needs the
 * `((x&1)-1)==0` form to reproduce the extra bytes.
 */
BOOL GXGetTexObjMipMap(GXTexObj *obj) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;
    return (u8)(((pObj->flags & 1) - 1) == 0);
}

/**
 * @note Address: 0x800EDEC8
 * @note Size: 0xE4
 *
 * Was `fn_800EDEC8`. No reference source exists (pikmin2 marks
 * GXGetTexObjLODAll "UNUSED FUNCTION"/N/A, tww/ac-decomp don't have GX at
 * all) - reconstructed directly from disasm's bitfield extractions (each
 * `rlwinm`'s rotate+mask maps to a `GX_GET_REG(reg, pos, end)` call via
 * the same pos/size<->rotate relationship `GX_SET_REG` itself uses).
 * `minFilt`/`maxAniso` are left as raw hardware field values (not
 * remapped through a friendly enum table) since no reference confirms the
 * real GXTexFilter/GXAnisotropy encoding tables' contents. 59.1% fuzzy
 * match - the overall field extraction shape is right (matches the number
 * and rough size of retail's bitfield ops) but exact bit positions/scale
 * divisors aren't independently verified beyond this disasm reading, and
 * scheduling differs; treat as a starting point, not a confirmed match.
 */
void GXGetTexObjLODAll(GXTexObj *obj, u32 *minFilt, u32 *magFilt, f32 *minLOD, f32 *maxLOD, f32 *lodBias, GXBool *biasClampEnable, GXBool *edgeLODEnable, u32 *maxAniso) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;

    *minFilt = GX_GET_REG(pObj->mode0, 2, 4);
    *magFilt = GX_GET_REG(pObj->mode0, 3, 3);
    *minLOD = (f32)GX_GET_REG(pObj->mode1, 24, 31) / 16.0f;
    *maxLOD = (f32)GX_GET_REG(pObj->mode1, 0, 7) / 16.0f;
    *lodBias = (f32)(s8)GX_GET_REG(pObj->mode0, 1, 8) / 32.0f;
    *biasClampEnable = GX_GET_REG(pObj->mode0, 20, 20);
    *edgeLODEnable = GX_GET_REG(pObj->mode0, 24, 24);
    *maxAniso = GX_GET_REG(pObj->mode0, 17, 18);
}

/**
 * @note Address: 0x800EDFAC
 * @note Size: 0x17C
 *
 * Direct port of pikmin2's real GXLoadTexObjPreLoaded. Contiguous with
 * GXGetTexObjLODAll above. Real logic matches (same fields, same table
 * lookups, same conditional tlut load) - 70.4% fuzzy match. Retail's real
 * stack frame is larger (64 bytes, 4 saved registers) than ours (16 bytes,
 * 2 saved registers), meaning retail's compile hoists shared constants
 * (the GX_BP_LOAD_REG command byte, the FIFO address's high half) once
 * across the 6 GX_BP_LOAD_REG call sites instead of recomputing them each
 * time - a real -O4 CSE/scheduling difference, not chased further.
 */
void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 map) {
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
