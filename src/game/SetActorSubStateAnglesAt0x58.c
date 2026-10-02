#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"


/**
 * @note Address: 0x80037164
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to game/SetActorSubStateAnglesAt0x6C.c,
 * offset group +0x58/+0x5C/+0x60 instead. Called from
 * game/ActorEventHandlerCluster_8002BE8C.c's OpSetActorSubStateAnglesAt0x58.
 */
void SetActorSubStateAnglesAt0x58(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = ctx->extraData;

    *(f32 *) ((u8 *) sub + 0x58) = kDegToRadAngle0x58 * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x5C) = value;
    *(f32 *) ((u8 *) sub + 0x60) = kDegToRadAngle0x58 * yawDeg;
}
