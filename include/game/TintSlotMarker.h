#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
/* The slot-marker tint shared by Stroke Play and Attract Mode, which each keep their own copy of the
 * slot colour table (g_strokePlaySlotColors, g_attractSlotColors: the same eight colours). It is a
 * header so that each file includes it where it needs it; needs the scene, shape and texture cache
 * headers the including file already has. */

/* Tints the slot marker with slot `slot`'s colour (clamped to the last one). */
static inline void TintSlotMarker(Actor *marker, s32 slot, GXColor *colors) {
    if (marker != NULL) {
        u8 *blue;
        u8 *green;
        /* Inline copy of GetActorShape: calling it changes this function's code. */
        ShapeRecord *shape = g_scene->shapeTable->entries[marker->shapeIndex].shape;
        ShapePrimitive *prim = &shape->firstPrimitive;
        u8 *red;
        s32 i;

        if (slot > 7) {
            slot = 7;
        }
        red = &colors[slot].r;
        green = red + 1;
        blue = red + 2;
        for (i = 0; i < shape->primitiveCount; i++) {
            DrawItemList *texSlot = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);

            texSlot->defaultChanColor.rgba.r = *red;
            texSlot->defaultChanColor.rgba.g = *green;
            texSlot->defaultChanColor.rgba.b = *blue;
            prim = NextShapePrimitive(prim);
        }
    }
}
