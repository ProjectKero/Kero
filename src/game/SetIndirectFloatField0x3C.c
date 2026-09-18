#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetIndirectFloatField0x3C.h"

/**
 * @note Address: 0x80029A20
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x3c
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x3C(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x3c) = *(f32 *) (end - 4);
}
