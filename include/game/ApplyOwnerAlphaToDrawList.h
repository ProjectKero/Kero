#ifndef GAME_APPLYOWNERALPHATODRAWLIST_H
#define GAME_APPLYOWNERALPHATODRAWLIST_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"

/* A primitive draw callback: sets the alpha of the primitive's draw list
 * color from the node's owner and draws with it. Always returns 1. */
BOOL ApplyOwnerAlphaToDrawList(Actor *node, void *item);

#endif
