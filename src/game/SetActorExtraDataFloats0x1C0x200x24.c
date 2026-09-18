#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x8008748C
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Stores 3 floats into the actor's own extra-data buffer at
 * +0x1C/+0x20/+0x24 (a position-like triple). Confirmed caller is
 * OpConfigureRenderSlotFromCtx (game/ConfigureRenderSlotFromCtx.c),
 * forwarding 3 floats read from immediately before its own `ctx`
 * argument. Real field meaning unconfirmed beyond the offsets/widths.
 * `extraData` is re-read fresh for each store (not cached into a local)
 * - matches retail's own re-fetch shape, load-bearing for the match.
 */
void MaybeSetActorExtraDataFloats0x1C0x200x24(void *actor, f32 x, f32 y, f32 z) {
    *(f32 *) ((u8 *) ((Actor *) actor)->extraData + 0x1C) = x;
    *(f32 *) ((u8 *) ((Actor *) actor)->extraData + 0x20) = y;
    *(f32 *) ((u8 *) ((Actor *) actor)->extraData + 0x24) = z;
}
