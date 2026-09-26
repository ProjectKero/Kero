#ifndef _GAME_MAYBERESETACTORMANAGER
#define _GAME_MAYBERESETACTORMANAGER

#include <dolphin/types.h>

/* Real signature confirmed by its own definition (src/game/
 * MaybeResetScene.c): void*, not s32 - this declaration was simply
 * stale. */
void MaybeResetScene(void *scene);

#endif
