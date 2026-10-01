#ifndef GAME_TESTSWEEPVSSTATICMESHENTRY_H
#define GAME_TESTSWEEPVSSTATICMESHENTRY_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/SweepQueryContext.h"

/* Tests the sweep in `ctx` against the static mesh records of the render slot
 * `node`, whose model is `model`. */
s32 TestSweepVsStaticMeshEntry(SweepQueryContext *ctx, CollisionNode *node, ParsedBlobHeader *model);

#endif
