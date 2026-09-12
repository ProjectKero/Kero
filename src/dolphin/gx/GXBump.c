#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXBump.h>
#include <dolphin/gx/GXIntrinsics.h>

/* real named .sdata2 constant-pool entry (0x8029F860, size 0x8) - same
 * "named symbol, not an anonymous constant-pool entry" pattern documented
 * in dolphin/gx/GXFrameBuf_5.c's lbl_8029F7D0. */
extern const f32 lbl_8029F860; /* 1024.0f */

#define GX_BP_INDIMASK_ST 24
#define GX_BP_INDIMASK_END 31

#define GX_BP_INDTEV_STAGE_ST 30
#define GX_BP_INDTEV_STAGE_END 31
#define GX_BP_INDTEV_FMT_ST 28
#define GX_BP_INDTEV_FMT_END 29
#define GX_BP_INDTEV_BIAS_ST 25
#define GX_BP_INDTEV_BIAS_END 27
#define GX_BP_INDTEV_ALPHA_ST 23
#define GX_BP_INDTEV_ALPHA_END 24
#define GX_BP_INDTEV_MTX_ST 19
#define GX_BP_INDTEV_MTX_END 22
#define GX_BP_INDTEV_WRAPS_ST 16
#define GX_BP_INDTEV_WRAPS_END 18
#define GX_BP_INDTEV_WRAPT_ST 13
#define GX_BP_INDTEV_WRAPT_END 15
#define GX_BP_INDTEV_UNMODTEXCOORD_ST 12
#define GX_BP_INDTEV_UNMODTEXCOORD_END 12
#define GX_BP_INDTEV_ADDPREV_ST 11
#define GX_BP_INDTEV_ADDPREV_END 11

#define GX_BP_INDMTX_M00_ST 21
#define GX_BP_INDMTX_M00_END 31
#define GX_BP_INDMTX_M10_ST 10
#define GX_BP_INDMTX_M10_END 20
#define GX_BP_INDMTX_EXP_ST 8
#define GX_BP_INDMTX_EXP_END 9

#define GX_ITM_0 1
#define GX_ITM_1 2
#define GX_ITM_2 3
#define GX_ITM_S0 5
#define GX_ITM_S1 6
#define GX_ITM_S2 7
#define GX_ITM_T0 9
#define GX_ITM_T1 10
#define GX_ITM_T2 11

#define GX_TEXCOORD0 0
#define GX_TEXCOORD_NULL 0xFF
#define GX_TEXMAP0 0
#define GX_TEXMAP_NULL 0xFF
#define GX_IND_TEX_STAGE_0 0
#define GX_IND_TEX_STAGE_1 1
#define GX_IND_TEX_STAGE_2 2
#define GX_IND_TEX_STAGE_3 3
#define GX_DIRTY_SU_TEX (1 << 0)
#define GX_DIRTY_BP_MASK (1 << 1)

#define GX_BP_RAS1_IREF_MAP0_ST 29
#define GX_BP_RAS1_IREF_MAP0_END 31
#define GX_BP_RAS1_IREF_TXC0_ST 26
#define GX_BP_RAS1_IREF_TXC0_END 28
#define GX_BP_RAS1_IREF_MAP1_ST 23
#define GX_BP_RAS1_IREF_MAP1_END 25
#define GX_BP_RAS1_IREF_TXC1_ST 20
#define GX_BP_RAS1_IREF_TXC1_END 22
#define GX_BP_RAS1_IREF_MAP2_ST 17
#define GX_BP_RAS1_IREF_MAP2_END 19
#define GX_BP_RAS1_IREF_TXC2_ST 14
#define GX_BP_RAS1_IREF_TXC2_END 16
#define GX_BP_RAS1_IREF_MAP3_ST 11
#define GX_BP_RAS1_IREF_MAP3_END 13
#define GX_BP_RAS1_IREF_TXC3_ST 8
#define GX_BP_RAS1_IREF_TXC3_END 10

/**
 * @note Address: 0x800EE888
 * @note Size: 0x6C
 *
 * Direct port of pikmin2's real GXBump.c GXSetTevIndirect.
 */
void GXSetTevIndirect(GXTevStageID tevStage, GXIndTexStageID texStage, GXIndTexFormat texFmt, GXIndTexBiasSel biasSel, GXIndTexMtxID mtxId, GXIndTexWrap wrapS, GXIndTexWrap wrapT, GXBool addPrev,
                       GXBool utcLod, GXIndTexAlphaSel alphaSel) {
    u32 field = 0;
    const u32 stage = tevStage + 0x10;

    GX_SET_REG(field, texStage, GX_BP_INDTEV_STAGE_ST, GX_BP_INDTEV_STAGE_END);
    GX_SET_REG(field, texFmt, GX_BP_INDTEV_FMT_ST, GX_BP_INDTEV_FMT_END);
    GX_SET_REG(field, biasSel, GX_BP_INDTEV_BIAS_ST, GX_BP_INDTEV_BIAS_END);
    GX_SET_REG(field, alphaSel, GX_BP_INDTEV_ALPHA_ST, GX_BP_INDTEV_ALPHA_END);
    GX_SET_REG(field, mtxId, GX_BP_INDTEV_MTX_ST, GX_BP_INDTEV_MTX_END);
    GX_SET_REG(field, wrapS, GX_BP_INDTEV_WRAPS_ST, GX_BP_INDTEV_WRAPS_END);
    GX_SET_REG(field, wrapT, GX_BP_INDTEV_WRAPT_ST, GX_BP_INDTEV_WRAPT_END);
    GX_SET_REG(field, utcLod, GX_BP_INDTEV_UNMODTEXCOORD_ST, GX_BP_INDTEV_UNMODTEXCOORD_END);
    GX_SET_REG(field, addPrev, GX_BP_INDTEV_ADDPREV_ST, GX_BP_INDTEV_ADDPREV_END);
    GX_SET_REG(field, stage, 0, 7);

    GX_BP_LOAD_REG(field);
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EE8F4
 * @note Size: 0x178
 *
 * Direct port of pikmin2's real GXBump.c GXSetIndTexMtx. Contiguous with
 * GXSetTevIndirect above.
 */
void GXSetIndTexMtx(GXIndTexMtxID id, const Mtx23 mtx, s8 scaleExp) {
    u32 val;
    u32 field;
    f32 mtx2[6];

    scaleExp += 17;

    switch (id) {
    case GX_ITM_0:
    case GX_ITM_1:
    case GX_ITM_2:
        val = id - 1;
        break;
    case GX_ITM_S0:
    case GX_ITM_S1:
    case GX_ITM_S2:
        val = id - 5;
        break;
    case GX_ITM_T0:
    case GX_ITM_T1:
    case GX_ITM_T2:
        val = id - 9;
        break;
    default:
        val = 0;
    }

    field = 0;
    GX_SET_REG(field, lbl_8029F860 * mtx[0][0], GX_BP_INDMTX_M00_ST, GX_BP_INDMTX_M00_END);
    GX_SET_REG(field, lbl_8029F860 * mtx[1][0], GX_BP_INDMTX_M10_ST, GX_BP_INDMTX_M10_END);
    GX_SET_REG(field, (scaleExp >> 0) & 3, GX_BP_INDMTX_EXP_ST, GX_BP_INDMTX_EXP_END);
    GX_SET_REG(field, val * 3 + 6, 0, 7);

    GX_BP_LOAD_REG(field);

    field = 0;
    GX_SET_REG(field, lbl_8029F860 * mtx[0][1], GX_BP_INDMTX_M00_ST, GX_BP_INDMTX_M00_END);
    GX_SET_REG(field, lbl_8029F860 * mtx[1][1], GX_BP_INDMTX_M10_ST, GX_BP_INDMTX_M10_END);
    GX_SET_REG(field, (scaleExp >> 2) & 3, GX_BP_INDMTX_EXP_ST, GX_BP_INDMTX_EXP_END);
    GX_SET_REG(field, val * 3 + 7, 0, 7);

    GX_BP_LOAD_REG(field);

    field = 0;
    GX_SET_REG(field, lbl_8029F860 * mtx[0][2], GX_BP_INDMTX_M00_ST, GX_BP_INDMTX_M00_END);
    GX_SET_REG(field, lbl_8029F860 * mtx[1][2], GX_BP_INDMTX_M10_ST, GX_BP_INDMTX_M10_END);
    GX_SET_REG(field, (scaleExp >> 4) & 3, GX_BP_INDMTX_EXP_ST, GX_BP_INDMTX_EXP_END);
    GX_SET_REG(field, val * 3 + 8, 0, 7);

    GX_BP_LOAD_REG(field);

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEA6C
 * @note Size: 0x144
 *
 * Direct port of pikmin2's real GXBump.c GXSetIndTexCoordScale.
 */
void GXSetIndTexCoordScale(GXIndTexStageID stage, GXIndTexScale scaleS, GXIndTexScale scaleT) {
    switch (stage) {
    case GX_IND_TEX_STAGE_0:
        GX_SET_REG(__GXData->IndTexScale0, scaleS, GX_BP_RAS1_SS0_S0_ST, GX_BP_RAS1_SS0_S0_END);
        GX_SET_REG(__GXData->IndTexScale0, scaleT, GX_BP_RAS1_SS0_T0_ST, GX_BP_RAS1_SS0_T0_END);
        GX_SET_REG(__GXData->IndTexScale0, 0x25, 0, 7);

        GX_BP_LOAD_REG(__GXData->IndTexScale0);
        break;

    case GX_IND_TEX_STAGE_1:
        GX_SET_REG(__GXData->IndTexScale0, scaleS, GX_BP_RAS1_SS0_S1_ST, GX_BP_RAS1_SS0_S1_END);
        GX_SET_REG(__GXData->IndTexScale0, scaleT, GX_BP_RAS1_SS0_T1_ST, GX_BP_RAS1_SS0_T1_END);
        GX_SET_REG(__GXData->IndTexScale0, 0x25, 0, 7);

        GX_BP_LOAD_REG(__GXData->IndTexScale0);
        break;

    case GX_IND_TEX_STAGE_2:
        GX_SET_REG(__GXData->IndTexScale1, scaleS, GX_BP_RAS1_SS1_S2_ST, GX_BP_RAS1_SS1_S2_END);
        GX_SET_REG(__GXData->IndTexScale1, scaleT, GX_BP_RAS1_SS1_T2_ST, GX_BP_RAS1_SS1_T2_END);
        GX_SET_REG(__GXData->IndTexScale1, 0x26, 0, 7);

        GX_BP_LOAD_REG(__GXData->IndTexScale1);
        break;

    case GX_IND_TEX_STAGE_3:
        GX_SET_REG(__GXData->IndTexScale1, scaleS, GX_BP_RAS1_SS1_S3_ST, GX_BP_RAS1_SS1_S3_END);
        GX_SET_REG(__GXData->IndTexScale1, scaleT, GX_BP_RAS1_SS1_T3_ST, GX_BP_RAS1_SS1_T3_END);
        GX_SET_REG(__GXData->IndTexScale1, 0x26, 0, 7);

        GX_BP_LOAD_REG(__GXData->IndTexScale1);
        break;
    }

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEBB0
 * @note Size: 0xEC
 *
 * Direct port of pikmin2's real GXBump.c GXSetIndTexOrder. Contiguous with
 * GXSetIndTexMtx above.
 */
void GXSetIndTexOrder(GXIndTexStageID stage, GXTexCoordID coord, GXTexMapID map) {
    if (map == GX_TEXMAP_NULL) {
        map = GX_TEXMAP0;
    }

    if (coord == GX_TEXCOORD_NULL) {
        coord = GX_TEXCOORD0;
    }

    switch (stage) {
    case GX_IND_TEX_STAGE_0:
        GX_SET_REG(__GXData->iref, map, GX_BP_RAS1_IREF_MAP0_ST, GX_BP_RAS1_IREF_MAP0_END);
        GX_SET_REG(__GXData->iref, coord, GX_BP_RAS1_IREF_TXC0_ST, GX_BP_RAS1_IREF_TXC0_END);
        break;
    case GX_IND_TEX_STAGE_1:
        GX_SET_REG(__GXData->iref, map, GX_BP_RAS1_IREF_MAP1_ST, GX_BP_RAS1_IREF_MAP1_END);
        GX_SET_REG(__GXData->iref, coord, GX_BP_RAS1_IREF_TXC1_ST, GX_BP_RAS1_IREF_TXC1_END);
        break;
    case GX_IND_TEX_STAGE_2:
        GX_SET_REG(__GXData->iref, map, GX_BP_RAS1_IREF_MAP2_ST, GX_BP_RAS1_IREF_MAP2_END);
        GX_SET_REG(__GXData->iref, coord, GX_BP_RAS1_IREF_TXC2_ST, GX_BP_RAS1_IREF_TXC2_END);
        break;
    case GX_IND_TEX_STAGE_3:
        GX_SET_REG(__GXData->iref, map, GX_BP_RAS1_IREF_MAP3_ST, GX_BP_RAS1_IREF_MAP3_END);
        GX_SET_REG(__GXData->iref, coord, GX_BP_RAS1_IREF_TXC3_ST, GX_BP_RAS1_IREF_TXC3_END);
        break;
    }

    GX_BP_LOAD_REG(__GXData->iref);

    __GXData->dirtyState |= (GX_DIRTY_SU_TEX | GX_DIRTY_BP_MASK);
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEC9C
 * @note Size: 0x24
 *
 * Direct port of pikmin2's real GXBump.c GXSetNumIndStages.
 */
void GXSetNumIndStages(u8 num) {
    GX_SET_REG(__GXData->genMode, num, 13, 15);
    __GXData->dirtyState |= 0x6;
}

/**
 * @note Address: 0x800EECC0
 * @note Size: 0x48
 *
 * Direct port of pikmin2's real GXBump.c GXSetTevDirect: a thin wrapper
 * forwarding to GXSetTevIndirect with the fixed "no indirect texturing"
 * argument set (GX_IND_TEX_STAGE_0/GX_ITF_8/GX_ITB_NONE/GX_ITM_OFF/
 * GX_ITW_OFF x2/FALSE x2/GX_ITBA_OFF).
 */
void GXSetTevDirect(GXTevStageID stage) {
    GXSetTevIndirect(stage, GX_IND_TEX_STAGE_0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, GX_FALSE, GX_FALSE, GX_ITBA_OFF);
}

/**
 * @note Address: 0x800EED08
 * @note Size: 0x4
 *
 * Real Dolphin SDK function, verbatim (pikmin2's real GXBump.c) - a
 * genuine no-op in this retail build too (pikmin2's own body is also
 * empty). Confirmed real caller is dolphin/gx/GXGeometry.c's
 * __GXSetDirtyState/__GXSetDirtyStateInlined, dispatched when dirtyState
 * bit 1 (GX_DIRTY_BP_MASK) is set. Was landed under dtk's own
 * auto-assigned placeholder name (Nop_800EED08) before this identity was
 * confirmed; fused into this file under its real name 2026-09-12.
 */
void __GXUpdateBPMask(void) {
}

/**
 * @note Address: 0x800EED0C
 * @note Size: 0x18
 */
void __GXSetIndirectMask(u32 mask) {
    GXData *p = __GXData;
    GX_SET_REG(p->bpMask, mask, GX_BP_INDIMASK_ST, GX_BP_INDIMASK_END);
    GX_BP_LOAD_REG(p->bpMask);
    p->bpSentNot = GX_FALSE;
}

void __GXFlushTextureState(void) {
    GX_BP_LOAD_REG(__GXData->bpMask);
    __GXData->bpSentNot = GX_FALSE;
}

/* TEV op tables: verbatim static data from pikmin2's real GXTev.c (rodata,
 * no real address of their own - internal to GXSetTevOp only). */
static u32 TEVCOpTableST0[] = {
    0xC008F8AF, /* modulate */
    0xC008A89F, /* decal */
    0xC008AC8F, /* blend */
    0xC008FFF8, /* replace */
    0xC008FFFA, /* passclr */
};

static u32 TEVCOpTableST1[] = {
    0xC008F80F, /* modulate */
    0xC008089F, /* decal */
    0xC0080C8F, /* blend */
    0xC008FFF8, /* replace */
    0xC008FFF0, /* passclr */
};

static u32 TEVAOpTableST0[] = {
    0xC108F2F0, /* modulate */
    0xC108FFD0, /* decal */
    0xC108F2F0, /* blend */
    0xC108FFC0, /* replace */
    0xC108FFD0, /* passclr */
};

static u32 TEVAOpTableST1[] = {
    0xC108F070, /* modulate */
    0xC108FF80, /* decal */
    0xC108F070, /* blend */
    0xC108FFC0, /* replace */
    0xC108FF80, /* passclr */
};

/**
 * @note Address: 0x800EED60
 * @note Size: 0x8C
 *
 * Real logic 100% - direct port of pikmin2's real GXTev.c GXSetTevOp, with
 * its 4 static TEV op tables claimed at their real .data address
 * (0x8025A2C0, confirmed via symbols.txt size:0x50 = 4*5*4 bytes exactly).
 * 2 remaining raw byte diffs, both in the relocation for
 * TEVCOpTableST0's address (the only one of the 4 tables placed at its
 * section's offset 0): retail's relocation targets the named local symbol
 * `lbl_8025A2C0` directly, ours targets an anonymous section-relative
 * symbol at the same offset (MWCC assigns an anonymous "...data.0" symbol
 * for a local/static array placed at its section's very start) - appears
 * to be a relocation-ENCODING choice only (same resolved address/bytes at
 * link time), not a logic or data-content difference; not chased further.
 */
void GXSetTevOp(GXTevStageID stage, GXTevMode mode) {
    u32* color;
    u32* alpha;
    u32 tevReg;

    if (stage == 0) {
        color = &TEVCOpTableST0[mode];
        alpha = &TEVAOpTableST0[mode];
    } else {
        color = &TEVCOpTableST1[mode];
        alpha = &TEVAOpTableST1[mode];
    }

    tevReg = __GXData->tevc[stage];
    tevReg = (*color & ~0xFF000000) | (tevReg & 0xFF000000);

    GX_BP_LOAD_REG(tevReg);

    __GXData->tevc[stage] = tevReg;

    tevReg = __GXData->teva[stage];
    tevReg = (*alpha & ~0xFF00000F) | (tevReg & 0xFF00000F);

    GX_BP_LOAD_REG(tevReg);

    __GXData->teva[stage] = tevReg;

    __GXData->bpSentNot = 0;
}
