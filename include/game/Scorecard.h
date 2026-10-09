#ifndef GAME_SCORECARD_H
#define GAME_SCORECARD_H

#include <dolphin/types.h>
#include "game/ScorecardContext.h"
#include "game/DrawQuad.h"

void DrawScorecardRanking(ScorecardContext *ctx);
void DrawScorecardHeadToHead(ScorecardContext *ctx);
void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames, TexturedRect *rects);
void ExitScorecardState(void);
void InitScorecardState(void);

#endif
