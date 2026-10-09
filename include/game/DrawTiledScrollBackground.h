#ifndef GAME_DRAWTILEDSCROLLBACKGROUND_H
#define GAME_DRAWTILEDSCROLLBACKGROUND_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void DrawTiledScrollBackground(TexturedRect *uv, s32 depth, s32 span, s32 tileW, s32 tileH);
void DrawFullscreenGradientQuad(s32 colorTop, s32 colorBottom);

#endif
