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

#endif
