#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/InitBlackHolePair.h"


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
    u8 *firstExtra;
    u8 *secondExtra;
    u8 *firstLinked;
    u8 *secondLinked;
    u8 *firstTagExtra;
    u8 *secondTagExtra;

    InitCtxSubtypeAndAllocExtraData(first, ACTOR_CODE_BLACK_HOLE);
    InitCtxSubtypeAndAllocExtraData(second, ACTOR_CODE_BLACK_HOLE);
    firstExtra = (u8 *) first->extraData;
    secondExtra = (u8 *) second->extraData;
    *(Actor **) (firstExtra + 0x44) = first;
    *(Actor **) (secondExtra + 0x44) = second;
    *(Actor **) (firstExtra + 0x48) = firstAux;
    *(Actor **) (secondExtra + 0x48) = secondAux;
    first->flags |= 0x20;
    second->flags |= 0x20;
    firstAux->flags |= 0x20;
    secondAux->flags |= 0x20;
    *(Actor **) (firstExtra + 0x50) = AllocChildActorWithShapeRecordBuffer(first);
    *(Actor **) (secondExtra + 0x50) = AllocChildActorWithShapeRecordBuffer(second);
    *(Actor **) (firstExtra + 0x54) = AllocChildActorWithShapeRecordBuffer(firstAux);
    *(Actor **) (secondExtra + 0x54) = AllocChildActorWithShapeRecordBuffer(secondAux);
    *(Actor **) (firstExtra + 0x58) = firstTag;
    *(Actor **) (secondExtra + 0x58) = secondTag;
    secondLinked = (u8 *) (*(Actor **) (secondExtra + 0x18))->extraData;
    firstLinked = (u8 *) (*(Actor **) (firstExtra + 0x18))->extraData;
    *(Actor **) (firstLinked + 0xD0) = first;
    *(Actor **) (secondLinked + 0xD0) = second;
    *(Actor **) (firstExtra + 0x4C) = second;
    *(Actor **) (secondExtra + 0x4C) = first;
    firstExtra[0x25] = 8;
    secondExtra[0x25] = 8;
    InitCtxSubtypeAndAllocExtraData(firstTag, ACTOR_CODE_BLACK_HOLE_TAG);
    InitCtxSubtypeAndAllocExtraData(secondTag, ACTOR_CODE_BLACK_HOLE_TAG);
    secondTagExtra = (u8 *) secondTag->extraData;
    firstTagExtra = (u8 *) firstTag->extraData;
    *(Actor **) (firstTagExtra + 0x1C) = first;
    *(Actor **) (secondTagExtra + 0x1C) = second;
    *(f32 *) (firstExtra + 0x40) = 2.0f;
    *(f32 *) (secondExtra + 0x40) = 2.0f;
}
