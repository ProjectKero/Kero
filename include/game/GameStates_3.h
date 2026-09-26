#ifndef _GAME_GAMESTATES_3
#define _GAME_GAMESTATES_3

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"

extern void *lbl_80164760[];
extern u32 lbl_80164830[];
extern u32 lbl_80164988[];
/* [6 languages][5-byte row] byte table (the MaybeDrawScrollingNameBannerPair
 * `lbl_80166248[lang*5 + idx]` read) + 2 trailing pad bytes; kept 32 bytes so the
 * float table below stays u32-aligned. */
extern u8 lbl_80166248[32];
/* Six screen rects (position + UV corners), directly before lbl_801662F8. */
extern FloatUvRect lbl_80166268[6];
extern FloatUvRect lbl_801662F8[11];

#endif
