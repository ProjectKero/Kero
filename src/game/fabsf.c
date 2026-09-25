#include <dolphin/types.h>
#include "game/fabsf.h"

/**
 * @note Address: 0x800CB3F4
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Standalone (non-inlined) `fabsf`. Called from a box/point distance-check
 * routine (game/FindNearestOctreeNode.c, a recursive octree nearest-node search)
 * via `bl` rather than being inlined, so it exists as a real out-of-line
 * function in this build.
 */
asm float fabsf(register float x) {
    nofralloc
    ps_abs f1, f1
    blr
}
