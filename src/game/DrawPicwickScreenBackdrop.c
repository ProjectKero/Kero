#include <dolphin/types.h>
#include "game/PicwickScreenData.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawQuadAtCorners.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/DrawPicwickScreenBackdrop.h"


/**
 * @note Address: 0x8005E0DC
 * @note Size: 0x164
 * @note Match: 92.10% (fuzzy)
 *
 * The Picwick screen's backdrop: three texture sheets drawn one after the
 * other. The first sheet (render slot 4) gets the two header quads and the
 * big panel (corners 100,167 to 540,439); the second (slot 5) the four
 * tab-strip quads; the third (slot 6) one badge placed at (270, 426). `state`
 * is not read.
 */
void DrawPicwickScreenBackdrop(void *state) {
    PicwickScreenData *data = &g_picwickScreenData;
    TexturedRect *quad;
    s32 i;

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[4];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0, quad = data->frame; i < 2; i++, quad++) {
        DrawQuad(quad, 1);
    }
    DrawQuadAtCorners(&data->frame[2], 1, 0x64, 0xA7, 0x21C, 0x1B7);

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0, quad = data->tabs; i < 4; i++, quad++) {
        DrawQuad(quad, 1);
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[6];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    DrawQuadOffsetXY(&data->badges[17], 1, 0x10E, 0x1AA);
}
