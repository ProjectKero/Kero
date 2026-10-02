#ifndef GAME_FN_80011944
#define GAME_FN_80011944

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 FindGroundHeightWithOctree(void *actor, void *obj, f32 *heightOut, Actor **hitOut);

/* The hit position FindGroundHeightWithOctree found when it returns 5. */
extern Vec *lbl_8029C088;

#endif
