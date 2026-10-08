#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/ActorCounterByte0x1D_1.h"
#include "game/SetTinyTeeLaunchSpread.h"
#include "game/IsSlimyInSecondPose.h"
#include "game/AnimateSlimyToFirstPose.h"
#include "game/AnimateSlimyToSecondPose.h"
#include "game/InitSlimy.h"
#include "game/CountActorChainLength.h"
#include "game/GetKeroResource.h"
#include "game/OpAnimateSlimyToSecondPose.h"
#include "game/OpAnimateSlimyToFirstPose.h"
#include "game/OpDecrementActorCounterByte0x1D_1.h"
#include "game/OpIncrementActorCounterByte0x1D_1.h"
#include "game/OpSetTinyTeeLaunchSpread.h"
#include "game/OpInitSlimy.h"
#include "game/OpIsSlimyInSecondPose.h"
#include "game/OpCountActorChainLength.h"


/**
 * @note Address: 0x8002BE8C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls IsSlimyInSecondPose((void *) stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_keroNatives.
 */
void OpIsSlimyInSecondPose(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = IsSlimyInSecondPose((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BEC0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to AnimateSlimyToSecondPose (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_keroNatives dispatch table (0x80166C58, 508 entries).
 */
void OpAnimateSlimyToSecondPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToSecondPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to AnimateSlimyToFirstPose (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_keroNatives dispatch table (0x80166C58, 508 entries).
 */
void OpAnimateSlimyToFirstPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToFirstPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c, formerly fn_80036E98) (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_keroNatives dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c, formerly fn_80036EAC) (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_keroNatives dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF50
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same shape as game/KeroNatives_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->owner
 * via GetKeroResource, adds 4, forwards it plus 2 more stack
 * into a callee), calling InitSlimy here. Reached only through
 * g_keroNatives.
 */
void OpInitSlimy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSlimy((Actor *) stack[-3], (SlimySlots *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BFA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls CountActorChainLength((void *) stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_keroNatives.
 */
void OpCountActorChainLength(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = CountActorChainLength((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BFDC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards to game/SetTinyTeeLaunchSpread.c (same shape as
 * game/ForwardIntThreeFloats1.c).
 */
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTinyTeeLaunchSpread((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
