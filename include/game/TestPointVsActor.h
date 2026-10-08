#ifndef _GAME_TESTPOINTVSACTOR
#define _GAME_TESTPOINTVSACTOR

#include <dolphin/types.h>

/* Tests the point `pos` against `node` for the
 * actor `self`, within `threshold`; returns non-zero on a hit. Not yet
 * decompiled (0x800B6D94). */
s32 TestPointVsActor(void *self, void *node, Vec *pos, f32 threshold);

#endif
