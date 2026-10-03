#ifndef _GAME_PICWICKMENUGRID
#define _GAME_PICWICKMENUGRID

#include <dolphin/types.h>

struct PicwickScreen;
#include "game/GameSystem.h"

/* The Picwick screen's (game state 4, see GAME_STATE_PICWICK) real
 * per-catch-up-frame state-machine body - called once per frame from
 * UpdatePicwickScreenFrame (game/UpdatePicwickScreenFrame.c, now decompiled - game/PicwickState_2.c's
 * UpdatePicwickState forwards to this via UpdatePicwickScreenFrame, the outer
 * pad-polling loop) as `fn_8005B898(state, state->pad0)`, i.e.
 * `UpdatePicwickMenuGrid(state, state's own cached PadSlot *)`. See
 * src/game/PicwickMenuGrid.c for the full writeup. */
void UpdatePicwickMenuGrid(struct PicwickScreen *state, PadSlot *pad);

#endif
