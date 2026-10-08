#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/InitActorSubStateType3.h"
#include "game/NopActorInitTargetCluster_80087868.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/OpApplyActorInitValue35.h"
#include "game/OpSetActorExtraDataByteFlag0x10.h"
#include "game/OpInitActorSubStateType3.h"
#include "game/OpSpawnPositionedEmitter.h"

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards 1 int and 1 float argSlots value (float in 2nd position) to
 * InitActorSubStateType3 with 2 hardcoded-zero trailing arguments (same
 * always-zero-arg ABI pattern as game/HitSnake.c).
 */
void OpInitActorSubStateType3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorSubStateType3((Actor *) stack[-2], *(f32 *) &stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpAssignResultsPlaceScaleRecords
 * (game/ForwardActorInitValue.c), forwarding to ApplyActorInitValue35 instead
 * (a real forwarded argument, not a signature mismatch).
 */
void OpApplyActorInitValue35(ActorEventRecord *unused, void *ctx) {
    ApplyActorInitValue35(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to SetActorExtraDataByteFlag0x10 (same shape as
 * OpAssignResultsPlaceScaleRecords, game/ForwardActorInitValue.c). Reached
 * through the g_actorEventOpcodeTable dispatch table (0x80166C58, 508
 * entries).
 */
void OpSetActorExtraDataByteFlag0x10(ActorEventRecord *unused, void *ctx) {
    SetActorExtraDataByteFlag0x10((void *) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 1 int and 3
 * float argSlots values to SpawnPositionedEmitter, storing its return into
 * dest->result - part of the ForwardSoundParamsN family (shared
 * "N ints/floats forwarded to a sound helper" shape).
 */
void OpSpawnPositionedEmitter(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) SpawnPositionedEmitter((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
