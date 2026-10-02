#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SetActorSubStateAnglesAt0x80.h"
#include "game/SpawnMeshParticleBurstActor.h"
#include "game/SetPositionVelocityRotateCallbackField.h"
#include "game/OpSetActorSubStateAnglesAt0x80.h"
#include "game/OpSpawnMeshParticleBurstActor.h"
#include "game/OpSetPositionVelocityRotateCallbackField.h"


/**
 * @note Address: 0x8002BCB4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: unpacks 1 int argSlot and 4 float argSlots into
 * SpawnMeshParticleBurstActor, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSpawnMeshParticleBurstActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnMeshParticleBurstActor(stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BCF8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpSetPositionVelocityRotateCallbackField(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetPositionVelocityRotateCallbackField(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002BD20
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards to game/SetActorSubStateAnglesAt0x80.c (same shape as
 * game/ForwardIntThreeFloats1.c).
 */
void OpSetActorSubStateAnglesAt0x80(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x80((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
