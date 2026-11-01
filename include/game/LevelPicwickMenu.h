#ifndef GAME_LEVELPICWICKMENU_H
#define GAME_LEVELPICWICKMENU_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/DrawQuad.h"

struct LevelPicwickMenuState;
struct LevelData;

void ApplyCustomizationEntry(struct LevelPicwickMenuState *menu, void *entry, struct LevelData *level);

/* Draws one marker of the attract-mode throw board at `pos` (a pair of
 * approach integrators: x at pos[0], y at pos[4]). */
typedef void (*PicwickMenuDrawFn)(void *ctx, f32 *pos, f32 boardW, f32 boardH, f32 depth);

/* DrawLevelPicwickMenu draws every marker's background first,
 * then binds the texture and draws the foregrounds. */
typedef struct PicwickMenuDrawEntry {
    PicwickMenuDrawFn drawForeground;
    PicwickMenuDrawFn drawBackground;
} PicwickMenuDrawEntry;

extern PicwickMenuDrawEntry g_picwickMenuDraws[8];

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

s32 UpdateLevelPicwickMenu(LevelData *ctx, PadSlot *pad, f32 dt);

void DrawLevelPicwickMenu(struct LevelPicwickMenuState *screen);

void TickLevelPicwickMenuApproachValues(struct LevelPicwickMenuState *screen, f32 dt);

void StartLevelPicwickMenu(struct LevelPicwickMenuState *screen);

void OpenLevelPicwickFrogList(struct LevelPicwickMenuState *screen);

void OpenLevelPicwickItemList(struct LevelPicwickMenuState *screen);

/* `screen` is not read; every caller passes its level's in-level Picwick menu. */
void CopyPlayerCustomization(struct LevelPicwickMenuState *screen);

/* `sub` is the in-level Picwick menu record at ctx+0x808, see ResetLevelPicwickMenuLayout. */
void InitLevelPicwickMenu(struct LevelPicwickMenuState *screen);

/* The in-level Picwick menu's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that StartLevelPicwickMenu and the ResetLevelPicwickMenuLayoutPhase
 * functions set up. */
void ResetLevelPicwickMenuLayout(struct LevelPicwickMenuState *screen);

/* The pieces of the marker frames drawn through g_picwickMenuDraws; defined in
 * game/LevelPicwickMenu.c.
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
