#ifndef _GAME_COLLECTACTORSALONGSWEEP
#define _GAME_COLLECTACTORSALONGSWEEP

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Collects every actor within `threshold` of the segment from `actor`'s
 * position to `*pos`, spliced into a list through resultNext. */
Actor *CollectActorsAlongSweep(Actor *actor, Vec *pos, f32 threshold);

#endif
