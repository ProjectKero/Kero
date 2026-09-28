#ifndef _GAME_DRAWTEXT
#define _GAME_DRAWTEXT

#include <dolphin/types.h>

void DrawText(char *text, s32 colorArg, f32 scale, f32 centerX, f32 y);
void DrawTextScaledAbout(f32 *pivot, char *text, s32 colorArg, f32 scale, f32 x, f32 y, f32 unused);

#endif
