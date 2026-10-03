#ifndef _GAME_GAMESTATES_3
#define _GAME_GAMESTATES_3

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"

/* A run of UV rects: `count` FloatUvUvCorners starting at `rects`. The
 * Champion HUD's banner states draw them (game/ChampionDraw.c holds the
 * per-language lists next to the rect tables they point into). */
typedef struct UvRectList {
    FloatUvUvCorners *rects;
    s32 count;
} UvRectList;

/* The Champion HUD layout (game/ChampionDraw.c). */
extern FloatUvRect g_shotMeterRects[4];
extern FloatUvRect g_hudRects[34];
extern FloatUvRect g_characterIconRects[20];
extern FloatUvRect g_frogPortraitRects[8];
/* [6 languages][5-byte row] byte table (the DrawScrollingNameBannerPair
 * `g_nameBannerQuadCounts[lang*5 + idx]` read) + 2 trailing pad bytes; kept 32 bytes so the
 * float table below stays u32-aligned. */
extern u8 g_nameBannerQuadCounts[32];
/* Six screen rects (position + UV corners), directly before g_levelBoxUvRects. */
extern FloatUvRect g_bonusCounterRects[6];
extern FloatUvRect g_levelBoxUvRects[2];
extern FloatUvRect g_championBlinkRects[9];

#endif
