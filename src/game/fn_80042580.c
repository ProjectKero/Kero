#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorType8SequenceExtraData.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/DolphinRuntimeState.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_800B0A2C.h"
#include "game/fn_80042580.h"

extern const f32 lbl_8029D2D4;
extern const f32 lbl_8029D2F0;
extern const f32 lbl_8029D2F4;
extern const f32 lbl_8029D2F8;
extern const f32 lbl_8029D318;

/**
 * @note Address: 0x80042580
 * @note Size: 0x180
 * @note Match: 100% (fuzzy)
 *
 * Sets up a type 8 sequence on `actor`: marks it (flag 0x100000 set, 0x60000040
 * cleared, low six bits of byte 0x1B cleared, fn_800B0A2C with mask 4), gives it extra data with a child actor and the shape indices of the
 * six actors whose render slot ids `slotIds` lists, keeps `c`, starts its
 * timers, and queues history entries on the child for the first, fifth and
 * sixth of them. Returns `actor`.
 */
Actor *fn_80042580(Actor *actor, s32 *slotIds, s32 c) {
    ActorType8SequenceExtraData *extra;
    Actor *child;

    actor->flags = (actor->flags & 0x9FFFFFBF) | 0x100000;
    actor->unk1B_lo = 0;
    fn_800B0A2C((void **) actor, 4);
    InitCtxSubtypeAndAllocExtraData(actor, 8);
    child = AllocChildActorWithShapeRecordBuffer((s32) actor);
    extra = (ActorType8SequenceExtraData *) actor->extraData;
    extra->unk1C = 0;
    extra->child = child;
    extra->slots[0] = ((Actor *) g_renderSlotHandleTable[slotIds[0] - 1])->param2;
    extra->slots[1] = ((Actor *) g_renderSlotHandleTable[slotIds[1] - 1])->param2;
    extra->slots[2] = ((Actor *) g_renderSlotHandleTable[slotIds[2] - 1])->param2;
    extra->slots[3] = ((Actor *) g_renderSlotHandleTable[slotIds[3] - 1])->param2;
    extra->slots[4] = ((Actor *) g_renderSlotHandleTable[slotIds[4] - 1])->param2;
    extra->slots[5] = ((Actor *) g_renderSlotHandleTable[slotIds[5] - 1])->param2;
    extra->unk38 = c;
    extra->unk3C = lbl_8029D2D4;
    extra->unk40 = lbl_8029D318;
    extra->unk44 = lbl_8029D2CC;
    extra->unk48 = lbl_8029D2CC;
    extra->unk4C = lbl_8029D2CC;
    fn_8002F588(child);
    AppendActorHistoryEntry(child, extra->slots[0], 0, lbl_8029D2F0);
    AppendActorHistoryEntry(child, extra->slots[4], 0, lbl_8029D2F4);
    AppendActorHistoryEntry(child, extra->slots[5], 0, lbl_8029D2F8);
    SetActorExtraDataShortField0x28(child, -1);
    return actor;
}
