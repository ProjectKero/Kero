#ifndef _GAME_COLLECTACTORSALONGSWEEP
#define _GAME_COLLECTACTORSALONGSWEEP

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/**
 * Collects every Actor within `threshold` of the segment from
 * `actor`'s own cached position to `*pos`, spliced into a singly-linked
 * result list via each node's own `resultNext` field. See
 * src/game/CollectActorsAlongSweep.c's own doc comment for the real behavior.
 */
Actor *CollectActorsAlongSweep(void *actor, Vec *pos, f32 threshold);

#endif
