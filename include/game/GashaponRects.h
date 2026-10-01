#ifndef GAME_GASHAPONRECTS_H
#define GAME_GASHAPONRECTS_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The Gashapon screen's quads, in the .data of game/sweep_data/sweep_data_8016A5F8.c.
 * The first array is the panel and runs on over the whole atlas; the second
 * is the atlas itself (the digits from index 5), 6 entries on. */
extern TexturedRect lbl_8016C628[0x2D];
extern TexturedRect lbl_8016C688[0x27];

#endif
