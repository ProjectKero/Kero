#ifndef _GAME_FN_800AFC50
#define _GAME_FN_800AFC50

#include <dolphin/types.h>

/**
 * Real signature derived purely from ground-truth disasm at its only known
 * caller (game/fn_8001267C.c): a single opaque in/out scratch buffer.
 *
 * Real layout (confirmed via full instruction cross-check, NOT the
 * caller's own placeholder-sized `u8 buf[0x28]` local - this function
 * writes as far as `buf+0x40`, past that declared size; the caller never
 * reads those bytes back so this is harmless in practice, matching
 * retail's own real stack layout at that call site):
 *  - `buf+0x0`: input `CollisionNode *` (read-only, never overwritten)
 *  - `buf+0x4/0x8/0xc`: input world-space query point (Vec3, read-only)
 *  - `buf+0x10/0x14/0x18/0x1c`: scratch - the query point transformed into
 *    `node`'s own local space (x/y/z/pad)
 *  - `buf+0x1c` OR `buf+0x24`: output world-space hit Y (see return value)
 *  - `buf+0x34/0x38/0x3c`: output - winning face's plane-normal Vec3 (raw
 *    word copy)
 *  - `buf+0x40`: output - winning face's index within the shape's face list
 *
 * Returns 0 (no hit - either outside the node's local XZ AABB, the node's
 * shape has no real face data, or every face's point-in-polygon test
 * failed), 1 (hit at-or-below the query point's own Y - writes the hit Y
 * to `buf+0x24`), or 2 (hit strictly above the query point's own Y -
 * writes the hit Y to `buf+0x1c`).
 */
s32 fn_800AFC50(void *buf);

#endif
