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
 * Direct port of pikmin2's real GXGetTexObjMipMap. 90% fuzzy - a genuine
 * single-instruction -O4 tie-break: retail extracts the final boolean bit
 * via `extrwi r3,r0,8,19`, this compile via `srwi r3,r0,5` - both compute
 * the identical value (cntlzw's result only occupies 0-32, so an 8-bit
 * field extraction starting at bit 19 and a plain 5-bit right-shift land
 * on the same bit), just a different MWCC instruction-selection choice
 * for the same boolean-materialization idiom. Tried a `(x&1)-1==0` form
 * (matches retail's exact extrwi shape but adds a spurious `neg`) and an
 * intermediate `BOOL result = ...` local (no effect) - neither closed it;
 * a permuter run is the reasonable next step, not chased further here.
 */
BOOL GXGetTexObjMipMap(GXTexObj *obj) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;
    return (pObj->flags & 1) == 1;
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
 * CORRECTED 2026-09-10 after re-deriving every field directly from a
 * fresh disasm read (previous bit ranges below were wrong on 5 of the 7
 * fields, not just an unverified starting point): `minFilt` really IS
 * remapped through a real hardware->SDK lookup table (real bytes
 * {0,2,4,0,1,3,5,0} read directly from lbl_8029BF38 in
 * orig/GKREB2/sys/main.dol) - the file's previous comment doubted this
 * table existed; it does. `edgeLODEnable` is a real logical NOT of the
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
 * `game/sweep`'s default GC/2.7 despite being real dolphin/gx SDK content
 * (same real TU as GXTexture.c/_2.c, both correctly GC/1.2.5n already).
 * Fixing the `mw_version` to GC/1.2.5n jumped this function 68.3% -> 98.0%
 * fuzzy on its own, with zero source changes - the frame-size/register
 * story above was a real symptom, just misattributed to a source-level
 * gap instead of the build-config mismatch that actually caused it.
 */
extern const u8 lbl_8029BF38[8]; /* {0,2,4,0,1,3,5,0} - hw minFilt field -> GXTexFilter enum */
extern const f32 lbl_8029F850; /* 0.0625f = 1/16 */
extern const f32 lbl_8029F854; /* 0.03125f = 1/32 */

void GXGetTexObjLODAll(GXTexObj *obj, u32 *minFilt, u32 *magFilt, f32 *minLOD, f32 *maxLOD, f32 *lodBias, GXBool *biasClampEnable, GXBool *edgeLODEnable, u32 *maxAniso) {
    GXTexObjPriv *pObj = (GXTexObjPriv *)obj;

    *minFilt = lbl_8029BF38[GX_GET_REG(pObj->mode0, 24, 26)];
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
 *
 * Direct port of pikmin2's real GXLoadTexObjPreLoaded. Contiguous with
 * GXGetTexObjLODAll above. Real logic matches (same fields, same table
 * lookups, same conditional tlut load). UPDATE 2026-09-12: this file was
 * compiling under the wrong compiler version (see GXGetTexObjLODAll's own
 * comment) - fixing `mw_version` to the correct GC/1.2.5n jumped this
 * function 70.4% -> 99.9% fuzzy on its own. Remaining residual (11 real
 * word diffs) is a genuine, much smaller -O4 CSE/scheduling gap: retail
 * hoists a couple of shared sub-expressions (the GX_BP_LOAD_REG command
 * byte, the FIFO address's high half) once across the several
 * GX_BP_LOAD_REG call sites, ours recomputes them - not chased further.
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
