#ifndef GAME_DRAWMULTILINETEXT_H
#define GAME_DRAWMULTILINETEXT_H

#include <dolphin/types.h>

void DrawMultilineText(s32 x, s32 y, s32 size, s32 lineHeight, s32 breakFlags, const char *text, s32 color);
void DrawMultilineTextWithIndent(s32 x, s32 y, s32 size, s32 lineHeight, s32 breakFlags, const char *text, s32 color, s32 lineStartX);

#endif
