#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/Actor.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVertices.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/DrawBillboardNumber.h"
#include "game/BillboardNumberActor.h"

/**
 * @note Address: 0x8005FBEC
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * A NodeHandleDrawFn (entry 0 of g_nodeHandleDrawFns): before the node's own
 * primitive is drawn, an extra-data kind other than 0 or 5 whose flag bits 0
 * and 2 (extraData+0x24) are clear first draws the shape of the node it
 * points at (+0x40) through DrawBillboardNodePrimitive with Z updates off, once, and marks
 * that with bit 0. Channel 0's matrix is restored around it. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts.
 */
void DrawShapeAfterLinkedBillboard(Actor *node, void *item, void *vertices) {
    u8 *extra = (u8 *) node->extraData;
    AlignedMtx44 mtx;

    GetChannelMtx(0, mtx.m);
    if (extra[0x26] != 0 && extra[0x26] != 5) {
        u16 flags = *(u16 *) (extra + 0x24);

        if (!(flags & 1) && !(flags & 4)) {
            Actor *model = *(Actor **) (extra + 0x40);
            ShapePrimitive *primitive = &g_scene->shapeTable->entries[model->shapeIndex].shape->firstPrimitive;

            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
            BindTextTexture(primitive->textureId);
            DrawBillboardNodePrimitive(model, primitive);
            *(u16 *) (extra + 0x24) |= 1;
            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        }
    }
    SetChannelMtx(0, mtx.m);
    DrawShapePrimitiveWithVertices(node, item, vertices);
}
