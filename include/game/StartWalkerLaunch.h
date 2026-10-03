#ifndef GAME_STARTWALKERLAUNCH_H
#define GAME_STARTWALKERLAUNCH_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Starts a sweep for `actor` heading along `dir`: ResetWalkerForLaunch's sibling that
 * takes a direction instead of two floats. Returns 1 when the sweep set up. */
/* `angle` is never read by the body, but the one caller (the Blizzard
 * Monster's swirl state) computes it into f2 before the call. */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed, f32 angle);

#endif
