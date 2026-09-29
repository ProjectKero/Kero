#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/RenderSlotFlags.h"
#include "game/fn_80057210.h"

extern const f32 lbl_8029DA38; /* 0.0f */

/**
 * @note Address: 0x80057210
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Makes `owner` a link between itself and `other`: gives `owner` extraData
 * subtype 0x18 and draw kind 5 and marks both nodes with 0x20000040. Its
 * extra data keeps both nodes (+0x20 owner, +0x24 other), `other`'s scale
 * (+0x30) and zeroes for its counters and float fields (+0x28, +0x2C,
 * +0x2E, +0x3C..+0x44); `other` gets 0x10000000 and 0x80000000 and points
 * its extraData back at `owner`'s. Real struct names past the offsets used
 * here are unconfirmed - kept as raw offset casts.
 */
void fn_80057210(CollisionNode *owner, CollisionNode *other) {
    u8 *extra;

    InitCtxSubtypeAndAllocExtraData(owner, 0x18);
    extra = (u8 *) owner->extraData;
    owner->drawKind = 5;
    owner->flags |= 0x20000040;
    other->flags |= 0x20000040;
    *(CollisionNode **) (extra + 0x20) = owner;
    *(CollisionNode **) (extra + 0x24) = other;
    *(f32 *) (extra + 0x28) = lbl_8029DA38;
    extra[0x2E] = 0;
    *(u16 *) (extra + 0x2C) = 0;
    (*(CollisionNode **) (extra + 0x24))->flags |= 0x10000000;
    *(Vec *) (extra + 0x30) = (*(CollisionNode **) (extra + 0x24))->scale;
    (*(CollisionNode **) (extra + 0x24))->flags |= 0x80000000;
    (*(CollisionNode **) (extra + 0x24))->extraData = extra;
    (*(CollisionNode **) (extra + 0x20))->flags |= 0x20000040;
    (*(CollisionNode **) (extra + 0x24))->flags |= 0x20000040;
    *(f32 *) (extra + 0x44) = lbl_8029DA38;
    *(f32 *) (extra + 0x40) = lbl_8029DA38;
    *(f32 *) (extra + 0x3C) = lbl_8029DA38;
    *(f32 *) (extra + 0x28) = lbl_8029DA38;
    extra[0x2E] = 0;
}
