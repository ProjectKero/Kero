#include <dolphin/types.h>

#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/Actor.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/BillboardNumberActor.h"
#include "game/ActorShape.h"
#include "game/BubbleGhostExtraData.h"

/**
 * @note Address: 0x8005FBEC
 * @note Size: 0xEC
 * @note Match: 100%
 *
 * A NodeHandleDrawFn (entry 2 of g_nodeHandleDrawFns), the draw of a Bubble
 * Ghost's node: before the node's own primitive is drawn, a ghost that is
 * neither idle nor spinning the player, and whose bubble has not been drawn
 * yet and whose grab effects are not showing, first draws the shape of its
 * bonus bubble through DrawBillboardNodePrimitive with Z updates off, once,
 * and marks that. Channel 0's matrix is restored around it.
 */
void DrawShapeAfterLinkedBillboard(Actor *node, void *item, void *vertices) {
    BubbleGhostExtraData *extra = node->extraData;
    AlignedMtx44 mtx;

    GetChannelMtx(0, mtx.m);
    if (extra->state != BUBBLE_GHOST_STATE_IDLE && extra->state != BUBBLE_GHOST_STATE_SPIN) {
        u16 flags = extra->flags;

        if (!(flags & BUBBLE_GHOST_FLAG_BUBBLE_DRAWN) && !(flags & BUBBLE_GHOST_FLAG_EFFECTS_SHOWING)) {
            Actor *model = extra->bubble;
            ShapePrimitive *primitive = &GetActorShape(model)->firstPrimitive;

            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
            BindTexture(primitive->textureId);
            DrawBillboardNodePrimitive(model, primitive);
            extra->flags |= BUBBLE_GHOST_FLAG_BUBBLE_DRAWN;
            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        }
    }
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    DrawShapePrimitiveWithVertices(node, item, vertices);
}
