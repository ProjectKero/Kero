#ifndef _GAME_GAMESTATES_3
#define _GAME_GAMESTATES_3

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"

extern void *lbl_80164760[];
extern u32 lbl_80164830[];
extern u32 lbl_80164988[];
/* 176 bytes. First 30 bytes = [6 languages][5-byte row] byte table (the
 * MaybeDrawScrollingNameBannerPair `*(u8*)&lbl_80166248 + lang*5 + idx` read).
 * The trailing ~146 bytes are float-like values NOT separately accessed (no
 * symbol, no raw-address hit in the disasm) - a m2c merge artifact: this symbol
 * spans the byte table + trailing float data up to lbl_801662F8. */
extern u32 lbl_80166248[];
extern FloatUvRect lbl_801662F8[11];

#endif
