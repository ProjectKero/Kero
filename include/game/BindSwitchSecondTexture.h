#ifndef GAME_BINDSWITCHSECONDTEXTURE
#define GAME_BINDSWITCHSECONDTEXTURE

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pre-draw callback of the linked actors (see game/SwitchList.h): binds the mode's texture. */
BOOL BindSwitchSecondTexture(Actor *node, void *item);

#endif
