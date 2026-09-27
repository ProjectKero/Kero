#ifndef GAME_FN_80007310_H
#define GAME_FN_80007310_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Real call shape
 * (a, self, obj) confirmed at its sole known caller,
 * game/fn_800114F4.c: fn_80007310(g_levelData+0x7C0, anim, extraData) -
 * same (a, self, obj) triple game/fn_800071FC.h's own fn_800071FC
 * takes, called with the exact same 3 live values one branch later in
 * that same function. */
void fn_80007310(void *a, void *self, void *obj);

#endif
