#ifndef _GAME_MAYBERESETACTORMANAGER
#define _GAME_MAYBERESETACTORMANAGER

#include <dolphin/types.h>

/* Real signature confirmed by its own definition (src/game/
 * MaybeResetActorManager.c): void*, not s32 - this declaration was simply
 * stale. */
void MaybeResetActorManager(void *actorManager);

#endif
