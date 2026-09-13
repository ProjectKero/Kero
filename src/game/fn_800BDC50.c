#include <dolphin/types.h>
#include "game/fn_800BDC50.h"

/**
 * @note Address: 0x800BDC50
 * @note Size: 0x10
 *
 * First-time decompile of a previously fully-unclaimed gap (was
 * game/sweep/sweep_800BDC50.c). Plain Vec3 write (`dst[0]=x;
 * dst[1]=y; dst[2]=z;`) - the exact same body shape as
 * fn_8012D274/game/SetVec3Fields.c (a separate, still-unrenamed
 * compile of the identical generic "set 3 floats" setter at a
 * different address). 13 real call sites project-wide, all via this
 * function's own already-correct real header
 * (include/game/fn_800BDC50.h) - 2 of them (game/EndingState.c,
 * game/SoundTestState.c) had their own stale local `extern void
 * *fn_800BDC50(void *ctx, f32 a, f32 b, f32 c);` override predating
 * this decompile (wrong `void *` return, mis-typed `f32 *` as `void
 * *`) - fixed to use this real header instead.
 */
void fn_800BDC50(f32 *dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
