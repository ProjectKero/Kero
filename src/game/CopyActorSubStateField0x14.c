#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpCopyActorSubStateField0x14.h"

/**
 * @note Address: 0x8002BCA0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead. Copies `end`-4's own +0x14 u16 field
 * into `end`-8's own +0x14 u16 field (both `end`-4/-8 are direct
 * pointers here, not a further +0x74 chase). Reached only through
 * g_actorEventOpcodeTable, entry 122 (no direct `bl` callers found
 * anywhere else in the project). Real struct/field names unconfirmed.
 */
void OpCopyActorSubStateField0x14(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u16 *) (*(u8 **) (end - 8) + 0x14) = *(u16 *) (*(u8 **) (end - 4) + 0x14);
}
