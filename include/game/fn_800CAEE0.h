#ifndef _GAME_FN_800CAEE0
#define _GAME_FN_800CAEE0

#include <dolphin/types.h>
#include <dolphin/vec.h>

/**
 * Ground/ledge-probe search helper - part of the same family as
 * game/fn_800C98EC.c/game/fn_800CA24C.h, called from game/fn_80011BA8.c
 * against `g_actorManager->field0x1C`'s collision context. See
 * src/game/fn_800CAEE0.c's own doc comment for the real behavior.
 */
s32 fn_800CAEE0(void *ctx, void *candidate, Vec *ptA, Vec *ptB, f32 *outDist);

#endif
