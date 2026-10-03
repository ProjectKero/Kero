#ifndef GAME_BINDLINKEDFIRSTTEXTURE
#define GAME_BINDLINKEDFIRSTTEXTURE

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pre-draw callback of the linked actors (see game/LinkedActorList.h): binds the mode's texture. */
BOOL BindLinkedFirstTexture(Actor *node, void *item);

#endif
