#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ActorCounterByte0x1D_5.h"
#include "game/SetActorExtraDataFloatField0x78.h"
#include "game/InitBlizzardMonster.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpDecrementActorCounterByte0x1D_5.h"
#include "game/OpIncrementActorCounterByte0x1D_5.h"
#include "game/OpInitBlizzardMonster.h"
#include "game/OpSetActorExtraDataFloatField0x78.h"


/**
 * @note Address: 0x8002BD84
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_5 (game/ActorCounterByte0x1D_5.c, formerly fn_80059068) (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_5(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_5 (game/ActorCounterByte0x1D_5.c, formerly fn_8005907C) (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_5(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDCC
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling InitBlizzardMonster here. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpInitBlizzardMonster(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitBlizzardMonster((Actor *) stack[-3], (ActorCode1CSlots *) ((u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BE24
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-2] (actor pointer) and stack[-1] (float) to
 * SetActorExtraDataFloatField0x78 (game/SetActorExtraDataFloatField0x78.c) -
 * this is that function's previously-unidentified caller.
 */
void OpSetActorExtraDataFloatField0x78(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetActorExtraDataFloatField0x78((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}
