#ifndef _GAME_RENDERENGINE
#define _GAME_RENDERENGINE

#include <dolphin/types.h>

void GetViewportRect(f32 *dst);

void SetViewportRect(f32 *rect, s32 apply);
void RenderEngine_init(void);

#endif
