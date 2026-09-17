#ifndef _GAME_FN_8005DD34
#define _GAME_FN_8005DD34

#include <dolphin/types.h>

/* Picwick's own (game state 4) real top-level per-frame draw dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState.
 * See src/game/DrawPicwickScreenFrame.c for the full writeup. */
void DrawPicwickScreenFrame(void *state);

#endif
