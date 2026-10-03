#ifndef _GAME_TESTSEGMENTVSFACENODE
#define _GAME_TESTSEGMENTVSFACENODE

#include <dolphin/types.h>
#include "game/SweepQueryContext.h"
#include "game/ShapeRecord.h"

/* Tests a segment vs a collision face mesh - see
 * game/TestNodeCollisionCluster.c's own doc comment. */
s32 TestSegmentVsFaceNode(SweepQueryContext *rec, void *node, ShapeRecord *shape);

#endif
