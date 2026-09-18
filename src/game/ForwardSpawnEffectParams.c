#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_80058320.h"
#include "game/OpForwardSpawnEffectParams.h"


/**
 * @note Address: 0x8002BD50
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - unpacks 5 trailing fields from a
 * stack-relative request block ending at `end` (r4; an s32 at -0x14,
 * then 4 f32s at -0x10/-0xC/-8/-4) and forwards them to fn_80058320 -
 * same shape as OpForwardSpawnParams (game/ForwardSpawnParams.c)
 * and OpForwardActorInitValue's cluster. Reached only through
 * g_actorEventOpcodeTable, entry 243 (no direct `bl` callers found
 * anywhere else in the project). fn_80058320 not yet identified.
 */
void OpForwardSpawnEffectParams(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    fn_80058320(*(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
