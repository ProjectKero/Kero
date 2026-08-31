#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>

#define GX_VTXFMT0 0
#define GX_NRM_NBT 1

#define GX_CP_VCD_LO_POSMTXIDX_ST 31
#define GX_CP_VCD_LO_POSMTXIDX_END 31
#define GX_CP_VCD_LO_TEX0MTXIDX_ST 30
#define GX_CP_VCD_LO_TEX0MTXIDX_END 30
#define GX_CP_VCD_LO_TEX1MTXIDX_ST 29
#define GX_CP_VCD_LO_TEX1MTXIDX_END 29
#define GX_CP_VCD_LO_TEX2MTXIDX_ST 28
#define GX_CP_VCD_LO_TEX2MTXIDX_END 28
#define GX_CP_VCD_LO_TEX3MTXIDX_ST 27
#define GX_CP_VCD_LO_TEX3MTXIDX_END 27
#define GX_CP_VCD_LO_TEX4MTXIDX_ST 26
#define GX_CP_VCD_LO_TEX4MTXIDX_END 26
#define GX_CP_VCD_LO_TEX5MTXIDX_ST 25
#define GX_CP_VCD_LO_TEX5MTXIDX_END 25
#define GX_CP_VCD_LO_TEX6MTXIDX_ST 24
#define GX_CP_VCD_LO_TEX6MTXIDX_END 24
#define GX_CP_VCD_LO_TEX7MTXIDX_ST 23
#define GX_CP_VCD_LO_TEX7MTXIDX_END 23
#define GX_CP_VCD_LO_POS_ST 21
#define GX_CP_VCD_LO_POS_END 22
#define GX_CP_VCD_LO_NRM_ST 19
#define GX_CP_VCD_LO_NRM_END 20
#define GX_CP_VCD_LO_CLRDIF_ST 17
#define GX_CP_VCD_LO_CLRDIF_END 18
#define GX_CP_VCD_LO_CLRSPEC_ST 15
#define GX_CP_VCD_LO_CLRSPEC_END 16

#define GX_CP_VCD_HI_TEX0COORD_ST 30
#define GX_CP_VCD_HI_TEX0COORD_END 31
#define GX_CP_VCD_HI_TEX1COORD_ST 28
#define GX_CP_VCD_HI_TEX1COORD_END 29
#define GX_CP_VCD_HI_TEX2COORD_ST 26
#define GX_CP_VCD_HI_TEX2COORD_END 27
#define GX_CP_VCD_HI_TEX3COORD_ST 24
#define GX_CP_VCD_HI_TEX3COORD_END 25
#define GX_CP_VCD_HI_TEX4COORD_ST 22
#define GX_CP_VCD_HI_TEX4COORD_END 23
#define GX_CP_VCD_HI_TEX5COORD_ST 20
#define GX_CP_VCD_HI_TEX5COORD_END 21
#define GX_CP_VCD_HI_TEX6COORD_ST 18
#define GX_CP_VCD_HI_TEX6COORD_END 19
#define GX_CP_VCD_HI_TEX7COORD_ST 16
#define GX_CP_VCD_HI_TEX7COORD_END 17

/* __GXXfVtxSpecs (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it into __GXSetVCD. Keeping it as
 * its own static function (matching pikmin2 exactly) rather than manually
 * inlining its body is what reproduces retail's __GXData-pointer reload:
 * each original function keeps its own CSE domain even after inlining, so
 * __GXData gets loaded once for __GXSetVCD's two GX_CP_LOAD_REG calls and
 * again inside the folded-in __GXXfVtxSpecs body - manually flattening the
 * two into one function (with or without a shared local pointer) always
 * over- or under-merges those loads relative to retail. */
static void __GXXfVtxSpecs(void) {
    u32 normCount, colorCount, texCount;

    normCount = __GXData->hasBiNrms ? 2 : (__GXData->hasNrms ? 1 : 0);

    colorCount = 33 - __cntlzw((__GXData->vcdLo & (0xf << 0xd)) >> 0xd);
    colorCount /= 2;

    texCount = 33 - __cntlzw((__GXData->vcdHi & (0xffff << 0)) >> 0);
    texCount /= 2;

    GX_XF_LOAD_REG(GX_XF_REG_INVERTEXSPEC, (colorCount) | (normCount << 2) | (texCount << 4));
    __GXData->bpSentNot = GX_TRUE;
}

void __GXSetVCD(void) {
    GX_CP_LOAD_REG(GX_CP_REG_VCD_LO, __GXData->vcdLo);
    GX_CP_LOAD_REG(GX_CP_REG_VCD_HI, __GXData->vcdHi);

    __GXXfVtxSpecs();
}

void __GXCalculateVLim(void) {
    static u8 tbl1[] = {0, 4, 1, 2};
    static u8 tbl2[] = {0, 8, 1, 2};
    static u8 tbl3[] = {0, 12, 1, 2};

    u32 vlim;
    u32 vcdLo;
    u32 vcdHi;
    s32 compCnt;

    if (__GXData->vNum == 0) {
        return;
    }

    vcdLo = __GXData->vcdLo;
    vcdHi = __GXData->vcdHi;

    compCnt = __GXData->vatA[GX_VTXFMT0];
    compCnt = (compCnt & 0x200) >> 9;

    vlim = GX_GET_REG(vcdLo, GX_CP_VCD_LO_POSMTXIDX_ST, GX_CP_VCD_LO_POSMTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX0MTXIDX_ST, GX_CP_VCD_LO_TEX0MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX1MTXIDX_ST, GX_CP_VCD_LO_TEX1MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX2MTXIDX_ST, GX_CP_VCD_LO_TEX2MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX3MTXIDX_ST, GX_CP_VCD_LO_TEX3MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX4MTXIDX_ST, GX_CP_VCD_LO_TEX4MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX5MTXIDX_ST, GX_CP_VCD_LO_TEX5MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX6MTXIDX_ST, GX_CP_VCD_LO_TEX6MTXIDX_END);
    vlim += GX_GET_REG(vcdLo, GX_CP_VCD_LO_TEX7MTXIDX_ST, GX_CP_VCD_LO_TEX7MTXIDX_END);

    vlim += tbl3[GX_GET_REG(vcdLo, GX_CP_VCD_LO_POS_ST, GX_CP_VCD_LO_POS_END)];
    vlim += tbl3[GX_GET_REG(vcdLo, GX_CP_VCD_LO_NRM_ST, GX_CP_VCD_LO_NRM_END)] * (compCnt == GX_NRM_NBT ? 3 : 1);
    vlim += tbl1[GX_GET_REG(vcdLo, GX_CP_VCD_LO_CLRDIF_ST, GX_CP_VCD_LO_CLRDIF_END)];
    vlim += tbl1[GX_GET_REG(vcdLo, GX_CP_VCD_LO_CLRSPEC_ST, GX_CP_VCD_LO_CLRSPEC_END)];

    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX0COORD_ST, GX_CP_VCD_HI_TEX0COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX1COORD_ST, GX_CP_VCD_HI_TEX1COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX2COORD_ST, GX_CP_VCD_HI_TEX2COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX3COORD_ST, GX_CP_VCD_HI_TEX3COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX4COORD_ST, GX_CP_VCD_HI_TEX4COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX5COORD_ST, GX_CP_VCD_HI_TEX5COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX6COORD_ST, GX_CP_VCD_HI_TEX6COORD_END)];
    vlim += tbl2[GX_GET_REG(vcdHi, GX_CP_VCD_HI_TEX7COORD_ST, GX_CP_VCD_HI_TEX7COORD_END)];

    __GXData->vLim = vlim;
}

/**
 * @note Address: 0x800EB1DC
 * @note Size: 0x38
 *
 * Direct port of pikmin2's real GXAttr.c GXClearVtxDesc. Appended here
 * since contiguous with __GXCalculateVLim above.
 */
void GXClearVtxDesc(void) {
    __GXData->vcdLo = 0;
    GX_SET_REG(__GXData->vcdLo, 1, 21, 22); /* GX_DIRECT */
    __GXData->vcdHi = 0;
    __GXData->hasNrms = 0;
    __GXData->hasBiNrms = 0;
    __GXData->dirtyState |= 8;
}
