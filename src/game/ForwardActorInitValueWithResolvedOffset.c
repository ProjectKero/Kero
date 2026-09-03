#include <dolphin/types.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/ActorEventRecord.h"

extern void fn_8006F550(s32, s32, s32); /* still undecompiled */

/**
 * @note Address: 0x80026B38
 * @note Size: 0x44
 *
 * Confirmed member of the g_actorInitValueHandlers dispatch table
 * (0x80166C58, 508 entries, see include/game/ActorEventRecord.h) - no
 * direct `bl` callers found (expected, called only through the table),
 * but this exact function's address is present in the table at index
 * 439. Same "(ActorEventRecord *dest, s32 *list)" handler shape as
 * every other landed table entry: `list[-1]`/`list[-2]`/`list[-3]` are
 * `argSlots[argSlotIndex-1]` etc (real array indexing into `dest`'s own
 * argSlots), and `arg0[10]` is `dest->ownerPtr` (offset 0x28, s32 index
 * 10) - confirmed real usage of ResolveRelOffsetEntry(ownerPtr, relOffset)
 * exactly as ActorEventRecord.h's own ownerPtr field comment documents.
 * Forwards `(list[-3], list[-2], ResolveRelOffsetEntry(ownerPtr, list[-1]))`
 * to fn_8006F550 (still undecompiled, real purpose unconfirmed). True
 * 100%. Real name unconfirmed beyond the table membership and confirmed
 * field usage above.
 */
void OpForwardActorInitValueWithResolvedOffset(ActorEventRecord *dest, s32 *list) {
    fn_8006F550(ARG(s32, 3), ARG(s32, 2), ResolveRelOffsetEntry((s32) dest->ownerPtr, ARG(s32, 1)));
}

extern void fn_8006F650(void); /* still undecompiled */

/**
 * @note Address: 0x80026B7C
 * @note Size: 0x10
 *
 * Sibling table entry (index 438, code 0x1B6) right before
 * OpForwardActorInitValueWithResolvedOffset above in the g_actorInitValueHandlers table (0x1B7) -
 * a trivial void(void) forwarder to fn_8006F650 (still undecompiled),
 * ignoring both of the dispatcher's own (dest, list) arguments entirely
 * - same "handler doesn't need its own args" shape as this project's
 * other bare `Thunk_XXXXXXXX(void)` table-entry forwarders (e.g.
 * Thunk_8002ABF4 -> Thunk_800CC500). True 100%.
 */
void OpForwardActorInitValueWithResolvedOffsetAlt(void) {
    fn_8006F650();
}
