#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002C308
 * @note Size: 0x34
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Sets or clears bit 0x400 of g_levelData's
 * own `+4` flags word, based on whether `list[-1]` is non-zero.
 */
void OpToggleGameSystemFlag0x400(ActorEventRecord *dest, s32 *list) {
    if (ARG(s32, 1) != 0) {
        *(u32 *) ((u8 *) g_levelData + 4) |= 0x400;
    } else {
        *(u32 *) ((u8 *) g_levelData + 4) &= ~0x400;
    }
}
