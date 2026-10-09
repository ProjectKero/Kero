#ifndef _GAME_RESULTSPHASES
#define _GAME_RESULTSPHASES

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/ResultsScreenContext.h"

/* The results screen's substate handlers, called through g_resultsPhaseHandlers
 * with the screen's context, the port-0 pad and the frame time. Each returns
 * the phase to switch to, or -1 to stay. */
typedef s32 (*ResultsPhaseHandler)(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

extern ResultsPhaseHandler g_resultsPhaseHandlers[8];

#endif
