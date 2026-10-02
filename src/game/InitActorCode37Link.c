#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/LinkedActorList.h"
#include "game/RenderSlotFlags.h"
#include "game/fn_80087910.h"
#include "game/fn_80087968.h"
#include "game/InitActorCode37Link.h"

extern const f32 lbl_8029E620;

/**
 * @note Address: 0x80087FC0
 * @note Size: 0xD8
 * @note Match: 87.07% (fuzzy)
 *
 * Links `partner` (which gets extraData subtype 0x37) to `owner`: the
 * partner's extra data keeps a float, `owner`'s height (+0x24), the value 4
 * (+0x28) and both actors (+0x2C owner, +0x30 partner). `owner` draws with
 * fn_80087968 and `partner` with fn_80087910; both get the 0x20 flag and
 * `partner` the 0x800000 one and `owner`'s +0x18 value. The partner is
 * appended to g_linkedActorList and `owner` is returned. Real struct names
 * past the offsets used here are unconfirmed - kept as raw offset casts.
 *
 * NonMatching: instruction scheduling only (retail forms the three symbol
 * addresses together and stores the fixed fields in another order).
 */
Actor *InitActorCode37Link(Actor *owner, Actor *partner) {
    u8 *extra;
    LinkedActorList *list = &g_linkedActorList;

    InitCtxSubtypeAndAllocExtraData(partner, ACTOR_CODE_37);
    extra = (u8 *) partner->extraData;
    *(f32 *) (extra + 0x20) = lbl_8029E620;
    extra[0x28] = 4;
    *(f32 *) (extra + 0x24) = owner->pos.y;
    *(Actor **) (extra + 0x2C) = owner;
    *(Actor **) (extra + 0x30) = partner;
    (*(Actor **) (extra + 0x2C))->callback = fn_80087968;
    (*(Actor **) (extra + 0x30))->callback = fn_80087910;
    partner->flags |= 0x800000;
    partner->unk18 = owner->unk18;
    owner->flags |= 0x20;
    partner->flags |= 0x20;
    list->actors[list->count] = partner;
    list->count = list->count + 1;
    return owner;
}
