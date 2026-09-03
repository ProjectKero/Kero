#include <dolphin/types.h>

/**
 * @note Address: 0x8012D274
 * @note Size: 0x18
 *
 * Stores 3 floats into `arg0[0]`/`arg0[1]`/`arg0[2]` - a plain Vec3
 * write. Confirmed caller is MaybeForwardPtrThreeFloats1
 * (game/ForwardPtrThreeFloats1.c), which forwards g_actorManager's own
 * +0xC field as the destination pointer, reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep
 * pile.
 */
void fn_8012D274(f32 *arg0, f32 x, f32 y, f32 z) {
    arg0[0] = x;
    arg0[1] = y;
    arg0[2] = z;
}
