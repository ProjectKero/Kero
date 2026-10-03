#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetActorCode06LaunchParams.h"
#include "game/OpForwardSpawnParams.h"


/**
 * @note Address: 0x8002BE4C
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Forwards 8 fields located immediately BEFORE `ctx` (an s32 at -0x20
 * followed by 7 floats spanning -0x1C..-4, i.e. the 0x20 bytes right before
 * this pointer) to SetActorCode06LaunchParams (still auto-blob passthrough, not
 * independently landed) - same pattern as OpForwardActorPoolValue. Real
 * struct/field names unconfirmed - shape (id + 7 floats) suggests a
 * spawn/transform parameter block.
 */
void OpForwardSpawnParams(ActorEventRecord *unused, void *ctx) {
    SetActorCode06LaunchParams(*(s32 *) ((u8 *) ctx - 0x20),
                *(f32 *) ((u8 *) ctx - 0x1C),
                *(f32 *) ((u8 *) ctx - 0x18),
                *(f32 *) ((u8 *) ctx - 0x14),
                *(f32 *) ((u8 *) ctx - 0x10),
                *(f32 *) ((u8 *) ctx - 0xC),
                *(f32 *) ((u8 *) ctx - 8),
                *(f32 *) ((u8 *) ctx - 4));
}
