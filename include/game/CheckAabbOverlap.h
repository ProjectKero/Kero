#ifndef GAME_CHECKAABBOVERLAP_H
#define GAME_CHECKAABBOVERLAP_H

#include <dolphin/types.h>

/* Classic AABB-vs-AABB overlap test: `box1` is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); `otherMin`/`otherMax` are the other box's
 * min/max corners. See game/CheckAabbOverlap.c's own doc comment. */
s32 CheckAabbOverlap(f32 *box1, f32 *otherMin, f32 *otherMax);

#endif
