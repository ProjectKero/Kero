#ifndef _GAME_PICKWICKSCREENDATA
#define _GAME_PICKWICKSCREENDATA

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The Picwick screen's .data block (0x8016A868, 0xB14 bytes): the tab and
 * item grid positions followed by the quad rectangles the screen draws.
 * One object, so every user addresses it from a single base. */
typedef struct PicwickScreenData {
    u16 gridPos[0x62];          /* 0x000 - x/y pairs of the grid entries, 4 bytes apiece */
    TexturedRect frame[102];    /* 0x0C4 - panel, headers and the frog tab's style rectangles */
    TexturedRect tabs[45];      /* 0x724 - tab strip, fade overlays and badges */
    TexturedRect badges[18];    /* 0x9F4 */
} PicwickScreenData;

extern PicwickScreenData lbl_8016A868;

/* The same memory by the symbols retail also names, for the draw functions
 * that address the tables separately instead of off the block's base:
 * lbl_8016A92C is lbl_8016A868.frame, lbl_8016AF8C its .tabs, lbl_8016B25C
 * its .badges. */
extern TexturedRect lbl_8016A92C[102];
extern TexturedRect lbl_8016AF8C[45];
extern TexturedRect lbl_8016B25C[18];

#endif
