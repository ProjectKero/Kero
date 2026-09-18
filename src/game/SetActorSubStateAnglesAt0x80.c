#include <dolphin/types.h>
#include "game/Actor.h"

extern const f32 kDegToRadAngle0x80;

/**
 * @note Address: 0x80058300
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Byte-identical shape to game/SetActorSubStateAnglesAt0x6C.c,
 * offset group +0x80/+0x84/+0x88 instead. Called from
 * game/ActorEventHandlerCluster_8002BCB4.c's OpForwardIntThreeFloats3.
 */
void SetActorSubStateAnglesAt0x80(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = ((Actor *) ctx)->extraData;

    *(f32 *) ((u8 *) sub + 0x80) = kDegToRadAngle0x80 * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x84) = value;
    *(f32 *) ((u8 *) sub + 0x88) = kDegToRadAngle0x80 * yawDeg;
}
