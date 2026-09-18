#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ForwardVoidCallToFn800CD028.h"


/**
 * @note Address: 0x8002B5E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to ForwardToFn800CD028
 * (game/ActorInitValueSecondHopTargets.c).
 */
void ForwardVoidCallToFn800CD028(ActorEventRecord *record, void *stack) {
    ForwardToFn800CD028();
}
