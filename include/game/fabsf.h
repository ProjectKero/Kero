#ifndef _GAME_FABSF
#define _GAME_FABSF

// IWYU pragma: always_keep

#include <dolphin/types.h>

/* |x| as a single ps_abs. Inlined everywhere except the deepest recursion
 * level of FindNearestCourseMeshNode (game/CourseMeshCollision.c), which calls an
 * out-of-line copy in that file.
 */
inline f32 fabsf(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm { ps_abs x, x }
#else // clang-format on
    x = __builtin_fabsf(x);
#endif
    return x;
}

#endif
