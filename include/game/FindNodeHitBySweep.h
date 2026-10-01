#ifndef GAME_FINDNODEHITBYSWEEP_H
#define GAME_FINDNODEHITBYSWEEP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether a sweep from `from` to `to`, `radius` thick, touches any collision
 * node near `self`; the first node touched goes to `hitNode`. */
s32 FindNodeHitBySweep(Actor *self, Actor **hitNode, Vec *from, Vec *to, f32 radius);

#endif
