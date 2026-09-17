#ifndef _GAME_FN_80007B88
#define _GAME_FN_80007B88

#include <dolphin/types.h>

/* Real 2-arg (ctx, actorManager) signature confirmed via ground-truth
 * disasm at its sole known call site (game/LevelStateUpdateAttractMode.c),
 * same shape as the address-neighboring DispatchPlayerSubObjectsByKind/fn_8000759C. */
void fn_80007B88(void *ctx, s32 actorManager);

#endif
