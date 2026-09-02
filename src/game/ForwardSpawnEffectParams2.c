#include <dolphin/types.h>

extern void fn_80037184(s32 a, f32 b, f32 c, f32 d, f32 e);

/**
 * @note Address: 0x8002C00C
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeForwardSpawnEffectParams
 * (game/ForwardSpawnEffectParams.c) at a different target function,
 * including the dead first arg (r3 unused, real data is in r4).
 * No direct bl callers found - likely function-pointer-table
 * referenced. fn_80037184 not yet identified.
 */
void MaybeForwardSpawnEffectParams2(s32 unused, u8 *end) {
    fn_80037184(*(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
