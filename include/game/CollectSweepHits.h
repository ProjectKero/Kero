#ifndef GAME_COLLECTSWEEPHITS_H
#define GAME_COLLECTSWEEPHITS_H

#include <dolphin/types.h>
#include "game/MotionSweep.h"

/* Collects the contacts of the sweep along `sweep->path` with the scene's
 * two collision-node lists into `sweep->contacts`, sorted. Always returns 0. */
s32 CollectSweepHits(MotionSweep *sweep);

#endif
