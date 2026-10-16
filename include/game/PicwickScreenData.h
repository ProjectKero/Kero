#ifndef _GAME_PICWICKSCREENDATA
#define _GAME_PICWICKSCREENDATA

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The Picwick screen's tables (game/PicwickScreen.c's .data, in this order). */
/* A screen position on the Picwick grid. */
typedef struct PicwickPoint {
    u16 x;
    u16 y;
} PicwickPoint;

/* Where the Picwick screen's icons sit: the 18 inventory items, the 5
 * stocked items, the 3 tabs, the 3 party frogs and the frog grid. */
typedef struct PicwickLayout {
    PicwickPoint items[18]; /* 0x00 */
    PicwickPoint stock[5];  /* 0x48 */
    PicwickPoint tabs[3];   /* 0x5C */
    PicwickPoint party[3];  /* 0x68 */
    PicwickPoint frogs[15]; /* 0x74: a 5 x 3 grid; the last two go unused */
} PicwickLayout;

extern PicwickLayout g_picwickLayout;

/* The OPTIONS tab's six button icons (indices from g_picwickFrameRects[0x5B])
 * per controller layout. */
extern u8 g_picwickControllerIcons[3][6];

#endif
