#include <dolphin/types.h>
#include <string.h>
#include "game/CollisionNode.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"
#include "game/fn_800779CC.h"

extern const f32 lbl_8029E294; /* 255.0f */

/**
 * @note Address: 0x800779CC
 * @note Size: 0xF4
 * @note Match: 96.95% (fuzzy)
 *
 * A pre-draw callback of the node draw functions: takes the node's matrix at
 * extraData+0x60 as channel 6's, turns on texture coordinate generation,
 * copies the texture binding of the cache slot extraData+0xA0 names into a
 * scratch DrawItemList, sets its material alpha to extraData+0x28 (0 to 1)
 * scaled to 255 and its +0x18 word from extraData+0xBC, binds the texture
 * extraData+0xA4[extraData+0xAC] to slot 1 and selects the scratch list.
 * Always returns 1. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts.
 *
 * NonMatching: register numbering only.
 */
s32 fn_800779CC(CollisionNode *node) {
    u8 *extra = (u8 *) node->extraData;

    SetChannelMtx(6, (f32 (*)[4]) (extra + 0x60));
    g_renderState.unk6EB |= 1;
    SetTexCoordGenValue(0, 0x1E);
    memcpy(&g_scratchDrawItemList, GetTextureCacheSlot(g_renderState.texBindingCache, *(s32 *) (extra + 0xA0)), 0x24);
    {
        PackedColor *color = &g_scratchDrawItemList.list.defaultChanColor;

        color->packed = ((color->rgba.r & 0xFF) << 24) | ((color->rgba.g & 0xFF) << 16) | ((color->rgba.b & 0xFF) << 8) | ((s32) (lbl_8029E294 * *(f32 *) (extra + 0x28)) & 0xFF);
    }
    g_scratchDrawItemList.list.unk18 = *(u32 *) (extra + 0xBC);
    SetTexObjByIndex(1, ((s32 *) (extra + 0xA4))[*(s32 *) (extra + 0xAC)]);
    SetDrawItemList(&g_scratchDrawItemList);
    return 1;
}
