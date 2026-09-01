#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXBump.h>

#define GX_BP_INDIMASK_ST 24
#define GX_BP_INDIMASK_END 31

void __GXSetIndirectMask(u32 mask) {
    GXData *p = __GXData;
    GX_SET_REG(p->bpMask, mask, GX_BP_INDIMASK_ST, GX_BP_INDIMASK_END);
    GX_BP_LOAD_REG(p->bpMask);
    p->bpSentNot = GX_FALSE;
}

void __GXFlushTextureState(void) {
    GXData *p = __GXData;
    GX_BP_LOAD_REG(p->bpMask);
    p->bpSentNot = GX_FALSE;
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
 * Appended here since contiguous with __GXFlushTextureState above.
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
