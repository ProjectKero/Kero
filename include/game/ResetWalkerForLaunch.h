#ifndef GAME_FN_80022108
#define GAME_FN_80022108

#include <dolphin/types.h>
#include "game/Actor.h"

/* Every caller passes 0 for `flag` (1 would fire event 9 instead of 10); the
 * two floats go to the sub-record at extraData+0x110. */
void ResetWalkerForLaunch(Actor *actor, s32 flag, f32 arg2, f32 arg3);

#endif
