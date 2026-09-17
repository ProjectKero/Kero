#ifndef _GAME_FN_8005B4A8
#define _GAME_FN_8005B4A8

#include <dolphin/types.h>

/* The Picwick screen's (game state 4) real outer per-catch-up-frame loop
 * - called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * as `UpdatePicwickScreenFrame(lbl_8029C0C0, arg)`. See src/game/UpdatePicwickScreenFrame.c for the
 * full writeup. */
void UpdatePicwickScreenFrame(void *state, s32 frames);

#endif
