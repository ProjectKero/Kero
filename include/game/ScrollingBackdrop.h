#ifndef GAME_SCROLLINGBACKDROP_H
#define GAME_SCROLLINGBACKDROP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DrawQuad.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

/* Tiles `rect` 9 rows by 6 columns, scrolled by the low bits of `*scroll`. */
static inline void DrawBackdropTiles(TexturedRect *rect, u8 *scroll) {
    s32 col;
    s32 row;

    for (row = 0; row < 9; row++) {
        for (col = 0; col < 6; col++) {
            u8 b = *scroll;

            DrawQuadOffsetXY(rect, 1, (b & 0x7F) + (col - 1) * 128, row * 0x40 - (b & 0x3F));
        }
    }
}

/* The scrolling tile backdrop of the menu screens: binds the icon of the
 * render slot's actor, then draws the tiles. */
static inline void DrawScrollingBackdrop(TexturedRect *rect, u8 *scroll, Actor *iconSlot) {
    ShapeRecord *shape;

    shape = g_scene->shapeTable->entries[iconSlot->shapeIndex].shape;
    EnableBlendingB();
    BindTexture(shape->firstPrimitive.textureId);
    SetTexturedQuadState(1);
    DrawBackdropTiles(rect, scroll);
}

#endif
