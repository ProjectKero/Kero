#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpStoreEventStateByte.h"

extern s8 lbl_8029C140;

/**
 * @note Address: 0x8002A34C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Real first arg (r3) is dead - stores the s32 at `end`-4 (a stack-
 * relative request block field like OpForwardSpawnEffectParams'
 * own trailing-field pattern) into lbl_8029C140, truncated to a byte.
 * Reached only through g_actorEventOpcodeTable, entry 465 (no direct
 * `bl` callers found anywhere else in the project). Real struct/field
 * names unconfirmed.
 */
void OpStoreEventStateByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    lbl_8029C140 = (s8) *(s32 *) (end - 4);
}
