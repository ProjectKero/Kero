#ifndef GAME_THROWRESULT_H
#define GAME_THROWRESULT_H

#include <dolphin/types.h>
#include "game/CopyPlayerCustomization.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/InitThrowResultScreen.h"
#include "game/ResetThrowResultBoardLayout.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/ResetThrowResultLayoutPhase2.h"
#include "game/StartThrowResultScreen.h"
#include "game/TickChannelApproachValues.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"

/* Draws one marker of the attract-mode throw board at `pos` (a pair of
 * approach integrators: x at pos[0], y at pos[4]). */
typedef void (*ThrowMarkerDrawFn)(void *ctx, f32 *pos, f32 boardW, f32 boardH, f32 depth);

/* DrawAttractModeThrowMarkerBoard draws every marker's background first,
 * then binds the text texture and draws the foregrounds. */
typedef struct ThrowMarkerEntry {
    ThrowMarkerDrawFn drawForeground;
    ThrowMarkerDrawFn drawBackground;
} ThrowMarkerEntry;

extern ThrowMarkerEntry g_throwMarkerDraws[8];
void DrawAlphaBlendedOffsetQuad(void *arg0, f32 *arg1, f32 boardW, f32 boardH, f32 depth);
void DrawOffsetQuadWithScroll(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWindowFrame(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);
void DrawWindowFrameCopy(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);
void DrawSplitFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawSplitFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWideFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWideFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawFrameWithIconUnlessOne(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawFrameWithIconWhenSet(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawSmallFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawStackedPanelText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawStackedPanel(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
s32 UpdateSuddenDeathThrowResult(LevelData *ctx, PadSlot *pad, f32 dt);
void DrawAttractModeThrowMarkerBoard(struct ThrowResultScreen *board);
void TickChannelApproachValues(struct ThrowResultScreen *board, f32 dt);
void StartThrowResultScreen(struct ThrowResultScreen *board);
void ResetThrowResultLayoutPhase2(struct ThrowResultScreen *board);
void ResetThrowResultLayoutPhase1(struct ThrowResultScreen *board);

/* `screen` is not read; every caller passes its level's throw result screen. */
void CopyPlayerCustomization(struct ThrowResultScreen *screen);

/* `sub` is the throw-result screen record at ctx+0x808, see ResetThrowResultBoardLayout. */
void InitThrowResultScreen(struct ThrowResultScreen *board);

/* The throw-result screen's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that StartThrowResultScreen and the ResetThrowResultLayoutPhase
 * functions set up. */
void ResetThrowResultBoardLayout(struct ThrowResultScreen *board);

#endif
