#ifndef _GAME_FN_800CB750
#define _GAME_FN_800CB750

#include <dolphin/types.h>
#include <dolphin/vec.h>

/**
 * Ground/ledge-probe search helper - part of the same family as
 * game/fn_800C98EC.c/game/fn_800CAEE0.c, called from game/fn_80011BA8.c
 * against `g_actorManager->field0x1C`'s collision context. See
 * src/game/fn_800CB750.c's own doc comment for the real behavior.
 */
s32 fn_800CB750(void *ctx, void *candidate, Vec *ptA, f32 *outVal);

#endif
