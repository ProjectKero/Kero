#include <dolphin/types.h>
#include "game/game.h"
#include "game/fn_8008C654.h"
#include "game/DrawShapePrimitive.h"

/**
 * @note Address: 0x8008C654
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Draws `item` through DrawShapePrimitiveWithVertices with depth writes off and blending
 * on, then turns depth writes back on.
 */
void fn_8008C654(CollisionNode *node, void *item, void *vertices) {
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    DrawShapePrimitiveWithVertices(node, item, vertices);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
}
