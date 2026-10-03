#ifndef _GAME_DRAWALTSHAPEPRIMITIVE
#define _GAME_DRAWALTSHAPEPRIMITIVE

#include <dolphin/types.h>
#include "game/Actor.h"

/* Real canonical signature is 3-arg - the function is a total no-op
 * regardless, but its sole real caller (game/RenderSlotItems.c)
 * genuinely sets up 3 real (non-garbage) arguments before calling it,
 * the widest available evidence for its true historical signature. */
void DrawAltShapePrimitive(Actor *node, void *item, void *vertices);

#endif
