#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/AllocActorWithBytes.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/MTRandom.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorFlag0x20000000AndClearExtraDataByte0x12.h"
#include "game/TimedEventLogSet.h"
#include "game/InitActorCode20.h"
#include "game/sweep_80060BAC.h"

extern const f32 lbl_8029DC30;
extern const f32 lbl_8029DC34;

/**
 * @note Address: 0x80060BEC
 * @note Size: 0x1FC
 * @note Match: 100% (fuzzy)
 *
 * Sets up `actor` with extra data code 0x20 as a pairing with `partner`:
 * a child actor, the actor's position as its home, the partner and the
 * point tier (row 0 of kGadgetPointTable, given to the partner), two effect
 * actors (one for each of the pair, configured with the timed log's
 * vec.z) and a random 0-4. Both actors get flag 0x40; the partner's extra
 * data is pointed at the second effect's data and back at `actor`. Retail
 * reads the extra data's +0x18 pointer (`linked`) before anything here sets
 * it, and stores the extra data pointer into that actor's data at +0xD0.
 * Returns `actor`.
 *
 * NonMatching: byte-identical code; the only difference is the relocation of
 * the int-to-float bias constant (retail's shared lbl_8029DC28 vs this
 * compile's own local copy).
 */
Actor *InitActorCode20(Actor *actor, Actor *partner) {
    ActorCode32ExtraData *extra;
    u8 *linkedExtra;
    GadgetPartnerExtraData *partnerExtra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_20);
    extra = (ActorCode32ExtraData *) actor->extraData;
    extra->child = AllocChildActorWithShapeRecordBuffer(actor);
    linkedExtra = (u8 *) extra->linked->extraData;
    extra->home = actor->pos;
    extra->partner = partner;
    extra->timer = lbl_8029DBF8;
    extra->flags = 0;
    extra->state = 7;
    extra->pointColumn = 0;
    extra->tier = 0;
    SetActorExtraDataShortField0x1C(extra->partner, kGadgetPointTable[extra->tier][0]);
    *(ActorCode32ExtraData **) (linkedExtra + 0xD0) = extra;
    actor->unk1B_lo = 1;
    partner->flags |= 0x40;
    extra->launchYaw = 0;
    extra->yawSpread = 0x168;
    extra->minSpeed = lbl_8029DC30;
    extra->maxSpeed = lbl_8029DC34;
    extra->effectA = AllocActorWithBytes(actor, 0x1B, 2);
    SetActorFlag0x20000000AndClearExtraDataByte0x12(extra->effectA);
    extra->effectB = AllocActorWithBytes(extra->partner, 0x1B, 2);
    SetActorFlag0x20000000AndClearExtraDataByte0x12(extra->effectB);
    ConfigureActorSubStateEffect(extra->effectA, actor, 2, g_timedEventLogSet.vec.z);
    ConfigureActorSubStateEffect(extra->effectB, extra->partner, 2, g_timedEventLogSet.vec.z);
    partnerExtra = (GadgetPartnerExtraData *) partner->extraData;
    partnerExtra->mode = 2;
    partnerExtra->effectData = (u8 *) extra->effectB->extraData + 0x1C;
    partnerExtra->owner = actor;
    extra->cooldown = (f32) (MTRandomSmall() % 5);
    extra->partner->flags |= 0x40;
    actor->flags |= 0x40;
    extra->flags |= 8;
    return actor;
}
