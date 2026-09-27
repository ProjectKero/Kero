#ifndef GAME_FN_8003268C_H
#define GAME_FN_8003268C_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Real call shape
 * `fn_8003268C(void *)` confirmed at 2 known call sites:
 * game/sweep/sweep_80032930.c (a permanently-installed completion
 * callback, invoked indirectly through a stored function pointer, not
 * called directly there) and game/ConfigureActorSubStateEffect.c
 * (direct `bl`). */
s32 fn_8003268C(void *arg0);

#endif
