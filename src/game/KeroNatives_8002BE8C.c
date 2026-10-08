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
 * Returns 1 if the Slimy stack[-1]'s state byte (extraData + 0x1C) is at
 * least 7, else 0 (IsSlimyInSecondPose).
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
 * Starts the Slimy stack[-1] animating to its second pose
 * (AnimateSlimyToSecondPose).
 */
void OpAnimateSlimyToSecondPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToSecondPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the Slimy stack[-1] animating to its first pose
 * (AnimateSlimyToFirstPose).
 */
void OpAnimateSlimyToFirstPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToFirstPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF50
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] a Slimy (InitSlimy), its shape slots from resource
 * stack[-2] (past its 4-byte header) and its param stack[-1]; the result
 * is the actor.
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
 * Returns how many tiny tees are chained after actor stack[-1]
 * (CountActorChainLength).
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
 * Sets the tiny tee stack[-4]'s launch spreads: aim (degrees) stack[-3],
 * speed stack[-2] and angle (degrees) stack[-1] (SetTinyTeeLaunchSpread).
 */
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTinyTeeLaunchSpread((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
