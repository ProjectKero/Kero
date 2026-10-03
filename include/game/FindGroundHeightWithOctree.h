#ifndef GAME_FN_80011944
#define GAME_FN_80011944

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 FindGroundHeightWithOctree(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *heightOut, Actor **hitOut);

/* The hit position FindGroundHeightWithOctree found when it returns 5. */
extern Vec *g_groundHitPosition;

#endif
