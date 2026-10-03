#ifndef _GAME_TESTSEGMENTVSCAPSULENODE
#define _GAME_TESTSEGMENTVSCAPSULENODE

#include <dolphin/types.h>
#include "game/SweepQueryContext.h"

/* Tests a segment vs a Actor's own capsule shape - see
 * game/TestSegmentVsCapsuleNode.c's own doc comment. */
s32 TestSegmentVsCapsuleNode(SweepQueryContext *rec, void *node);

#endif
