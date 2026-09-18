#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpSetActorSubStateWord0x0.h"

/**
 * @note Address: 0x800294A0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Same +0x74 indirection as OpSetActorSubStateByte0x5/0x4
 * (including the dead first arg), but writes the full s32 (not
 * truncated) into offset 0 instead of a byte field. Reached only
 * through g_actorEventOpcodeTable, entry 31 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetActorSubStateWord0x0(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s32 *) (*(u8 **) (*(u8 **) (end - 8) + 0x74)) = *(s32 *) (end - 4);
}
