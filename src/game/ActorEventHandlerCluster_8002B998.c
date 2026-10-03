#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ActorCounterByte0x1D_2.h"
#include "game/ActorCounterByte0x1D_4.h"
#include "game/ActorCounterByte0x1E_1.h"
#include "game/SetActorSubStateAnglesAt0x44.h"
#include "game/SetProjectileVelocity.h"
#include "game/SpawnActorCode08Emitter.h"
#include "game/InitActorCode08.h"
#include "game/SpawnActorCode0FWithTextures.h"
#include "game/SpawnScaledActorCopy.h"
#include "game/InitActorCode09.h"
#include "game/SpawnActorCopy.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpDecrementActorCounterByte0x1D_4.h"
#include "game/OpIncrementActorCounterByte0x1D_4.h"
#include "game/OpDecrementActorCounterByte0x1E_1.h"
#include "game/OpIncrementActorCounterByte0x1E_1.h"
#include "game/OpDecrementActorCounterByte0x1D_2.h"
#include "game/OpIncrementActorCounterByte0x1D_2.h"
#include "game/OpSetActorSubStateAnglesAt0x44.h"
#include "game/OpSetProjectileVelocity.h"
#include "game/OpForwardResolvedOffsetCall1.h"
#include "game/OpSpawnScaledActorCopy.h"
#include "game/OpSpawnActorCode0FWithTextures.h"
#include "game/OpForwardSoundParams6.h"
#include "game/OpForwardSpawnParamsWithChannels.h"
#include "game/OpSpawnActorCopy.h"


/**
 * @note Address: 0x8002B998
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_4 (game/ActorCounterByte0x1D_4.c, formerly fn_8004E15C) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_4(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_4 (game/ActorCounterByte0x1D_4.c, formerly fn_8004E170) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_4(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9E0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: forwards 3 argSlots values into SpawnActorCopy, storing
 * its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSpawnActorCopy(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCopy((Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002BA20
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 1 more argSlot
 * into a callee), calling SpawnActorCode0FWithTextures here (2-arg variant). Reached
 * only through g_actorEventOpcodeTable.
 */
void OpSpawnActorCode0FWithTextures(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode0FWithTextures((Actor *) stack[-2], (s32 *) ((u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002BA74
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling SpawnScaledActorCopy here. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSpawnScaledActorCopy(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnScaledActorCopy((Actor *) stack[-3], (Actor *) stack[-2], (s32 *) ((u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002BACC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1E_1 (game/ActorCounterByte0x1E_1.c, formerly fn_80043884) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1E_1(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1E_1 (game/ActorCounterByte0x1E_1.c, formerly fn_80043898) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1E_1(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BB14
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: unpacks 3 int argSlots plus, for the remaining 3
 * argSlots (each treated as a pointer), each one's own +0x14 u16
 * field into InitActorCode09, storing its return in dest->result. Reached
 * only through g_actorEventOpcodeTable.
 */
void OpForwardSpawnParamsWithChannels(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitActorCode09((Actor *) stack[-6], stack[-5], stack[-4],
        *(u16 *) ((u8 *) (void *) stack[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-1] + 0x14));
}

/**
 * @note Address: 0x8002BB6C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards to game/SetActorSubStateAnglesAt0x44.c (same shape as
 * game/ForwardIntThreeFloats1.c).
 */
void OpSetActorSubStateAnglesAt0x44(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x44((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BB9C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (1 pointer, 2 float) directly to the
 * already-named SetProjectileVelocity (game/SetProjectileVelocity.c), no
 * result stored.
 */
void OpSetProjectileVelocity(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetProjectileVelocity((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BBC8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: unpacks 1 int argSlot and 1 float argSlot into
 * SpawnActorCode08Emitter, storing its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSoundParams6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode08Emitter((Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BC00
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_2 (game/ActorCounterByte0x1D_2.c, formerly fn_80042558) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_2(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC24
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_2 (game/ActorCounterByte0x1D_2.c, formerly fn_8004256C) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_2(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC48
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: resolves an argSlot-encoded relative offset against
 * dest->ownerPtr via ResolveRelOffsetEntry, adds 4, and forwards it
 * plus 2 more argSlots into InitActorCode08, storing its return in
 * dest->result - same shape as the OpForwardResolvedOffsetCallN
 * family. Reached only through g_actorEventOpcodeTable.
 */
void OpForwardResolvedOffsetCall1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitActorCode08((Actor *) stack[-3], (s32 *) ((u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-2]) + 4), stack[-1]);
}
