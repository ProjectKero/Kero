#ifndef GAME_SCORECARDSTATEUPDATE_H
#define GAME_SCORECARDSTATEUPDATE_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void UpdateScorecardState(s32 elapsedFrames);

/* The scorecard screen's quads, in the .data of game/sweep_data/sweep_data_8016C628.c. */
extern TexturedRect g_scorecardRects[0x32];

#endif
