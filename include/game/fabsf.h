#ifndef _GAME_FABSF
#define _GAME_FABSF

#include <dolphin/types.h>

/* |x| as a single ps_abs. Inlined everywhere except the deepest recursion
 * level of FindNearestOctreeNode (game/OctreeCollision.c), which calls an
 * out-of-line copy (0x800CB3F4) in that file.
 * @note Match: 100% */
inline f32 fabsf(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm { ps_abs x, x }
#else // clang-format on
    x = __builtin_fabsf(x);
#endif
    return x;
}

#endif
