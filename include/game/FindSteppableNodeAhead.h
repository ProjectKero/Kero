#ifndef GAME_FINDSTEPPABLENODEAHEAD_H
#define GAME_FINDSTEPPABLENODEAHEAD_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Looks for a steppable collision node in front of the actor, up to `reach`
 * ahead; the last one found goes to its extra data's supportNode. Returns
 * whether there is one. */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach);

#endif
