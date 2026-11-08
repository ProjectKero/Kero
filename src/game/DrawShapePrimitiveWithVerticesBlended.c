#include "game/DrawShapePrimitiveWithVerticesBlended.h"
#include "game/DrawShapePrimitive.h"
#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include <dolphin/types.h>

/**
 * @note Address: 0x8008C654
 * @note Size: 0x74
 *
 * Draws `item` through DrawShapePrimitiveWithVertices with depth writes off and blending
 * on, then turns depth writes back on.
 */
void DrawShapePrimitiveWithVerticesBlended(Actor *node, void *item, void *vertices) {
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    DrawShapePrimitiveWithVertices(node, item, vertices);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
}
