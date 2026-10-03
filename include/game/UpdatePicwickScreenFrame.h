#ifndef _GAME_UPDATEPICWICKSCREENFRAME
#define _GAME_UPDATEPICWICKSCREENFRAME

#include <dolphin/types.h>

struct PicwickScreen;

/* The Picwick screen's (game state 4) real outer per-catch-up-frame loop
 * - called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * as `UpdatePicwickScreenFrame(g_picwickState, arg)`. See src/game/UpdatePicwickScreenFrame.c for the
 * full writeup. */
void UpdatePicwickScreenFrame(struct PicwickScreen *state, s32 frames);

#endif
