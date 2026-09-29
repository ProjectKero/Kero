#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/CollisionNode.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawShapePrimitive.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MtxRowConcat.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/fn_80061DAC.h"
#include "game/fn_80140120.h"
#include "game/fn_80140244.h"
#include "game/sweep_data/fn_80062008.h"

extern const f32 kExtraDataField0x2CZero; /* 0.0f */

/**
 * @note Address: 0x80062008
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Draw callback of a node whose extra data is a small state block: loads the
 * node's model matrix (position, plus its scale when it has one) and, unless
 * the block's mode byte (+0x1E) is 1, draws it through fn_80061DAC. When
 * node flag 0x80000 is set, render slot 47 exists and bit 0 of the block's
 * flags word (+0x14) is set, also draws that slot's shape once more turned
 * by the block's roll (+0x48) about Z. Real struct names are unconfirmed -
 * kept as raw offsets.
 */
void fn_80062008(CollisionNode *node, void *item) {
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    AlignedMtx44 mtx;
    AlignedMtx44 roll;
    ShapeRecord *shape;
    CollisionNode *slot;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = kExtraDataField0x2CZero;
    mtx.m[3][1] = kExtraDataField0x2CZero;
    mtx.m[3][2] = kExtraDataField0x2CZero;
    fn_80140244(mtx.m);
    if (node->flags & COLLISION_NODE_FLAG_SCALED) {
        fn_80140120(mtx.m, &node->scale);
    }
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtxMirrored(0, mtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
    if (extra[0x1E] != 1) {
        fn_80061DAC(node, item);
        if (node->flags & 0x80000) {
            slot = (CollisionNode *) g_renderSlotHandleTable[47];
            if (slot != NULL && (*(u32 *) (extra + 0x14) & 1)) {
                shape = g_scene->shapeTable->entries[slot->shapeIndex].shape;
                GetTextureCacheSlot(g_renderState.texBindingCache, shape->firstPrimitive.textureId);
                RotZToMtx44(roll.m, *(f32 *) (extra + 0x48));
                ConcatMtx44(roll.m, roll.m, mtx.m);
                SetChannelMtxMirrored(0, roll.m, node->flags & COLLISION_NODE_FLAG_SCALED);
                DrawShapePrimitive(slot, &shape->firstPrimitive);
            }
        }
    }
}
