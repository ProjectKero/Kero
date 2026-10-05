#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/InitBlackHolePair.h"
#include "game/BlackHoleExtraData.h"


/**
 * @note Address: 0x800776E8
 * @note Size: 0x130
 * @note Match: 100% (fuzzy)
 *
 * Sets up a pair of linked Black Holes (Bottle Cap #28), two mirrored sides: `first` (with helper `firstAux` and
 * the actor `firstTag`) and `second` (with `secondAux` and `secondTag`).
 * `first` and `second` get extraData subtype 0x2E, both sides and their
 * helpers the 0x20 flag, and each side's extra data keeps itself (+0x44),
 * its helper (+0x48), the other side (+0x4C), a child actor per side and
 * helper (+0x50, +0x54), its tag (+0x58), 8 at +0x25 and a float at +0x40.
 * The tags get subtype 0x2F and point back at their side (+0x1C), and the
 * actors each side's extra data names at +0x18 get the other side (+0xD0).
 * Real struct names past the offsets used here are unconfirmed - kept as
 * raw offset casts.
 */
void InitBlackHolePair(Actor *first, Actor *firstAux, Actor *firstTag, Actor *second, Actor *secondAux, Actor *secondTag) {
    BlackHoleExtraData *firstExtra;
    BlackHoleExtraData *secondExtra;
    u8 *firstLinked;
    u8 *secondLinked;
    BlackHoleTagExtraData *firstTagExtra;
    BlackHoleTagExtraData *secondTagExtra;

    InitCtxSubtypeAndAllocExtraData(first, ACTOR_CODE_BLACK_HOLE);
    InitCtxSubtypeAndAllocExtraData(second, ACTOR_CODE_BLACK_HOLE);
    firstExtra = first->extraData;
    secondExtra = second->extraData;
    firstExtra->dest = first;
    secondExtra->dest = second;
    firstExtra->partB = firstAux;
    secondExtra->partB = secondAux;
    first->flags |= 0x20;
    second->flags |= 0x20;
    firstAux->flags |= 0x20;
    secondAux->flags |= 0x20;
    firstExtra->logA = AllocChildActorWithShapeRecordBuffer(first);
    secondExtra->logA = AllocChildActorWithShapeRecordBuffer(second);
    firstExtra->logB = AllocChildActorWithShapeRecordBuffer(firstAux);
    secondExtra->logB = AllocChildActorWithShapeRecordBuffer(secondAux);
    firstExtra->partC = firstTag;
    secondExtra->partC = secondTag;
    secondLinked = (u8 *) (secondExtra->unk18)->extraData;
    firstLinked = (u8 *) (firstExtra->unk18)->extraData;
    *(Actor **) (firstLinked + 0xD0) = first; /* extra data of an unidentified code */
    *(Actor **) (secondLinked + 0xD0) = second;
    firstExtra->next = second;
    secondExtra->next = first;
    firstExtra->state = 8;
    secondExtra->state = 8;
    InitCtxSubtypeAndAllocExtraData(firstTag, ACTOR_CODE_BLACK_HOLE_TAG);
    InitCtxSubtypeAndAllocExtraData(secondTag, ACTOR_CODE_BLACK_HOLE_TAG);
    secondTagExtra = secondTag->extraData;
    firstTagExtra = firstTag->extraData;
    firstTagExtra->hole = first;
    secondTagExtra->hole = second;
    firstExtra->launchSpeed = 2.0f;
    secondExtra->launchSpeed = 2.0f;
}
