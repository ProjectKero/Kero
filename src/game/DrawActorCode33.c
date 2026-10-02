#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType51ExtraData.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/sweep_data/DrawActorCode33.h"


/**
 * @note Address: 0x80077818
 * @note Size: 0x1B4
 * @note Match: 100% (fuzzy)
 *
 * Draw callback of a type 0x33 actor (see InitActorCode33): draws the node with
 * its own matrix, depth writes off, then, if it has a linked node, gives
 * that one the scale in extraData+0xC8, remembers the texture of its shape
 * and draws it the same way with its shape's first primitive. Depth writes
 * and blending are turned back on/off afterwards.
 */
void DrawActorCode33(Actor *node, void *item) {
    ActorType51ExtraData *extra = (ActorType51ExtraData *) ((Actor *) node)->extraData;
    Mtx44 mtx;
    Mtx44 linkedMtx;
    Actor *linked;
    ShapePrimitive *prim;
    f32 size;

    GetChannelMtx(1, mtx);
    mtx[3][0] = lbl_8029E290;
    mtx[3][1] = lbl_8029E290;
    mtx[3][2] = lbl_8029E290;
    TransposeMtx44InPlace(mtx);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(mtx, &node->scale);
    }
    mtx[3][0] = node->pos.x;
    mtx[3][1] = node->pos.y;
    mtx[3][2] = node->pos.z;
    SetChannelMtxMirrored(0, mtx, node->flags & ACTOR_FLAG_SCALED);
    SetChannelMtx(0, mtx);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    DrawShapePrimitive(node, item);
    if (extra->linked != NULL) {
        prim = &g_scene->shapeTable->entries[extra->linked->shapeIndex].shape->firstPrimitive;
        extra->unkD0 = prim->textureId;
        size = extra->unkC8;
        extra->linked->scale.z = size;
        extra->linked->scale.y = size;
        extra->linked->scale.x = size;
        linked = extra->linked;
        GetChannelMtx(1, linkedMtx);
        linkedMtx[3][0] = lbl_8029E290;
        linkedMtx[3][1] = lbl_8029E290;
        linkedMtx[3][2] = lbl_8029E290;
        TransposeMtx44InPlace(linkedMtx);
        if (linked->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(linkedMtx, &linked->scale);
        }
        linkedMtx[3][0] = linked->pos.x;
        linkedMtx[3][1] = linked->pos.y;
        linkedMtx[3][2] = linked->pos.z;
        SetChannelMtxMirrored(0, linkedMtx, linked->flags & ACTOR_FLAG_SCALED);
        SetChannelMtx(0, linkedMtx);
        DrawShapePrimitive(extra->linked, prim);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
}
