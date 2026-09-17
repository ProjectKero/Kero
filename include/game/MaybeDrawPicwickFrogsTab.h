#ifndef _GAME_MAYBEDRAWPICWICKFROGSTAB
#define _GAME_MAYBEDRAWPICWICKFROGSTAB

#include <dolphin/types.h>

/* Picwick's own FROGS-tab draw half - see src/game/MaybeDrawPicwickFrogsTab.c
 * for the full writeup. Called from DrawPicwickScreenFrame (game/DrawPicwickScreenFrame.c, now
 * decompiled - game/PicwickState_2.c's UpdatePicwickState -> DrawPicwickScreenFrame)
 * only while the tab's own crossfade byte at `state+0x20` is nonzero, the
 * SAME gate byte this function reads again internally to build its own
 * text colors. */
void MaybeDrawPicwickFrogsTab(void *state);

#endif
