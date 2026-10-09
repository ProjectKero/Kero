#ifndef GAME_SOUNDTESTSTATECLUSTER_H
#define GAME_SOUNDTESTSTATECLUSTER_H

#include <dolphin/types.h>
#include "game/SoundTestState.h"

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `UpdateXState(s32 elapsedFrames)` convention (see
 * e.g. game/UpdateHolePreviewState.c). */
void UpdateSoundTestState(s32 elapsedFrames);

void UpdateSoundTestSelection(SoundTestState *soundTestState, s32 elapsedFrames);
void ExitSoundTestState(void);
void InitSoundTestState(void);

#endif
