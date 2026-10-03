#ifndef GAME_FN_80087968
#define GAME_FN_80087968

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pre-draw callback of the linked actors (see game/LinkedActorList.h): binds the mode's texture. */
BOOL fn_80087968(Actor *node, void *item);

#endif
