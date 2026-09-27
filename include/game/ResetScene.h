#ifndef _GAME_RESETACTORMANAGER
#define _GAME_RESETACTORMANAGER

#include <dolphin/types.h>

/* Real signature confirmed by its own definition (src/game/
 * ResetScene.c): void*, not s32 - this declaration was simply
 * stale. */
void ResetScene(void *scene);

#endif
