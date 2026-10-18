#ifndef GAME_ADDFROZOBONUSBUBBLE_H
#define GAME_ADDFROZOBONUSBUBBLE_H

#include <dolphin/types.h>
#include "game/Actor.h"

void AddFrozoBonusBubble(struct Actor *actor, struct Actor *bubble);
Actor *SpawnFrozo(Actor *model);

#endif
