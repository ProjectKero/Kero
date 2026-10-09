#ifndef GAME_SCORECARD_H
#define GAME_SCORECARD_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/ScorecardContext.h"

void UpdateScorecardState(s32 elapsedFrames);

/* The scorecard screen's quads. */
extern TexturedRect g_scorecardRankingBackdropRect;
extern TexturedRect g_scorecardHeadToHeadBackdropRect;
extern TexturedRect g_scorecardPortraitRects[20];
extern TexturedRect g_scorecardHeadToHeadPanelRect;
extern TexturedRect g_scorecardHeadToHeadRects[7];
extern TexturedRect g_scorecardRankingRowRect;
extern TexturedRect g_scorecardRankingRects[18];
extern TexturedRect g_scorecardTieBannerRect;

void DrawScorecardRanking(ScorecardContext *ctx);
void DrawScorecardHeadToHead(ScorecardContext *ctx);
void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames);
void ExitScorecardState(void);
void InitScorecardState(void);

#endif
