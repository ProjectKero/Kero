#ifndef GAME_VSARENAICON_H
#define GAME_VSARENAICON_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/DrawQuad.h"
#include "game/RenderPipeline.h"

/* The shape record of a render slot's actor: the icon texture the VS arena
 * screens bind before each group of quads (BindTexture of its first
 * primitive's textureId). */
static inline ShapeRecord *GetRenderSlotIcon(void *renderSlot) {
    return g_scene->shapeTable->entries[((Actor *) renderSlot)->shapeIndex].shape;
}

/* Turns on blending and binds the icon texture of `renderSlot`. */
static inline void BindRenderSlotIcon(void *renderSlot) {
    ShapeRecord *icon = GetRenderSlotIcon(renderSlot);

    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
}

#endif
