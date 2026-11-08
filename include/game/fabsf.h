#ifndef _GAME_FABSF
#define _GAME_FABSF

// IWYU pragma: always_keep

#include <dolphin/types.h>

/* |x| as a single ps_abs. Inlined everywhere except the deepest recursion
 * level of FindNearestCourseMeshNode (game/CourseMeshCollision.c), which calls an
 * out-of-line copy in that file.
 */
#ifdef __MWERKS__
inline f32 fabsf(register f32 x) {
    // clang-format off
    asm { ps_abs x, x }
    // clang-format on
    return x;
}
#else
#include <math.h> /* the C library's fabsf */
#endif

#endif
