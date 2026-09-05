#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SetActorSubStateAnglesAt0x80.h"
#include "game/MaybeSpawnMeshParticleBurstActor.h"
#include "game/fn_800583C0.h"


/**
 * @note Address: 0x8002BCB4
 * @note Size: 0x44
 *
 * Event-forwarder: unpacks 1 int argSlot and 4 float argSlots into
 * MaybeSpawnMeshParticleBurstActor (formerly fn_80039F0C - now
 * independently decompiled, see that file's own comment), storing its
 * return in dest->result. Same "spawn"-shaped argument pattern as the
 * other game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams4(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeSpawnMeshParticleBurstActor(list[-5], *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002BCF8
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues16(ActorEventRecord *dest, s32 *list) {
    fn_800583C0(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002BD20
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntThreeFloats1.c, forwarding to
 * game/SetActorSubStateAnglesAt0x80.c instead.
 */
void MaybeForwardIntThreeFloats3(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x80((void *) list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
