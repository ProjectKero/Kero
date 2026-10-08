#ifndef GAME_BINDSWITCHFIRSTTEXTURE
#define GAME_BINDSWITCHFIRSTTEXTURE

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pre-draw callback of the linked actors (see game/SwitchList.h): binds the mode's texture. */
BOOL BindSwitchFirstTexture(Actor *node, void *item);

#endif
