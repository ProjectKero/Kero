#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/GameState.h"
#include "game/OpSetLevelDataFlagByte.h"

/**
 * @note Address: 0x8002763C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpSetGlobalStateFlagByte
 * (game/ActorEventHandlerCluster_80026E2C.c), but targets
 * g_levelData's own +2 byte field instead. The first arg (r3) is
 * dead. Reached only through g_actorEventOpcodeTable, entry 213 (no
 * direct `bl` callers found anywhere else in the project).
 */
void OpSetLevelDataFlagByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s8 *) ((u8 *) g_levelData + 2) = (s8) *(s32 *) (end - 4);
}
