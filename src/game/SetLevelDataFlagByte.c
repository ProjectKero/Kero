#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x8002763C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeSetGlobalStateFlagByte
 * (game/ActorEventHandlerCluster_80026E2C.c's MaybeSetGlobalStateFlagByte), but targets g_levelData's own +2
 * byte field instead. Real first arg (r3) is dead. No direct bl
 * callers found - likely function-pointer-table referenced.
 */
void MaybeSetLevelDataFlagByte(s32 unused, u8 *end) {
    *(s8 *) ((u8 *) g_levelData + 2) = (s8) *(s32 *) (end - 4);
}
