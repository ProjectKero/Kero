#ifndef GAME_SCORECARD_H
#define GAME_SCORECARD_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/ScorecardContext.h"

void UpdateScorecardState(s32 elapsedFrames);

/* The scorecard screen's quads. */
extern TexturedRect g_scorecardRects[0x32];

void DrawScorecardRanking(ScorecardContext *ctx);
void DrawScorecardHeadToHead(ScorecardContext *ctx);
void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames, TexturedRect *rects);
void ExitScorecardState(void);
void InitScorecardState(void);

#endif
