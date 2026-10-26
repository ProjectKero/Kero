#ifndef GAME_SOUNDTESTSTATECLUSTER_H
#define GAME_SOUNDTESTSTATECLUSTER_H

#include <dolphin/types.h>
#include "game/SoundTestState.h"

void UpdateSoundTestState(s32 elapsedFrames);

void UpdateSoundTestSelection(SoundTestState *state, s32 elapsedFrames);
void ExitSoundTestState(void);
void InitSoundTestState(void);

#endif
