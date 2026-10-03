#ifndef _GAME_PICWICKSCREENDATA
#define _GAME_PICWICKSCREENDATA

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The Picwick screen's tables (game/PicwickScreen.c's .data, in this order). */
extern u16 g_picwickGridPos[0x62];             /* x/y pairs of the grid entries, then the per-controller icon layouts */
extern TexturedRect g_picwickFrameRects[102];  /* panel, headers and the frog tab's style rectangles */
extern TexturedRect g_picwickTabRects[45];     /* tab strip, fade overlays and badges */
extern TexturedRect g_picwickBadgeRects[18];

#endif
