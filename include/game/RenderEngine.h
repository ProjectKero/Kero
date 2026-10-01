#ifndef _GAME_RENDERENGINE
#define _GAME_RENDERENGINE

#include <dolphin/types.h>

/* A viewport: the rect GXSetViewport takes, in RenderState order. */
typedef struct ViewportRect {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 nearZ;
    f32 farZ;
} ViewportRect;

void GetViewportRect(ViewportRect *dst);

void SetViewportRect(ViewportRect *rect, s32 apply);
void RenderEngine_init(void);

#endif
