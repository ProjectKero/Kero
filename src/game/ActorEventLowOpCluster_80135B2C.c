#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpAddAlt.h"
#include "game/OpBitwiseAnd.h"
#include "game/OpBitwiseOr.h"
#include "game/OpCall.h"
#include "game/OpLessOrEqual.h"
#include "game/OpGreaterOrEqual.h"
#include "game/OpDivide.h"
#include "game/OpEqual.h"
#include "game/OpGreaterThan.h"
#include "game/OpJumpOrTerminate.h"
#include "game/OpJumpRelative.h"
#include "game/OpJumpRelative2.h"
#include "game/OpJumpRelativeIfNonZero.h"
#include "game/OpJumpRelativeIfZero.h"
#include "game/OpLessThan.h"
#include "game/OpLogicalAnd.h"
#include "game/OpLogicalNot.h"
#include "game/OpLogicalOr.h"
#include "game/OpModulo.h"
#include "game/OpMultiply.h"
#include "game/OpNotEqual.h"
#include "game/OpPushImmediate16.h"
#include "game/OpPushImmediateWord.h"
#include "game/OpPushLocalRef.h"
#include "game/OpSetHighBit.h"
#include "game/OpSubtract.h"
#include "game/OpXor.h"

/**
 * @note Address: 0x80135B2C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Reads one inline
 * 16-bit operand and pushes `field0xC + operand` itself (a local-
 * variable REFERENCE/index, not its dereferenced value).
 */
void OpPushLocalRef(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = dest->field0xC + operand;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135B74
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The same as OpPushImmediate32 (game/ActorEventLowOpCluster_80135394.c):
 * pushes the 32-bit immediate in the next two code words.
 */
void OpPushImmediateWord(ActorEventRecord *dest) {
    u16 lo = dest->codes[dest->codeIndex + 1];
    s32 hi = dest->codes[dest->codeIndex + 2];
    s32 combined;

    dest->argSlotIndex += 1;
    combined = lo;
    combined |= hi << 16;
    dest->argSlots[dest->argSlotIndex] = combined;
    dest->codeIndex += 2;
}

/**
 * @note Address: 0x80135BC4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline sign-extended 16-bit code word and pushes it
 * directly as a literal - the 1-word-immediate sibling of
 * OpPushImmediateWord above.
 */
void OpPushImmediate16(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = operand;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135C04
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * A real control-flow opcode. If argSlotIndex > 3 (i.e. there is at
 * least one call frame active below the initial 3-word "0x2a" seed
 * pushed by the dispatcher's lazy-bind step - see
 * include/game/ActorEventRecord.h's top comment), pops the top
 * argSlots value and jumps to it (`codeIndex = value - 1`, the `-1`
 * cancelling the dispatcher's own unconditional post-handler
 * `codeIndex += 1`) - a real "return"/unconditional-jump-to-popped-
 * address opcode. Otherwise (at the outermost frame, nothing left to
 * return to), sets flags1's 0x80 bit instead, ending this record's
 * opcode stream for the frame.
 */
void OpJumpOrTerminate(ActorEventRecord *dest) {
    if (dest->argSlotIndex > 3) {
        s32 old = dest->argSlotIndex;
        s32 target;

        dest->argSlotIndex = old - 1;
        target = dest->argSlots[old];
        dest->codeIndex = target - 1;
    } else {
        dest->flags1 |= 0x80;
    }
}

/**
 * @note Address: 0x80135C40
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * A real "call" opcode: pushes `codeIndex + 3` (the return address -
 * this opcode's own codeIndex plus its 2 inline operand words plus 1,
 * matching the dispatcher's own post-handler `codeIndex += 1`), then
 * reads a 32-bit absolute jump target from those same 2 inline code
 * words and jumps to it (`codeIndex = target - 1`, again cancelling
 * the dispatcher's own trailing increment). Counterpart to
 * OpJumpOrTerminate's "return" above.
 */
void OpCall(ActorEventRecord *dest) {
    s32 returnAddr;
    s32 lo;
    s32 hi;
    s32 target;

    dest->argSlotIndex += 1;
    returnAddr = dest->codeIndex + 3;
    dest->argSlots[dest->argSlotIndex] = returnAddr;
    lo = dest->codes[dest->codeIndex + 1];
    hi = dest->codes[dest->codeIndex + 2];
    target = (u16) lo | (hi << 16);
    dest->codeIndex = target - 1;
}

/**
 * @note Address: 0x80135C90
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump: reads one inline sign-extended 16-bit
 * offset and adds it directly to codeIndex (no push/pop).
 */
void OpJumpRelative(ActorEventRecord *dest) {
    s32 offset = dest->codes[dest->codeIndex + 1];

    dest->codeIndex += offset;
}

/**
 * @note Address: 0x80135CB0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Conditional relative jump: pops the top argSlots value; if nonzero,
 * reads one inline sign-extended 16-bit offset and adds it to
 * codeIndex (same formula as OpJumpRelative); if zero, just advances
 * codeIndex past the inline operand without jumping.
 */
void OpJumpRelativeIfNonZero(ActorEventRecord *dest) {
    s32 old = dest->argSlotIndex;
    s32 cond;

    dest->argSlotIndex = old - 1;
    cond = dest->argSlots[old];

    if (cond != 0) {
        s32 offset = dest->codes[dest->codeIndex + 1];

        dest->codeIndex += offset;
    } else {
        dest->codeIndex += 1;
    }
}

/**
 * @note Address: 0x80135D00
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The inverse-condition sibling of OpJumpRelativeIfNonZero above: jumps
 * when the popped value is ZERO instead of nonzero.
 */
void OpJumpRelativeIfZero(ActorEventRecord *dest) {
    s32 old = dest->argSlotIndex;
    s32 cond;

    dest->argSlotIndex = old - 1;
    cond = dest->argSlots[old];

    if (cond == 0) {
        s32 offset = dest->codes[dest->codeIndex + 1];

        dest->codeIndex += offset;
    } else {
        dest->codeIndex += 1;
    }
}

/**
 * @note Address: 0x80135D50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump like OpJumpRelative, but to
 * `codeIndex + offset - 1`: after the dispatcher's trailing
 * `codeIndex += 1` this lands exactly on `codeIndex + offset`, one
 * before OpJumpRelative's target, so the two opcodes count `offset`
 * from different bases.
 */
void OpJumpRelative2(ActorEventRecord *dest) {
    s32 idx = dest->codeIndex;
    s32 offset = dest->codes[idx + 1];

    idx = offset + idx;
    dest->codeIndex = idx - 1;
}

/**
 * @note Address: 0x80135D74
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a != b`.
 */
void OpNotEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a != b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135DAC
 * @note Size: 0x34
 *
 * Pops `b` and replaces `a` below it with `a == b`.
 */
void OpEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a == b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135DE0
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a <= b` (signed).
 */
void OpLessOrEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a <= b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E18
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a < b` (signed).
 */
void OpLessThan(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a < b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E54
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a >= b` (signed).
 */
void OpGreaterOrEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a >= b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E8C
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a > b` (signed).
 */
void OpGreaterThan(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a > b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135EC8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise XOR: pops 2 argSlots values, XORs them, stores in
 * place of the new top - the plain (non-indirect-reference) sibling of
 * OpXorAssignIndirect in game/ActorEventLowOpCluster_80135768.c.
 */
void OpXor(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] ^ dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135EF4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical AND (not bitwise): pops 2 argSlots
 * values, pushes 1 if BOTH are nonzero, else 0.
 */
void OpLogicalAnd(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] && dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135F34
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical OR (not bitwise): pops 2 argSlots values, pushes 1 if EITHER
 * is nonzero, else 0.
 */
void OpLogicalOr(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] || dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135F74
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Unary in-place opcode: sets bit 31 of the current top of argSlots.
 * argSlotIndex unchanged.
 */
void OpSetHighBit(ActorEventRecord *dest) {
    dest->argSlots[dest->argSlotIndex] |= (s32) 0x80000000u;
}

/**
 * @note Address: 0x80135F90
 * @note Size: 0x20
 *
 * Replaces the top of the stack with its logical not.
 */
void OpLogicalNot(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx] = !dest->argSlots[idx];
}

/**
 * @note Address: 0x80135FB0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise AND: pops 2 argSlots values, ANDs them, stores in
 * place of the new top - the plain sibling of OpAndAssignIndirect.
 */
void OpBitwiseAnd(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] & dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135FDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise OR: pops 2 argSlots values, ORs them, stores in place
 * of the new top - the plain sibling of OpOrAssignIndirect.
 */
void OpBitwiseOr(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] | dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80136008
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Pops the divisor and replaces the new top with the remainder; a zero
 * divisor gives INT_MAX instead.
 */
void OpModulo(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    if (rhs != 0) {
        dest->argSlots[dest->argSlotIndex] %= rhs;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0x7FFFFFFF;
    }
}

/**
 * @note Address: 0x80136068
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Pops the divisor and divides the new top by it; a zero divisor gives
 * INT_MAX instead.
 */
void OpDivide(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    if (rhs != 0) {
        dest->argSlots[dest->argSlotIndex] /= rhs;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0x7FFFFFFF;
    }
}

/**
 * @note Address: 0x801360C0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and subtracts it from the new top.
 */
void OpSubtract(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] -= rhs;
}

/**
 * @note Address: 0x801360F4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and multiplies the new top by it.
 */
void OpMultiply(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] *= rhs;
}

/**
 * @note Address: 0x80136128
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and adds it to the new top: a second ADD opcode,
 * written as a pop rather than as OpAdd (game/ActorEventLowOpCluster_80135768.c)
 * is, so it compiles differently.
 */
void OpAddAlt(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] += rhs;
}
