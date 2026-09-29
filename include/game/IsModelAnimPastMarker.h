#ifndef GAME_ISMODELANIMPASTMARKER_H
#define GAME_ISMODELANIMPASTMARKER_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Whether the actor's current animation (3 to 6) has reached its model's
 * marker time; -1 for any other animation. */
s32 IsModelAnimPastMarker(Actor *actor);

#endif
