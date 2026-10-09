#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/OpStoreEventStateByte.h"
#include "game/StoreEventStateByte.h"

/**
 * @note Address: 0x8002A34C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - stores the s32 at `end`-4 (a stack- relative
 * request block field like OpAddActorCode1CLaunch' own trailing-field
 * pattern) into g_useEventTick, truncated to a byte.
 */
void OpStoreEventStateByte(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_useEventTick = (u8) *(s32 *) (end - 4);
}
