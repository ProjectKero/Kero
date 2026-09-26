#ifndef GAME_PICWICKSTATE_H
#define GAME_PICWICKSTATE_H

#include <dolphin/types.h>

/* The Picwick screen's 0x7F4-byte state, allocated by MaybeInitPicwickState
 * and freed by ExitPicwickState; NULL otherwise. */
extern void *g_picwickState;

#endif
