#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ActorManager.h"
#include "game/OpSetGameContextByte0x2F0.h"


/**
 * @note Address: 0x800285BC
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 into
 * g_actorManager->0xC's own +0x2F0 byte field. Same g_actorManager global
 * as game/FinishHitReaction.c. Reached only through
 * g_actorEventOpcodeTable, entry 177 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpSetGameContextByte0x2F0(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u8 *) ((u8 *) g_actorManager->primaryWidget + 0x2F0) = *(s32 *) (end - 4);
}
