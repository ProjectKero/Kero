#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <string.h>
#include "game/Actor.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MessageChannelParams.h"
#include "game/MotionTrailBuffer.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/TrailDecalFade.h"
#include "game/TrailDecalPrimitiveHook.h"

extern MotionTrailBuffer g_motionTrailBuffer;

/**
 * @note Address: 0x8004CC7C
 * @note Size: 0x2DC
 * @note Match: 74.33% (fuzzy)
 *
 * A pre-draw hook of a trail decal node's primitives. The decal's fade state
 * is reached through three links of extra data. For the primitive whose
 * texture id is the fade's `kind`, the material color becomes the blend of
 * the two keyframe colors at `keyIndex` and the next, `blend` of the way,
 * and is set as channel 0's. A primitive whose texture id is one of the
 * tracked kinds gets the texture of the fade's target bound to slot 0.
 * Counts the draw and always returns TRUE.
 *
 * NonMatching: retail computes the four channels of the list color after
 * the four of the material color, keeping the integer conversions and
 * recomputing the products; its frame is 0x10 larger and one more saved
 * register is used.
 */
BOOL TrailDecalPrimitiveHook(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    TrailDecalFade *fade = &((TrailDecalExtraData *) ((TrailDecalOwnerExtraData *) ((TrailDecalHolderExtraData *) node->extraData)->holder->extraData)->decal->extraData)->fade;
    s32 i;

    if (prim->textureId == fade->kind) {
        DrawItemList list;
        PackedColor mixed;
        GXColor to;
        GXColor from;
        DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, fade->kind);

        memcpy(&list, slot, DRAW_ITEM_LIST_HEADER_SIZE);
        list.items = slot->items;
        from = fade->keys[fade->keyIndex];
        to = fade->keys[fade->keyIndex + 1];
        mixed.rgba.a = from.a + (u8) (s32) (fade->blend * (f32) (to.a - from.a));
        mixed.rgba.r = from.r + (u8) (s32) (fade->blend * (f32) (to.r - from.r));
        mixed.rgba.g = from.g + (u8) (s32) (fade->blend * (f32) (to.g - from.g));
        mixed.rgba.b = from.b + (u8) (s32) (fade->blend * (f32) (to.b - from.b));
        list.defaultChanColor.rgba.a = from.a + (u8) (s32) (fade->blend * (f32) (to.a - from.a));
        list.defaultChanColor.rgba.r = from.r + (u8) (s32) (fade->blend * (f32) (to.r - from.r));
        list.defaultChanColor.rgba.g = from.g + (u8) (s32) (fade->blend * (f32) (to.g - from.g));
        list.defaultChanColor.rgba.b = from.b + (u8) (s32) (fade->blend * (f32) (to.b - from.b));
        GXSetChanMatColor(GX_COLOR0, mixed.rgba);
        SetChannelParams(0, 0x18, 0, mixed.packed);
    }
    for (i = 0; i < 5; i++) {
        if (prim->textureId == g_motionTrailBuffer.trackedKinds[i]) {
            SetTexObjByIndex(0, ((TrailDecalTargetExtraData *) fade->target->extraData)->texture);
            break;
        }
    }
    fade->frames++;
    return TRUE;
}
