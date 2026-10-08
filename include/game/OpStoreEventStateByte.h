#ifndef GAME_OPSTOREEVENTSTATEBYTE
#define GAME_OPSTOREEVENTSTATEBYTE

#include <dolphin/types.h>
#include "game/KeroVM.h"

/* Set by OpStoreEventStateByte: while nonzero, stroke play ticks its scene
 * through the shared per-actor-event tick instead of TickChampionSceneFrame. */
extern u8 g_useEventTick;

void OpStoreEventStateByte(KeroFiber *unused, void *endRaw);

#endif
