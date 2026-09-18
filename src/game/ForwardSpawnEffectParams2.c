#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_80037184.h"


/**
 * @note Address: 0x8002C00C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Byte-identical shape to OpForwardSpawnEffectParams
 * (game/ForwardSpawnEffectParams.c) at a different target function,
 * including the dead first arg (r3 unused, real data is in r4).
 * Reached only through g_actorEventOpcodeTable, entry 264 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpForwardSpawnEffectParams2(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    fn_80037184(*(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
