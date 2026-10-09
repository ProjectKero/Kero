#ifndef GAME_FINDGROUNDHEIGHTWITHOCTREE_H
#define GAME_FINDGROUNDHEIGHTWITHOCTREE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

struct Actor;

struct RenderSlotExtraData;

/* The hit position FindGroundHeightWithOctree found when it returns 5. */
extern Vec *g_groundHitPosition;

#endif
