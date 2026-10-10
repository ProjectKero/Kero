#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MammothEventPause.h"

/**
 * @note Address: 0x8004E170
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeMammothEvent;
 * reached through g_keroNatives.
 */
void PauseMammothEvent(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/**
 * @note Address: 0x8004E15C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseMammothEvent;
 * reached through g_keroNatives.
 */
void ResumeMammothEvent(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}
