#include <dolphin/types.h>
#include "game/ApplyOwnerAlphaToDrawList.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotExtraData.h"

/**
 * @note Address: 0x80077AB8
 * @note Size: 0x94
 *
 * A draw callback for a primitive: finds the owner node kept at +0x1C of
 * `node`'s extra data, takes the primitive's draw list, replaces the alpha
 * of its color `unk18` with the owner's +0xC4 float times 255, and draws
 * with it (after resetting the list). Always returns 1.
 *
 * NonMatching only in the 255.0f, which sits in the shared .sdata2 pool.
 */
s32 ApplyOwnerAlphaToDrawList(CollisionNode *node, ShapePrimitive *primitive) {
    CollisionNode *owner = *(CollisionNode **) ((u8 *) node->extraData + 0x1C);
    RenderSlotExtraData *ownerState = (RenderSlotExtraData *) owner->extraData;
    DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, primitive->textureId);
    u8 *color = (u8 *) &list->unk18;

    list->unk18 = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8) | (u8) (255.0f * ownerState->animSpeed);
    SetDrawItemList(NULL);
    SetDrawItemList(list);
    return 1;
}
