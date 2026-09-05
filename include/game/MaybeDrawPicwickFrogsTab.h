#ifndef _GAME_MAYBEDRAWPICWICKFROGSTAB
#define _GAME_MAYBEDRAWPICWICKFROGSTAB

#include <dolphin/types.h>

/* Picwick's own FROGS-tab draw half - see src/game/MaybeDrawPicwickFrogsTab.c
 * for the full writeup. Called from fn_8005DD34 (game/PicwickState_2.c's
 * MaybeUpdatePicwickState -> fn_8005DD34, itself still undecompiled -
 * out of this function's own scope) only while the tab's own crossfade
 * byte at `state+0x20` is nonzero, the SAME gate byte this function reads
 * again internally to build its own text colors. */
void MaybeDrawPicwickFrogsTab(void *state);

#endif
