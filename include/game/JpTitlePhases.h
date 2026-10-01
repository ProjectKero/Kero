#ifndef _GAME_JPTITLEPHASES
#define _GAME_JPTITLEPHASES

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* The JP title screen's phase handlers, called through the table at
 * g_jpTitlePhaseHandlers with the title state, the pad and the frame time. They return
 * the phase to switch to, or -1 to stay in the current one. */
s32 UpdateJpTitleOptionsPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateJpTitleFadeToVsSetupPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateJpTitleMoviePhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateJpTitleFadeToHubPhase(void *ctx, PadSlot *pad, f32 dt);
s32 UpdateJpTitleMenuPhase(void *ctx, PadSlot *pad, f32 dt);

#endif
