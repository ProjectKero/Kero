#ifndef GAME_FN_80021A18
#define GAME_FN_80021A18

#include <dolphin/types.h>
#include "game/Actor.h"

/* Starts a sweep for `actor` heading along `dir`: ResetWalkerForLaunch's sibling that
 * takes a direction instead of two floats. Returns 1 when the sweep set up. */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed);

#endif
