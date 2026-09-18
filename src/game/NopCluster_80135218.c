#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/Nop_80135218.h"
#include "game/Nop_8013521C.h"

/**
 * @note Address: 0x80135218
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_80135218(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x8013521C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of Nop_80135218 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void Nop_8013521C(ActorEventRecord *record, void *stack) {
}
