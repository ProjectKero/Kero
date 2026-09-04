#ifndef _GAME_DRAWTILEDSCROLLBACKGROUND
#define _GAME_DRAWTILEDSCROLLBACKGROUND

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void MaybeDrawTiledScrollBackground(TexturedRect *uv, s16 depth, s32 span, s32 tileW, s32 tileH);

#endif
