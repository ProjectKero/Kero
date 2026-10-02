#ifndef GAME_STEPROOTMOTIONONGROUND_H
#define GAME_STEPROOTMOTIONONGROUND_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* Moves `actor` by its animation's root motion and settles it on the ground;
 * returns 1 when it is on a slope steep enough to slide down. */
s32 StepRootMotionOnGround(Actor *actor, RenderSlotExtraData *obj, f32 dt);

#endif
