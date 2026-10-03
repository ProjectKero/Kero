#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ActorCounterByte0x1D_1.h"
#include "game/SetActorSubStateAnglesAt0x58.h"
#include "game/IsActorCode06InSecondPose.h"
#include "game/AnimateActorCode06ToFirstPose.h"
#include "game/AnimateActorCode06ToSecondPose.h"
#include "game/InitActorCode06.h"
#include "game/CountActorChainLength.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpForwardActorInitValue25.h"
#include "game/OpForwardActorInitValue26.h"
#include "game/OpDecrementActorCounterByte0x1D_1.h"
#include "game/OpIncrementActorCounterByte0x1D_1.h"
#include "game/OpSetActorSubStateAnglesAt0x58.h"
#include "game/OpInitActorCode6.h"
#include "game/OpForwardValueToDestField0x10_13.h"
#include "game/OpForwardValueToDestField0x10_18.h"


/**
 * @note Address: 0x8002BE8C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls IsActorCode06InSecondPose((void *) stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_13(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = IsActorCode06InSecondPose((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BEC0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to AnimateActorCode06ToSecondPose (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue25(ActorEventRecord *unused, void *ctx) {
    AnimateActorCode06ToSecondPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to AnimateActorCode06ToFirstPose (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue26(ActorEventRecord *unused, void *ctx) {
    AnimateActorCode06ToFirstPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c, formerly fn_80036E98) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_1(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c, formerly fn_80036EAC) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_1(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF50
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling InitActorCode06 here. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpInitActorCode6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitActorCode06((Actor *) stack[-3], (ActorCode6Slots *) ((u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BFA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls CountActorChainLength((void *) stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = CountActorChainLength((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BFDC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards to game/SetActorSubStateAnglesAt0x58.c (same shape as
 * game/ForwardIntThreeFloats1.c).
 */
void OpSetActorSubStateAnglesAt0x58(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x58((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
