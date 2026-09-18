#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetIndirectFloatField0x40.h"

/**
 * @note Address: 0x80029A10
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x40
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x40(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x40) = *(f32 *) (end - 4);
}
