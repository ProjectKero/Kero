#ifndef GAME_THROWRESULT_H
#define GAME_THROWRESULT_H

#include <dolphin/types.h>

/* Draws one marker of the attract-mode throw board at `pos` (a pair of
 * approach integrators: x at pos[0], y at pos[4]). */
typedef void (*ThrowMarkerDrawFn)(void *ctx, f32 *pos, f32 boardW, f32 boardH, f32 depth);

/* DrawAttractModeThrowMarkerBoard draws every marker's background first,
 * then binds the text texture and draws the foregrounds. */
typedef struct ThrowMarkerEntry {
    ThrowMarkerDrawFn drawForeground;
    ThrowMarkerDrawFn drawBackground;
} ThrowMarkerEntry;

extern ThrowMarkerEntry g_throwMarkerDraws[8];

void DrawAlphaBlendedOffsetQuad(void *arg0, f32 *arg1, f32 boardW, f32 boardH, f32 depth);
void DrawOffsetQuadWithScroll(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWindowFrame(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);
void DrawWindowFrameCopy(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth);
void DrawSplitFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawSplitFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWideFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawWideFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawFrameWithIconUnlessOne(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawFrameWithIconWhenSet(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawSmallFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawStackedPanelText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);
void DrawStackedPanel(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth);

#endif
