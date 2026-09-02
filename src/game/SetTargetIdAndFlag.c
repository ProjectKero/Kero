#include <dolphin/types.h>

extern void fn_8012C2B0(void *ctx, s32 a);

/**
 * @note Address: 0x800106E4
 * @note Size: 0x38
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * m2c misreading the final call's args - r3 is still the original ctx
 * at that point, not the sub-object, so it's really
 * fn_8012C2B0(ctx, 0), the same call shape as
 * MaybeInitRenderSlotFromTemplate's own final call). Writes `id` into
 * ctx->0x74's +0x7A byte and ORs 0x50000000 into that sub-object's
 * first word, then finishes with fn_8012C2B0(ctx, 0).
 */
void MaybeSetTargetIdAndFlag(void *ctx, s8 id) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x7A) = id;
    *(s32 *) ((u8 *) sub + 0) |= 0x50000000;
    fn_8012C2B0(ctx, 0);
}
