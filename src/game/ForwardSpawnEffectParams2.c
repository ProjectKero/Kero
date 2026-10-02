#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetActorSubStateDirAndAngleAt0x48.h"
#include "game/OpSetActorSubStateDirAndAngleAt0x48.h"


/**
 * @note Address: 0x8002C00C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpForwardSpawnEffectParams
 * (game/ForwardSpawnEffectParams.c) at a different target function,
 * including the dead first arg (r3 unused, real data is in r4).
 * Reached only through g_actorEventOpcodeTable, entry 264 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpSetActorSubStateDirAndAngleAt0x48(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    SetActorSubStateDirAndAngleAt0x48((void *) *(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
