#ifndef GAME_MAIN_H
#define GAME_MAIN_H

#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/DvdDriveStatusThread.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/game.h"
#include "game/GameStates.h"

void PollForResetOrDiscError(s32 dvdState);
void *DvdDriveStatusThreadMain(DvdDriveStatusThreadState *state);
void ShowDiscErrorMessage(s32 code);

#endif
