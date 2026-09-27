#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SharedConstants.h"

typedef struct { u32 a, b; } WordPair;

/**
 * @note Address: 0x8005B340
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Clears bit 0x2 of a u16 field at the actor's own extra-data buffer
 * +0x22. No decompiled `bl` caller found yet - real field meaning
 * unconfirmed beyond the offset/width.
 */
void MaybeClearActorExtraDataFlag0x2At0x22(Actor *actor) {
    void *extraData = actor->extraData;
    *(u16 *) ((u8 *) extraData + 0x22) &= 0xFFFFFFFD;
}

#include "game/fn_8005B354.h"


/**
 * @note Address: 0x8005B354
 * @note Size: 0x68
 * @note Match: 100% (TRUE)
 *
 * Register-tiebreak note: a named WordPair struct-copy for the
 * scaleX/scaleY pair (forcing retail's own load-load-store-store
 * batching) was required to close a 14/34-insn r6-vs-r7 residual -
 * same fix as game/fn_8005B3BC.c's own identical pattern.
 *
 * Resets `a`'s own extraData substruct: clears its own +0x20 byte,
 * copies its own +0x30/+0x34/+0x38 cached-scale words into `a`'s own
 * scaleX/scaleY/scaleZ (+0x68/+0x6C/+0x70), resets its own +0x24 timer
 * float to `kHitReactionTimerZero`, clears its own +0x22 halfword.
 * Clears bits 0x20000000|0x40 on `a`'s own flags, and if the
 * substruct's own +0x28 pointer (another Actor-like object) is
 * non-NULL, clears the same 2 bits on ITS flags too. Finally clears
 * the substruct's own +0x21 byte. Was previously unclaimed, address-
 * contiguous right after this file's own
 * MaybeClearActorExtraDataFlag0x2At0x22; sole real caller at
 * 0x80067d24, itself still fully unclaimed.
 */
void fn_8005B354(void *a) {
    Actor *actor = (Actor *) a;
    u8 *extraData = (u8 *) actor->extraData;
    Actor *other;
    f32 timerZero = kHitReactionTimerZero;

    extraData[0x20] = 0;

    *(WordPair *) &actor->scaleX = *(WordPair *) (extraData + 0x30);
    *(s32 *) &actor->scaleZ = *(s32 *) (extraData + 0x38);

    *(f32 *) (extraData + 0x24) = timerZero;
    *(u16 *) (extraData + 0x22) = 0;

    actor->flags &= ~0x20000040;

    other = *(Actor **) (extraData + 0x28);
    if (other != NULL) {
        other->flags &= ~0x20000040;
    }

    extraData[0x21] = 0;
}
