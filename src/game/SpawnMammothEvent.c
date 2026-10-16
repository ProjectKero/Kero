#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/MammothEventExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SpawnMammothEvent.h"

/**
 * @note Address: 0x8004E184
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Makes a coded actor that copies `source`'s vectors (position, basis
 * rows, scale and the two unnamed ones), its shapeIndex, and flags it as a copy
 * (bit 0x40, low six bits of byte 0x1B cleared). `source` gets
 * flag bit 0x08000000. The copy's extra data (code 0xA) remembers `source`
 * and the two values `b` and `c`. Returns the copy.
 */
Actor *SpawnMammothEvent(Actor *source, s32 b, s32 c) {
    Actor *copy = AllocActor(ACTOR_TYPE_CODED, (u32) source, -1);
    MammothEventExtraData *extra;

    copy->extentMin = source->extentMin;
    copy->extentMax = source->extentMax;
    copy->pos = source->pos;
    copy->rot[0] = source->rot[0];
    copy->rot[1] = source->rot[1];
    copy->rot[2] = source->rot[2];
    copy->scale = source->scale;
    copy->flags |= ACTOR_FLAG_HIDDEN;
    copy->unk1B_lo = 0;
    copy->shapeIndex = source->shapeIndex;
    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(copy, ACTOR_CODE_MAMMOTH_EVENT);
    extra = (MammothEventExtraData *) copy->extraData;
    extra->state = 0;
    extra->source = source;
    extra->nearActor = (Actor *) b;
    extra->eventIndex = c;
    return copy;
}
