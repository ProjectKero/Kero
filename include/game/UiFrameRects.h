#ifndef _GAME_UIFRAMERECTS
#define _GAME_UIFRAMERECTS

#include "game/DrawQuad.h"

/* The pieces of the menu frames drawn through the sweep_data function table
 * (game/sweep_data/fn_8006C*.c); defined in game/sweep_data/sweep_data_8016B678.c.
 * Each frame is a short run of rectangles: caps and a strip, placed from the
 * frame's origin. */
extern TexturedRect lbl_8016BE88[2];
extern TexturedRect lbl_8016BEA8;
extern TexturedRect lbl_8016BEB8[3];
extern TexturedRect lbl_8016BEE8[3];
extern TexturedRect lbl_8016BF18[2];
extern TexturedRect lbl_8016BF38[2];
extern TexturedRect lbl_8016BF58[3];
extern TexturedRect lbl_8016BF88[2];
extern TexturedRect lbl_8016BFA8[6];
extern TexturedRect lbl_8016C008[2];

#endif
