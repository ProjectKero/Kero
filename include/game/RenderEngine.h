#ifndef _GAME_RENDERENGINE
#define _GAME_RENDERENGINE

#include <dolphin/types.h>

void MaybeGetViewportRect(f32 *dst);

void MaybeSetViewportRect(f32 *rect, s32 apply);
void RenderEngine_init(void);

#endif
