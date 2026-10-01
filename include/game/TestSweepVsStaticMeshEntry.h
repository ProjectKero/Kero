#ifndef GAME_TESTSWEEPVSSTATICMESHENTRY_H
#define GAME_TESTSWEEPVSSTATICMESHENTRY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/SweepQueryContext.h"

/* Tests the sweep in `ctx` against the static mesh records of the render slot
 * `node`, whose model is `model`. */
s32 TestSweepVsStaticMeshEntry(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *model);

#endif
