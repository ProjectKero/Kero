#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetIndirectFloatField0x28.h"
#include "game/SetIndirectFloatField0x2C.h"

/**
 * @note Address: 0x8002864C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 (a stack-relative request block field)
 * into `*(void**)(end-8)`'s own +0x2c field. The first argument is
 * dead. Part of a small cluster of byte-identical shapes at different
 * target offsets (see this file's siblings).
 */
void SetIndirectFloatField0x2C(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x2c) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x8002865C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x28
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x28(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x28) = *(f32 *) (end - 4);
}
