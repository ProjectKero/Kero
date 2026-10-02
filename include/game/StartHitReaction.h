#ifndef GAME_STARTHITREACTION_H
#define GAME_STARTHITREACTION_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Starts `ctx`'s hit reaction, caused by `source`. */
void StartHitReaction(Actor *ctx, Actor *source);

#endif
