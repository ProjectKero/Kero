#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/Thunk_8002B5E8.h"


/**
 * @note Address: 0x8002B5E8
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to Thunk_800CBD38
 * (game/ActorInitValueSecondHopTargets.c).
 */
void Thunk_8002B5E8(ActorEventRecord *record, void *stack) {
    Thunk_800CBD38();
}
