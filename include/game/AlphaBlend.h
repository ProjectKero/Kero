#ifndef _GAME_ALPHABLEND
#define _GAME_ALPHABLEND

#include <dolphin/types.h>
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"

/* Turns on blending by source alpha (source alpha, one minus source alpha). */
static inline void EnableAlphaBlend(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
}

#endif
