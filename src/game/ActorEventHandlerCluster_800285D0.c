#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GetBoundsCheckedTableEntry.h"
#include "game/ActorManager.h"
#include "game/OpForwardSpawnActorFromPool.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x10.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x1C.h"

/**
 * @note Address: 0x800285D0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards
 * g_actorManager's own +0x58 field (a pool/type id) plus `stack[-1]`
 * to GetBoundsCheckedTableEntry (the same spawn helper used by
 * game/SpawnActorFromList.c), passing g_actorManager itself as the
 * 3rd arg; stores the returned actor pointer into dest->result.
 */
void OpForwardSpawnActorFromPool(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = GetBoundsCheckedTableEntry((s32) g_actorManager->spawnRecordTable, stack[-1], g_actorManager);
}

/**
 * @note Address: 0x8002860C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read; instead uses its own target pointer from
 * `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh
 * before each store - a real difference between these two "identical-
 * looking" siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x10/0x30/0x38 (same shape, different
 * target offset). Writes 3 consecutive f32 fields (+0x1C/+0x20/+0x24,
 * likely a Vec3) from stack[-3]/stack[-2]/stack[-1]. Reached only
 * through g_actorEventOpcodeTable, entry 60 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetVec3FieldViaIndirectPtr0x1C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x1C) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x20) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x24) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002862C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read; instead uses its own target pointer from
 * `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh
 * before each store - a real difference between these two "identical-
 * looking" siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x1C/0x30/0x38 (same shape, different
 * target offset). Writes 3 consecutive f32 fields (+0x10/+0x14/+0x18,
 * likely a Vec3) from stack[-3]/stack[-2]/stack[-1]. Reached only
 * through g_actorEventOpcodeTable, entry 59 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetVec3FieldViaIndirectPtr0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x10) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x14) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x18) = *(f32 *) &stack[-1];
}
