#ifndef GAME_THROWRESULT_H
#define GAME_THROWRESULT_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/DrawQuad.h"

/* Draws one marker of the attract-mode throw board at `pos` (a pair of
 * approach integrators: x at pos[0], y at pos[4]). */
typedef void (*ThrowMarkerDrawFn)(void *ctx, f32 *pos, f32 boardW, f32 boardH, f32 depth);

/* DrawAttractModeThrowMarkerBoard draws every marker's background first,
 * then binds the texture and draws the foregrounds. */
typedef struct ThrowMarkerEntry {
    ThrowMarkerDrawFn drawForeground;
    ThrowMarkerDrawFn drawBackground;
} ThrowMarkerEntry;

extern ThrowMarkerEntry g_throwMarkerDraws[8];

void DrawAlphaBlendedOffsetQuad(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawOffsetQuadWithScroll(void *arg, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawWindowFrame(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);

void DrawWindowFrameBackground(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);

void DrawSplitFrameForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawSplitFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawWideFrameForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawWideFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawFrameWithIconUnlessOne(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawFrameWithIconWhenSet(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawSmallFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawStackedPanelForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

void DrawStackedPanel(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth);

s32 UpdateSuddenDeathThrowResult(LevelData *ctx, PadSlot *pad, f32 dt);

void DrawAttractModeThrowMarkerBoard(struct ThrowResultScreen *screen);

void TickThrowResultApproachValues(struct ThrowResultScreen *screen, f32 dt);

void StartThrowResultScreen(struct ThrowResultScreen *screen);

void OpenThrowResultFrogList(struct ThrowResultScreen *screen);

void OpenThrowResultItemList(struct ThrowResultScreen *screen);

/* `screen` is not read; every caller passes its level's throw result screen. */
void CopyPlayerCustomization(struct ThrowResultScreen *screen);

/* `sub` is the throw-result screen record at ctx+0x808, see ResetThrowResultBoardLayout. */
void InitThrowResultScreen(struct ThrowResultScreen *screen);

/* The throw-result screen's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that StartThrowResultScreen and the ResetThrowResultLayoutPhase
 * functions set up. */
void ResetThrowResultBoardLayout(struct ThrowResultScreen *screen);

/* The pieces of the marker frames drawn through g_throwMarkerDraws; defined in
 * game/ThrowResult.c.
 * Each frame is a short run of rectangles: caps and a strip, placed from the
 * frame's origin. */
extern TexturedRect g_stackedPanelRects[2];

extern TexturedRect g_stackedPanelForegroundRect;

extern TexturedRect g_smallFrameRects[3];

extern TexturedRect g_iconFrameRects[3];

extern TexturedRect g_frameIconsWhenSet[2];

extern TexturedRect g_frameIconsUnlessOne[2];

extern TexturedRect g_wideFrameRects[3];

extern TexturedRect g_wideFrameForegroundRects[2];

extern TexturedRect g_splitFrameRects[6];

extern TexturedRect g_splitFrameForegroundRects[10];

#endif
