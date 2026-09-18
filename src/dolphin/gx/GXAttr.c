#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXAttr.h>

/* GX_VTXFMT0/GX_NRM_NBT/GX_NRM_NBT3/GX_NONE/GX_DIRTY_VCD/GX_DIRTY_VAT/
 * GX_VA_* now come from the real dolphin/gx/GXEnum.h (verified identical
 * values for every one of these) rather than being hand-redefined here. */

#define GX_CP_VAT_GRP0_POS_CNT_ST 31
#define GX_CP_VAT_GRP0_POS_CNT_END 31
#define GX_CP_VAT_GRP0_POS_TYPE_ST 28
#define GX_CP_VAT_GRP0_POS_TYPE_END 30
#define GX_CP_VAT_GRP0_POS_SHIFT_ST 23
#define GX_CP_VAT_GRP0_POS_SHIFT_END 27
#define GX_CP_VAT_GRP0_NRM_CNT_ST 22
#define GX_CP_VAT_GRP0_NRM_CNT_END 22
#define GX_CP_VAT_GRP0_NRM_TYPE_ST 19
#define GX_CP_VAT_GRP0_NRM_TYPE_END 21
#define GX_CP_VAT_GRP0_CLRDIFF_CNT_ST 18
#define GX_CP_VAT_GRP0_CLRDIFF_CNT_END 18
#define GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST 15
#define GX_CP_VAT_GRP0_CLRDIFF_TYPE_END 17
#define GX_CP_VAT_GRP0_CLRSPEC_CNT_ST 14
#define GX_CP_VAT_GRP0_CLRSPEC_CNT_END 14
#define GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST 11
#define GX_CP_VAT_GRP0_CLRSPEC_TYPE_END 13
#define GX_CP_VAT_GRP0_TXC0_CNT_ST 10
#define GX_CP_VAT_GRP0_TXC0_CNT_END 10
#define GX_CP_VAT_GRP0_TXC0_TYPE_ST 7
#define GX_CP_VAT_GRP0_TXC0_TYPE_END 9
#define GX_CP_VAT_GRP0_TXC0_SHIFT_ST 2
#define GX_CP_VAT_GRP0_TXC0_SHIFT_END 6
#define GX_CP_VAT_GRP0_NRMIDX3_ST 0
#define GX_CP_VAT_GRP0_NRMIDX3_END 0
#define GX_CP_VAT_GRP1_TXC1_CNT_ST 31
#define GX_CP_VAT_GRP1_TXC1_CNT_END 31
#define GX_CP_VAT_GRP1_TXC1_TYPE_ST 28
#define GX_CP_VAT_GRP1_TXC1_TYPE_END 30
#define GX_CP_VAT_GRP1_TXC1_SHIFT_ST 23
#define GX_CP_VAT_GRP1_TXC1_SHIFT_END 27
#define GX_CP_VAT_GRP1_TXC2_CNT_ST 22
#define GX_CP_VAT_GRP1_TXC2_CNT_END 22
#define GX_CP_VAT_GRP1_TXC2_TYPE_ST 19
#define GX_CP_VAT_GRP1_TXC2_TYPE_END 21
#define GX_CP_VAT_GRP1_TXC2_SHIFT_ST 14
#define GX_CP_VAT_GRP1_TXC2_SHIFT_END 18
#define GX_CP_VAT_GRP1_TXC3_CNT_ST 13
#define GX_CP_VAT_GRP1_TXC3_CNT_END 13
#define GX_CP_VAT_GRP1_TXC3_TYPE_ST 10
#define GX_CP_VAT_GRP1_TXC3_TYPE_END 12
#define GX_CP_VAT_GRP1_TXC3_SHIFT_ST 5
#define GX_CP_VAT_GRP1_TXC3_SHIFT_END 9
#define GX_CP_VAT_GRP1_TXC4_CNT_ST 4
#define GX_CP_VAT_GRP1_TXC4_CNT_END 4
#define GX_CP_VAT_GRP1_TXC4_TYPE_ST 1
#define GX_CP_VAT_GRP1_TXC4_TYPE_END 3
#define GX_CP_VAT_GRP2_TXC4_SHIFT_ST 27
#define GX_CP_VAT_GRP2_TXC4_SHIFT_END 31
#define GX_CP_VAT_GRP2_TXC5_CNT_ST 26
#define GX_CP_VAT_GRP2_TXC5_CNT_END 26
#define GX_CP_VAT_GRP2_TXC5_TYPE_ST 23
#define GX_CP_VAT_GRP2_TXC5_TYPE_END 25
#define GX_CP_VAT_GRP2_TXC5_SHIFT_ST 18
#define GX_CP_VAT_GRP2_TXC5_SHIFT_END 22
#define GX_CP_VAT_GRP2_TXC6_CNT_ST 17
#define GX_CP_VAT_GRP2_TXC6_CNT_END 17
#define GX_CP_VAT_GRP2_TXC6_TYPE_ST 14
#define GX_CP_VAT_GRP2_TXC6_TYPE_END 16
#define GX_CP_VAT_GRP2_TXC6_SHIFT_ST 9
#define GX_CP_VAT_GRP2_TXC6_SHIFT_END 13
#define GX_CP_VAT_GRP2_TXC7_CNT_ST 8
#define GX_CP_VAT_GRP2_TXC7_CNT_END 8
#define GX_CP_VAT_GRP2_TXC7_TYPE_ST 5
#define GX_CP_VAT_GRP2_TXC7_TYPE_END 7
#define GX_CP_VAT_GRP2_TXC7_SHIFT_ST 0
#define GX_CP_VAT_GRP2_TXC7_SHIFT_END 4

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

/**
 * @note Address: 0x800EAD90
 * @note Size: 0x26C
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXAttr.c GXSetVtxDesc. Prepended here since
 * contiguous with __GXXfVtxSpecs below.
 */
void GXSetVtxDesc(GXAttr attr, GXAttrType type) {
    switch (attr) {
    case GX_VA_PNMTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_POSMTXIDX_ST, GX_CP_VCD_LO_POSMTXIDX_END);
        break;
    case GX_VA_TEX0MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX0MTXIDX_ST, GX_CP_VCD_LO_TEX0MTXIDX_END);
        break;
    case GX_VA_TEX1MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX1MTXIDX_ST, GX_CP_VCD_LO_TEX1MTXIDX_END);
        break;
    case GX_VA_TEX2MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX2MTXIDX_ST, GX_CP_VCD_LO_TEX2MTXIDX_END);
        break;
    case GX_VA_TEX3MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX3MTXIDX_ST, GX_CP_VCD_LO_TEX3MTXIDX_END);
        break;
    case GX_VA_TEX4MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX4MTXIDX_ST, GX_CP_VCD_LO_TEX4MTXIDX_END);
        break;
    case GX_VA_TEX5MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX5MTXIDX_ST, GX_CP_VCD_LO_TEX5MTXIDX_END);
        break;
    case GX_VA_TEX6MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX6MTXIDX_ST, GX_CP_VCD_LO_TEX6MTXIDX_END);
        break;
    case GX_VA_TEX7MTXIDX:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_TEX7MTXIDX_ST, GX_CP_VCD_LO_TEX7MTXIDX_END);
        break;
    case GX_VA_POS:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_POS_ST, GX_CP_VCD_LO_POS_END);
        break;
    case GX_VA_NRM:
        if (type != GX_NONE) {
            __GXData->hasNrms = TRUE;
            __GXData->hasBiNrms = FALSE;
            __GXData->nrmType = type;
        } else {
            __GXData->hasNrms = FALSE;
        }
        break;
    case GX_VA_NBT:
        if (type != GX_NONE) {
            __GXData->hasBiNrms = TRUE;
            __GXData->hasNrms = FALSE;
            __GXData->nrmType = type;
        } else {
            __GXData->hasBiNrms = FALSE;
        }
        break;
    case GX_VA_CLR0:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_CLRDIF_ST, GX_CP_VCD_LO_CLRDIF_END);
        break;
    case GX_VA_CLR1:
        GX_SET_REG(__GXData->vcdLo, type, GX_CP_VCD_LO_CLRSPEC_ST, GX_CP_VCD_LO_CLRSPEC_END);
        break;
    case GX_VA_TEX0:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX0COORD_ST, GX_CP_VCD_HI_TEX0COORD_END);
        break;
    case GX_VA_TEX1:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX1COORD_ST, GX_CP_VCD_HI_TEX1COORD_END);
        break;
    case GX_VA_TEX2:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX2COORD_ST, GX_CP_VCD_HI_TEX2COORD_END);
        break;
    case GX_VA_TEX3:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX3COORD_ST, GX_CP_VCD_HI_TEX3COORD_END);
        break;
    case GX_VA_TEX4:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX4COORD_ST, GX_CP_VCD_HI_TEX4COORD_END);
        break;
    case GX_VA_TEX5:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX5COORD_ST, GX_CP_VCD_HI_TEX5COORD_END);
        break;
    case GX_VA_TEX6:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX6COORD_ST, GX_CP_VCD_HI_TEX6COORD_END);
        break;
    case GX_VA_TEX7:
        GX_SET_REG(__GXData->vcdHi, type, GX_CP_VCD_HI_TEX7COORD_ST, GX_CP_VCD_HI_TEX7COORD_END);
        break;
    }

    if (__GXData->hasNrms || __GXData->hasBiNrms) {
        GX_SET_REG(__GXData->vcdLo, __GXData->nrmType, GX_CP_VCD_LO_NRM_ST, GX_CP_VCD_LO_NRM_END);
    } else {
        GX_SET_REG(__GXData->vcdLo, GX_NONE, GX_CP_VCD_LO_NRM_ST, GX_CP_VCD_LO_NRM_END);
    }

    __GXData->dirtyState |= GX_DIRTY_VCD;
}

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
 * @note Match: 100% (fuzzy)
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

static inline void SETVAT(u32 *vatA, u32 *vatB, u32 *vatC, s32 attr, s32 compCnt, s32 compType, u8 shift) {
    switch (attr) {
    case GX_VA_POS:
        GX_SET_REG(*vatA, compCnt, GX_CP_VAT_GRP0_POS_CNT_ST, GX_CP_VAT_GRP0_POS_CNT_END);
        GX_SET_REG(*vatA, compType, GX_CP_VAT_GRP0_POS_TYPE_ST, GX_CP_VAT_GRP0_POS_TYPE_END);
        GX_SET_REG(*vatA, shift, GX_CP_VAT_GRP0_POS_SHIFT_ST, GX_CP_VAT_GRP0_POS_SHIFT_END);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        GX_SET_REG(*vatA, compType, GX_CP_VAT_GRP0_NRM_TYPE_ST, GX_CP_VAT_GRP0_NRM_TYPE_END);
        if (compCnt == GX_NRM_NBT3) {
            GX_SET_REG(*vatA, GX_NRM_NBT, GX_CP_VAT_GRP0_NRM_CNT_ST, GX_CP_VAT_GRP0_NRM_CNT_END);
            GX_SET_REG(*vatA, TRUE, GX_CP_VAT_GRP0_NRMIDX3_ST, GX_CP_VAT_GRP0_NRMIDX3_END);
        } else {
            GX_SET_REG(*vatA, compCnt, GX_CP_VAT_GRP0_NRM_CNT_ST, GX_CP_VAT_GRP0_NRM_CNT_END);
            GX_SET_REG(*vatA, FALSE, GX_CP_VAT_GRP0_NRMIDX3_ST, GX_CP_VAT_GRP0_NRMIDX3_END);
        }
        break;
    case GX_VA_CLR0:
        GX_SET_REG(*vatA, compCnt, GX_CP_VAT_GRP0_CLRDIFF_CNT_ST, GX_CP_VAT_GRP0_CLRDIFF_CNT_END);
        GX_SET_REG(*vatA, compType, GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST, GX_CP_VAT_GRP0_CLRDIFF_TYPE_END);
        break;
    case GX_VA_CLR1:
        GX_SET_REG(*vatA, compCnt, GX_CP_VAT_GRP0_CLRSPEC_CNT_ST, GX_CP_VAT_GRP0_CLRSPEC_CNT_END);
        GX_SET_REG(*vatA, compType, GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST, GX_CP_VAT_GRP0_CLRSPEC_TYPE_END);
        break;
    case GX_VA_TEX0:
        GX_SET_REG(*vatA, compCnt, GX_CP_VAT_GRP0_TXC0_CNT_ST, GX_CP_VAT_GRP0_TXC0_CNT_END);
        GX_SET_REG(*vatA, compType, GX_CP_VAT_GRP0_TXC0_TYPE_ST, GX_CP_VAT_GRP0_TXC0_TYPE_END);
        GX_SET_REG(*vatA, shift, GX_CP_VAT_GRP0_TXC0_SHIFT_ST, GX_CP_VAT_GRP0_TXC0_SHIFT_END);
        break;
    case GX_VA_TEX1:
        GX_SET_REG(*vatB, compCnt, GX_CP_VAT_GRP1_TXC1_CNT_ST, GX_CP_VAT_GRP1_TXC1_CNT_END);
        GX_SET_REG(*vatB, compType, GX_CP_VAT_GRP1_TXC1_TYPE_ST, GX_CP_VAT_GRP1_TXC1_TYPE_END);
        GX_SET_REG(*vatB, shift, GX_CP_VAT_GRP1_TXC1_SHIFT_ST, GX_CP_VAT_GRP1_TXC1_SHIFT_END);
        break;
    case GX_VA_TEX2:
        GX_SET_REG(*vatB, compCnt, GX_CP_VAT_GRP1_TXC2_CNT_ST, GX_CP_VAT_GRP1_TXC2_CNT_END);
        GX_SET_REG(*vatB, compType, GX_CP_VAT_GRP1_TXC2_TYPE_ST, GX_CP_VAT_GRP1_TXC2_TYPE_END);
        GX_SET_REG(*vatB, shift, GX_CP_VAT_GRP1_TXC2_SHIFT_ST, GX_CP_VAT_GRP1_TXC2_SHIFT_END);
        break;
    case GX_VA_TEX3:
        GX_SET_REG(*vatB, compCnt, GX_CP_VAT_GRP1_TXC3_CNT_ST, GX_CP_VAT_GRP1_TXC3_CNT_END);
        GX_SET_REG(*vatB, compType, GX_CP_VAT_GRP1_TXC3_TYPE_ST, GX_CP_VAT_GRP1_TXC3_TYPE_END);
        GX_SET_REG(*vatB, shift, GX_CP_VAT_GRP1_TXC3_SHIFT_ST, GX_CP_VAT_GRP1_TXC3_SHIFT_END);
        break;
    case GX_VA_TEX4:
        GX_SET_REG(*vatB, compCnt, GX_CP_VAT_GRP1_TXC4_CNT_ST, GX_CP_VAT_GRP1_TXC4_CNT_END);
        GX_SET_REG(*vatB, compType, GX_CP_VAT_GRP1_TXC4_TYPE_ST, GX_CP_VAT_GRP1_TXC4_TYPE_END);
        GX_SET_REG(*vatC, shift, GX_CP_VAT_GRP2_TXC4_SHIFT_ST, GX_CP_VAT_GRP2_TXC4_SHIFT_END);
        break;
    case GX_VA_TEX5:
        GX_SET_REG(*vatC, compCnt, GX_CP_VAT_GRP2_TXC5_CNT_ST, GX_CP_VAT_GRP2_TXC5_CNT_END);
        GX_SET_REG(*vatC, compType, GX_CP_VAT_GRP2_TXC5_TYPE_ST, GX_CP_VAT_GRP2_TXC5_TYPE_END);
        GX_SET_REG(*vatC, shift, GX_CP_VAT_GRP2_TXC5_SHIFT_ST, GX_CP_VAT_GRP2_TXC5_SHIFT_END);
        break;
    case GX_VA_TEX6:
        GX_SET_REG(*vatC, compCnt, GX_CP_VAT_GRP2_TXC6_CNT_ST, GX_CP_VAT_GRP2_TXC6_CNT_END);
        GX_SET_REG(*vatC, compType, GX_CP_VAT_GRP2_TXC6_TYPE_ST, GX_CP_VAT_GRP2_TXC6_TYPE_END);
        GX_SET_REG(*vatC, shift, GX_CP_VAT_GRP2_TXC6_SHIFT_ST, GX_CP_VAT_GRP2_TXC6_SHIFT_END);
        break;
    case GX_VA_TEX7:
        GX_SET_REG(*vatC, compCnt, GX_CP_VAT_GRP2_TXC7_CNT_ST, GX_CP_VAT_GRP2_TXC7_CNT_END);
        GX_SET_REG(*vatC, compType, GX_CP_VAT_GRP2_TXC7_TYPE_ST, GX_CP_VAT_GRP2_TXC7_TYPE_END);
        GX_SET_REG(*vatC, shift, GX_CP_VAT_GRP2_TXC7_SHIFT_ST, GX_CP_VAT_GRP2_TXC7_SHIFT_END);
        break;
    }
}

/**
 * @note Address: 0x800EB214
 * @note Size: 0x25C
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXAttr.c GXSetVtxAttrFmt. Appended here
 * since contiguous with GXClearVtxDesc above.
 */
void GXSetVtxAttrFmt(GXVtxFmt format, GXAttr attr, GXCompCnt count, GXCompType type, u8 frac) {
    u32 *vA = &__GXData->vatA[format];
    u32 *vB = &__GXData->vatB[format];
    u32 *vC = &__GXData->vatC[format];

    SETVAT(vA, vB, vC, attr, count, type, frac);

    __GXData->dirtyState |= GX_DIRTY_VAT;
    __GXData->dirtyVAT |= (u8)(1 << (u8)format);
}

/**
 * @note Address: 0x800EB470
 * @note Size: 0x280
 * @note Match: 97.65% (fuzzy)
 *
 * Direct port of pikmin2's real GXAttr.c GXSetVtxAttrFmtv. Appended here
 * since contiguous with GXSetVtxAttrFmt above (was real-named-but-unclaimed,
 * already called from GXInit.c's __GXInitGX before this session).
 */
void GXSetVtxAttrFmtv(GXVtxFmt format, GXVtxAttrFmtList *list) {
    u32 *vatA = &__GXData->vatA[format];
    u32 *vatB = &__GXData->vatB[format];
    u32 *vatC = &__GXData->vatC[format];

    for (; list->mAttr != GX_VA_NULL; list++) {
        SETVAT(vatA, vatB, vatC, list->mAttr, list->mCount, list->mType, list->mFrac);
    }

    __GXData->dirtyState |= GX_DIRTY_VAT;
    __GXData->dirtyVAT |= (u8)(1 << (u8)format);
}
