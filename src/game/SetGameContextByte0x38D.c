#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ActorManager.h"


/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Byte-identical shape to MaybeSetGameContextByte0x2F0
 * (game/SetGameContextByte0x2F0.c), offset +0x38D instead.
 */
void MaybeSetGameContextByte0x38D(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u8 *) ((u8 *) g_actorManager->primaryWidget + 0x38D) = *(s32 *) (end - 4);
}
