#ifndef _GAME_TESTPOINTVSCOLLISIONNODE
#define _GAME_TESTPOINTVSCOLLISIONNODE

#include <dolphin/types.h>

/* Tests the point `outPos` (a Vec, despite the name) against `node` for the
 * actor `self`, within `threshold`; returns non-zero on a hit. Not yet
 * decompiled (0x800B6D94). */
s32 TestPointVsCollisionNode(void *self, void *node, void *outPos, f32 threshold);

#endif
