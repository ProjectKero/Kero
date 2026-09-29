#ifndef GAME_FN_80011944
#define GAME_FN_80011944

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

s32 fn_80011944(void *actor, void *obj, f32 *heightOut, CollisionNode **hitOut);

/* The hit position fn_80011944 found when it returns 5. */
extern Vec *lbl_8029C088;

#endif
