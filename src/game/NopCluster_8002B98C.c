#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/Nop_8002B98C.h"
#include "game/Nop_8002B990.h"
#include "game/Nop_8002B994.h"

/**
 * @note Address: 0x8002B98C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_8002B98C(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x8002B990
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of Nop_8002B98C above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void Nop_8002B990(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x8002B994
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of Nop_8002B990 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void Nop_8002B994(ActorEventRecord *record, void *stack) {
}
