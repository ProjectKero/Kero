#include <dolphin/types.h>
#include <game/KeroVM.h>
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
 * Puts actor stack[-2]'s motion state in status 3 with limit stack[-1] and
 * no hooks (InitActorSubStateType3).
 */
void OpInitActorSubStateType3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorSubStateType3((Actor *) stack[-2], *(f32 *) &stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls the empty ApplyActorInitValue35 with stack[-1].
 */
void OpApplyActorInitValue35(KeroFiber *unused, void *ctx) {
    ApplyActorInitValue35(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-1]'s motion state status to 1
 * (SetActorExtraDataByteFlag0x10).
 */
void OpSetActorExtraDataByteFlag0x10(KeroFiber *unused, void *ctx) {
    SetActorExtraDataByteFlag0x10((void *) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Spawns a type-8 kind-0x1D actor under stack[-4] at (stack[-3],
 * stack[-2], stack[-1]) (SpawnPositionedEmitter); the result is the new
 * actor.
 */
void OpSpawnPositionedEmitter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) SpawnPositionedEmitter((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
