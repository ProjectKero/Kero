#ifndef GAME_DRAWPULLEDSHAPEPRIMITIVE_H
#define GAME_DRAWPULLEDSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* DrawDepthSortedDraws' render-kind 1 handler: a code-6 actor's primitive,
 * bent toward the player pulling it. */
void DrawPulledShapePrimitive(Actor *node, void *item);

#endif
