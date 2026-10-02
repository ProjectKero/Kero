#include <dolphin/types.h>
#include "game/HitActorCode07.h"
#include "game/RenderSlotExtraData.h"

/**
 * @note Address: 0x80037204
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * If the target's extra data byte +0x33 is already set, returns 0 (no-op
 * guard). Otherwise sets it to 1, clears the byte at +0x34, puts the mover
 * in pose 7, and returns the (now 1) +0x33 byte fresh-read.
 */
s32 HitActorCode07(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *sub1 = target->extraData;
    RenderSlotExtraData *sub2 = mover->extraData;

    if (sub1[0x33] != 0) {
        return 0;
    }
    sub1[0x33] = 1;
    sub1[0x34] = 0;
    sub2->pose = 7;
    return sub1[0x33];
}
