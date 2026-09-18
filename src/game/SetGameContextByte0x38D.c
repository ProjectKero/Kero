#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ActorManager.h"
#include "game/OpSetGameContextByte0x38D.h"


/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpSetGameContextByte0x2F0
 * (game/SetGameContextByte0x2F0.c), offset +0x38D instead. Reached
 * only through g_actorEventOpcodeTable, entry 274 (no direct `bl`
 * callers found anywhere else in the project).
 */
void OpSetGameContextByte0x38D(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u8 *) ((u8 *) g_actorManager->primaryWidget + 0x38D) = *(s32 *) (end - 4);
}
