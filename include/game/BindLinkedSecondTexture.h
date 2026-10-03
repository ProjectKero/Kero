#ifndef GAME_BINDLINKEDSECONDTEXTURE
#define GAME_BINDLINKEDSECONDTEXTURE

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pre-draw callback of the linked actors (see game/LinkedActorList.h): binds the mode's texture. */
BOOL BindLinkedSecondTexture(Actor *node, void *item);

#endif
