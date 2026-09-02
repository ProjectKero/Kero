#include <dolphin/types.h>

extern void MaybeReleasePoolNode(s32 a);
extern void fn_80134D70(s32 a, s16 b, void *c, s32 d);
extern void *lbl_8029C074;
extern f32 lbl_8029D548;

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 *
 * NonMatching: 2/37 instructions differ (a register tie-break - retail
 * puts the +0x40 field load in r4, this compile picks r0; every other
 * instruction, all relocations, and the overall length match exactly).
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * If ctx->0x74's +0x40 pool-node handle is set, releases it via
 * MaybeReleasePoolNode(lbl_8029C074->0x48) and clears it. Always ORs
 * bit 0x40 into ctx->0x10, and if bit 0x800000 is also set, dispatches
 * via fn_80134D70(lbl_8029C074->0x44, ctx->0x18, ctx, 2) (same call
 * shape as MaybeCheckObjectTrigger's own dispatch). Finishes by
 * resetting ctx->0x74's +0x28 float to lbl_8029D548 and +0x26 byte to
 * 2. Real struct/field names unconfirmed.
 */
void MaybeFinishHitReaction(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    if (*(u32 *) ((u8 *) sub + 0x40) != 0U) {
        MaybeReleasePoolNode(*(s32 *) ((u8 *) lbl_8029C074 + 0x48));
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    *(s32 *) ((u8 *) ctx + 0x10) |= 0x40;
    if (*(s32 *) ((u8 *) ctx + 0x10) & 0x800000) {
        fn_80134D70(*(s32 *) ((u8 *) lbl_8029C074 + 0x44), *(s16 *) ((u8 *) ctx + 0x18), ctx, 2);
    }
    *(f32 *) ((u8 *) sub + 0x28) = lbl_8029D548;
    *(s8 *) ((u8 *) sub + 0x26) = 2;
}
