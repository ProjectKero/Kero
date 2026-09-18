#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/GameState.h"
#include "game/OpSetLevelDataFloatField0x8600.h"

/**
 * @note Address: 0x80025D88
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - writes the f32 at `end`-4 (a stack-
 * relative request block field) into g_levelData's own +0x8600 field.
 * Reached only through g_actorEventOpcodeTable, entry 493 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpSetLevelDataFloatField0x8600(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) ((u8 *) g_levelData + 0x8600) = *(f32 *) (end - 4);
}
