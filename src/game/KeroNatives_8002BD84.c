#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/ActorCounterByte0x1D_5.h"
#include "game/SetSlimyBounceSpeed.h"
#include "game/InitBlizzardMonster.h"
#include "game/GetKeroResource.h"
#include "game/OpDecrementActorCounterByte0x1D_5.h"
#include "game/OpIncrementActorCounterByte0x1D_5.h"
#include "game/OpInitBlizzardMonster.h"
#include "game/OpSetSlimyBounceSpeed.h"


/**
 * @note Address: 0x8002BD84
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDCC
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] the Blizzard Monster (InitBlizzardMonster), its
 * shape slots from resource stack[-2] (past its 4-byte header) and its
 * param stack[-1]; the result is the actor.
 */
void OpInitBlizzardMonster(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitBlizzardMonster((Actor *) stack[-3], (ActorCode1CSlots *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BE24
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the Slimy actor stack[-2]'s body.unk5C to stack[-1]
 * (SetSlimyBounceSpeed).
 */
void OpSetSlimyBounceSpeed(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetSlimyBounceSpeed((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}
