#ifndef _GAME_RESETSCENE
#define _GAME_RESETSCENE

#include <dolphin/types.h>

/* Real signature confirmed by its own definition (src/game/
 * ResetScene.c): void*, not s32 - this declaration was simply
 * stale. */
void ResetScene(void *scene);

#endif
