#ifndef GAME_DRAWDENTEDSHAPEPRIMITIVE_H
#define GAME_DRAWDENTEDSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* DrawDepthSortedDraws' render-kind 2 handler: a code-6 actor's primitive,
 * dented where the player stands on it. */
void DrawDentedShapePrimitive(Actor *node, void *item);

#endif
