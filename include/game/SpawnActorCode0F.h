#ifndef GAME_SPAWNACTORCODE0F_H
#define GAME_SPAWNACTORCODE0F_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Creates an actor of kind `kind` (0, 1 or 2) at `pos`'s position with the
 * orientation and flags of `source`; `scale` is its scale. */
Actor *SpawnActorCode0F(s32 kind, Actor *pos, Actor *source, f32 scale);

#endif
