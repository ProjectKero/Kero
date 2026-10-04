#ifndef _GAME_TESTSEGMENTVSFACENODE
#define _GAME_TESTSEGMENTVSFACENODE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SweepQueryContext.h"
#include "game/ShapeRecord.h"

/* Tests the segment in `rec` against `node`'s face mesh, or against
 * `shape` (one of its shape table entry's face meshes) when given. */
s32 TestSegmentVsFaceNode(SweepQueryContext *rec, Actor *node, ShapeRecord *shape);

#endif
