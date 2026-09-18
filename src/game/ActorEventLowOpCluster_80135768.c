#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpAdd.h"
#include "game/OpAddAssignIndirect.h"
#include "game/OpAndAssignIndirect.h"
#include "game/OpDeallocateArgSlots.h"
#include "game/OpDereferenceTop.h"
#include "game/OpEnterFrame.h"
#include "game/OpOrAssignIndirect.h"
#include "game/OpRestoreFrame.h"
#include "game/OpStoreBelowToIndirect.h"
#include "game/OpStoreTopToIndirect.h"
#include "game/OpSubAssignIndirect.h"
#include "game/OpSwapTop2.h"
#include "game/OpXorAssignIndirect.h"

/**
 * @note Address: 0x80135768
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Binary stack-VM
 * arithmetic opcode: pops the top argSlots value, adds it into the
 * new top in place (`argSlots[idx-1] += argSlots[idx]`), then
 * decrements argSlotIndex - the plain-add sibling of
 * OpShiftRightArithmetic/OpShiftLeft in
 * game/ActorEventLowOpCluster_80135394.c.
 */
void OpAdd(ActorEventRecord *dest, void *stack) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] + dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135794
 * @note Size: 0x60
 * @note Match: 100%
 *
 * A "compound-assign through reference" stack-VM opcode: pops 2
 * argSlots values - `target` (one below top) and `rhs` (top). `target`
 * is itself a reference (same local-vs-global split as OpPushIndirect
 * in game/ActorEventLowOpCluster_80135394.c: < 0x1000 selects a local
 * argSlots index, >= 0x1000 selects an index into owner-relative
 * `field0x1C`), and this opcode XORs `rhs` INTO whatever `target`
 * refers to, in place - no result is pushed, argSlotIndex drops by 2
 * (both operands consumed). True 100% - needed each branch to
 * independently re-read `argSlots[argSlotIndex]` (not a shared cached
 * local) to match retail's own per-branch reload.
 */
void OpXorAssignIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] ^= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] ^= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801357F4
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `or`
 * instead of `xor`.
 */
void OpOrAssignIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] |= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] |= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135854
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `and`
 * instead of `xor`.
 */
void OpAndAssignIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] &= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] &= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801358B4
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but
 * subtracts `rhs` from the referenced target (`*target -= rhs`) instead
 * of XOR-ing it in.
 */
void OpSubAssignIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] -= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] -= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135914
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but adds
 * `rhs` into the referenced target (`*target += rhs`).
 */
void OpAddAssignIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] += dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] += dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135974
 * @note Size: 0x50
 * @note Match: 100%
 *
 * The plain-assignment sibling of the *AssignIndirect opcodes above:
 * stores `rhs` (top) directly into whatever `target` (one below top)
 * refers to, with no combine. Same local-vs-global reference split,
 * same argSlotIndex -= 2 (no result pushed).
 */
void OpStoreTopToIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] = dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] = dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801359C4
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Unary "dereference" stack-VM opcode: replaces the current top of
 * argSlots (a reference - same local-vs-global split as the other
 * opcodes in this file) with the value it refers to, in place.
 * argSlotIndex is unchanged (1 operand in, 1 result out).
 */
void OpDereferenceTop(ActorEventRecord *dest, void *stack) {
    s32 ref = dest->argSlots[dest->argSlotIndex];
    s32 value;

    if (ref >= 0x1000) {
        value = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[ref];
    } else {
        value = dest->argSlots[ref];
    }

    dest->argSlots[dest->argSlotIndex] = value;
}

/**
 * @note Address: 0x80135A04
 * @note Size: 0x50
 * @note Match: 100%
 *
 * The reversed-operand-order sibling of OpStoreTopToIndirect: TOP is
 * the reference this time (not one-below), and the value stored
 * through it comes from one-below-top. Same local-vs-global split,
 * same argSlotIndex -= 2.
 */
void OpStoreBelowToIndirect(ActorEventRecord *dest, void *stack) {
    s32 target = dest->argSlots[dest->argSlotIndex];

    if (target < 0x1000) {
        dest->argSlots[target] = dest->argSlots[dest->argSlotIndex - 1];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] = dest->argSlots[dest->argSlotIndex - 1];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135A54
 * @note Size: 0x28
 * @note Match: 100%
 *
 * "Restore frame" stack-VM opcode, the counterpart to OpEnterFrame
 * below: resets argSlotIndex to the saved frame-base value in
 * field0xC, decrements it by 1, then overwrites field0xC with
 * whatever value sat at that just-restored base slot (the caller's
 * own previously-saved frame link, popped off in turn) - unwinding
 * one level of the field0xC-linked frame chain OpEnterFrame builds.
 */
void OpRestoreFrame(ActorEventRecord *dest, void *stack) {
    s32 old;

    dest->argSlotIndex = dest->field0xC;
    old = dest->argSlotIndex;
    dest->argSlotIndex = old - 1;
    dest->field0xC = dest->argSlots[old];
}

/**
 * @note Address: 0x80135A7C
 * @note Size: 0x4C
 * @note Match: 98.95%
 *
 * "Enter frame" stack-VM opcode, the counterpart to OpRestoreFrame
 * above: pushes the CURRENT field0xC (the caller's frame base) onto
 * argSlots, sets field0xC to that just-pushed slot's own index
 * (establishing a new frame base linked back to the old one), then
 * reads one inline 16-bit operand from the code stream and adds it to
 * argSlotIndex - reserving that many additional local slots for the
 * new frame. Real logic 100% confirmed. NonMatching: 4 raw bytes
 * differ, a pure r5/r6 register-tiebreak between the cached `topIndex`
 * and `codes` pointer locals in the codeIndex-advance block - several
 * declaration/statement orderings tried, all either reproduced this
 * exact tie or regressed further.
 */
void OpEnterFrame(ActorEventRecord *dest, void *stack) {
    s32 savedFrame = dest->field0xC;
    s32 newIndex = dest->argSlotIndex + 1;
    s32 topIndex;
    s32 newCodeIndex;

    dest->argSlotIndex = newIndex;
    dest->argSlots[newIndex] = savedFrame;
    dest->field0xC = dest->argSlotIndex;
    topIndex = dest->argSlotIndex;
    newCodeIndex = dest->codeIndex + 1;
    {
        s16 *codes = dest->codes;

        dest->codeIndex = newCodeIndex;
        dest->argSlotIndex = topIndex + codes[newCodeIndex];
    }
}

/**
 * @note Address: 0x80135AC8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Swaps the top 2 argSlots values in place (argSlots[argSlotIndex] <->
 * argSlots[argSlotIndex-1]). argSlotIndex unchanged.
 */
void OpSwapTop2(ActorEventRecord *dest, void *stack) {
    s32 top = dest->argSlots[dest->argSlotIndex];
    s32 below = dest->argSlots[dest->argSlotIndex - 1];

    dest->argSlots[dest->argSlotIndex] = below;
    dest->argSlots[dest->argSlotIndex - 1] = top;
}

/**
 * @note Address: 0x80135AF4
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Reads one inline 16-bit operand from the code stream and subtracts
 * it from argSlotIndex directly - deallocating that many argSlots
 * without touching field0xC (unlike OpRestoreFrame's frame-aware
 * unwind above, this is a plain stack-pointer adjustment).
 */
void OpDeallocateArgSlots(ActorEventRecord *dest, void *stack) {
    s16 *codes = dest->codes;
    s32 newIndex = dest->codeIndex + 1;

    dest->codeIndex = newIndex;
    dest->argSlotIndex -= codes[newIndex];
}
