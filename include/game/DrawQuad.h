#ifndef GAME_DRAWQUAD_H
#define GAME_DRAWQUAD_H

#include <dolphin/types.h>

/* Was redefined identically (x0,y0,x1,y1,u0,v0,u1,v1, all s16) as a local
 * typedef in each of DrawQuad.c/DrawOffsetQuad.c/DrawTiledScrollBackground.c/
 * GetEndingStateByte.c/SoundOptionsMenuDraw.c/LanguageSelectMenuDraw.c/
 * DrawBootSplashBackground.c - consolidated here (real scattered-typedef
 * instance of the same anti-pattern this header sweep targets for functions). */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

void DrawQuad(TexturedRect *rect, s32 depth);
void DrawColoredQuad(TexturedRect *rect, s16 depth, u32 color);
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy);
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s32 du);
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy);
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy);
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du);
void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx);

#endif
