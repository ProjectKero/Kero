#ifndef _GAME_FABSF
#define _GAME_FABSF

#include <dolphin/types.h>

/* Standalone (non-inlined) fabsf - see game/fabsf.c's own doc comment
 * for why MWCC's __fabsf intrinsic can't be used at its 1 real caller
 * (game/FindNearestOctreeNode.c). `register` on the definition's own
 * parameter is an MWCC asm-function requirement, not part of the real
 * call signature. */
f32 fabsf(f32 x);

#endif
