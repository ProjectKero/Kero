#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern s8 lbl_8029C140;

/**
 * @note Address: 0x8002A34C
 * @note Size: 0xC
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Real first arg (r3) is dead - stores the s32 at `end`-4 (a stack-
 * relative request block field like MaybeForwardSpawnEffectParams'
 * own trailing-field pattern) into lbl_8029C140, truncated to a byte.
 * No direct bl callers found - likely function-pointer-table
 * referenced. Real struct/field names unconfirmed.
 */
void MaybeStoreEventStateByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    lbl_8029C140 = (s8) *(s32 *) (end - 4);
}
