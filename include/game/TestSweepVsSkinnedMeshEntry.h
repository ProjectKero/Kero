#ifndef GAME_TESTSWEEPVSSKINNEDMESHENTRY_H
#define GAME_TESTSWEEPVSSKINNEDMESHENTRY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/SweepQueryContext.h"

/* Tests the sweep in `ctx` against the skinned mesh records of the render slot
 * `node`, whose model is `model`. */
s32 TestSweepVsSkinnedMeshEntry(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *model);

#endif
