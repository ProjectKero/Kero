#ifndef _GAME_UIFRAMERECTS
#define _GAME_UIFRAMERECTS

#include "game/DrawQuad.h"

/* The pieces of the marker frames drawn through g_throwMarkerDraws; defined in
 * game/ThrowResult.c.
 * Each frame is a short run of rectangles: caps and a strip, placed from the
 * frame's origin. */
extern TexturedRect g_stackedPanelRects[2];
extern TexturedRect g_stackedPanelTextRect;
extern TexturedRect g_smallFrameRects[3];
extern TexturedRect g_iconFrameRects[3];
extern TexturedRect g_frameIconsWhenSet[2];
extern TexturedRect g_frameIconsUnlessOne[2];
extern TexturedRect g_wideFrameRects[3];
extern TexturedRect g_wideFrameTextRects[2];
extern TexturedRect g_splitFrameRects[6];
extern TexturedRect g_splitFrameTextRects[10];

#endif
