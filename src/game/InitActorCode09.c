#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode9ExtraData.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/InitActorCode09.h"

extern const f32 lbl_8029D350;
extern const f32 lbl_8029D374;
extern const f32 lbl_8029D378;

/**
 * @note Address: 0x800438AC
 * @note Size: 0x1C8
 * @note Match: 100% (fuzzy)
 *
 * Sets up `actor` with extra data code 9: flags 0x100000 set and 0x60000044
 * cleared, the low six bits of byte 0x1B cleared, and a child actor (with
 * flag 4 cleared) that plays a short sequence. The child queues the three
 * shape indices `first`, `second`, `third` in the order `order` picks (0:
 * first, second, third; 1: first, third, second; 2: the same order with
 * later times), and gets short field 0x28 set to -1. Returns `actor`.
 */
Actor *InitActorCode09(Actor *actor, s32 b, s32 order, u16 first, u16 second, u16 third) {
    ActorCode9ExtraData *extra;
    Actor *child;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_09);
    actor->flags &= 0x9FFFFFBF;
    actor->flags |= 0x100000;
    actor->flags &= ~4;
    actor->unk1B_lo = 0;
    child = AllocChildActorWithShapeRecordBuffer((s32) actor);
    child->flags &= ~4;
    extra = (ActorCode9ExtraData *) actor->extraData;
    extra->phase = 0;
    extra->actor = actor;
    extra->child = child;
    extra->eventCode = b;
    extra->order = order;
    switch (order) {
    case 0:
        fn_8002F588(child);
        AppendActorHistoryEntry(child, first, 3, lbl_8029D350);
        AppendActorHistoryEntry(child, second, 3, lbl_8029D350);
        AppendActorHistoryEntry(child, third, 3, lbl_8029D350);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    case 1:
        fn_8002F588(child);
        AppendActorHistoryEntry(child, first, 3, lbl_8029D350);
        AppendActorHistoryEntry(child, third, 3, lbl_8029D350);
        AppendActorHistoryEntry(child, second, 3, lbl_8029D350);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    case 2:
        fn_8002F588(child);
        AppendActorHistoryEntry(child, first, 3, lbl_8029D350);
        AppendActorHistoryEntry(child, second, 3, lbl_8029D374);
        AppendActorHistoryEntry(child, third, 3, lbl_8029D378);
        SetActorExtraDataShortField0x28(child, -1);
        break;
    }
    return actor;
}
