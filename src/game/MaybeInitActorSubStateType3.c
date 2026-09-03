#include <dolphin/types.h>

/**
 * @note Address: 0x80087844
 * @note Size: 0x24
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.0f - same class as game/Mtx33ToMtx44.c). Writes into
 * ctx->0x74 (the established actor sub-state sub-struct, see e.g.
 * game/SetActorSubStateWord0x0.c): +0x10 = 3 (a type/state marker byte),
 * +0x14 = 0.0f, +0x18 = value, +0x1C = arg1, +0x20 = arg2. Called from
 * game/ForwardIntFloatWithZeros1.c's MaybeForwardIntFloatWithZeros1
 * (part of g_actorInitValueHandlers) as fn_80087844(list[-2],
 * *(f32*)&list[-1], 0, 0) - confirms the (ctx, value, arg1, arg2)
 * parameter order via the EABI's separate GPR/FPR argument counting
 * (list[-2] to ctx/r3, the float to f1, the two hardcoded zeros to
 * r4/r5). Real struct/field names unconfirmed.
 */
void MaybeInitActorSubStateType3(void *ctx, f32 value, s32 arg1, s32 arg2) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x10) = 3;
    *(f32 *) ((u8 *) sub + 0x14) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x18) = value;
    *(s32 *) ((u8 *) sub + 0x1C) = arg1;
    *(s32 *) ((u8 *) sub + 0x20) = arg2;
}
