#ifndef _GAME_DRAWPICWICKSCREENFRAME
#define _GAME_DRAWPICWICKSCREENFRAME

#include <dolphin/types.h>

struct PicwickScreen;

/* Picwick's own (game state 4) real top-level per-frame draw dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState.
 * See src/game/DrawPicwickScreenFrame.c for the full writeup. */
void DrawPicwickScreenFrame(struct PicwickScreen *state);

#endif
