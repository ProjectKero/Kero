#ifndef GAME_GASHAPONRECTS_H
#define GAME_GASHAPONRECTS_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The Gashapon screen's quads, defined in game/Gashapon.c.
 * The first array is the panel and runs on over the whole atlas; the second
 * is the atlas itself (the digits from index 5), 6 entries on. */
extern TexturedRect g_gashaponPanelRects[6];
extern TexturedRect g_gashaponRects[0x27];

#endif
