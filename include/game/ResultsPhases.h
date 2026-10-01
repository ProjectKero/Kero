#ifndef _GAME_RESULTSPHASES
#define _GAME_RESULTSPHASES

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* The results screen's substate handlers, called through g_resultsPhaseHandlers
 * with the screen's context, the port-0 pad and the frame time. Each returns
 * the phase to switch to, or -1 to stay. */
s32 UpdateResultsPopupPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateResultsTallyPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateResultsDigitRollPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateResultsDigitRevealPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateResultsFadeOutPhase(void *ctx, PadSlot *pad, f32 dt);

#endif
