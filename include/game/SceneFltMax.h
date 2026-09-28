#ifndef GAME_SCENEFLTMAX_H
#define GAME_SCENEFLTMAX_H

#include <dolphin/types.h>

/* FLT_MAX and -FLT_MAX from the scene TU's pool: an empty bounding box's
 * min and max, and "no ground found" for SnapActorToGroundHeight. */
extern const f32 kSceneFltMax;
extern const f32 kSceneNegFltMax;

#endif
