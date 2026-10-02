#ifndef GAME_TICKSCORECARDSTATE_H
#define GAME_TICKSCORECARDSTATE_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/ScorecardContext.h"

void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames, TexturedRect *rects);

#endif
