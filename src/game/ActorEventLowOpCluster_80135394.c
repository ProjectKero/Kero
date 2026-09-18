#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/AllocWidgetRecord.h"
#include "game/sweep_800BA7E8.h"
#include "game/OpBitwiseNot.h"
#include "game/OpInitOwnerHandleClearFlagAndForwardResolvedOffset.h"
#include "game/OpPushGlobal.h"
#include "game/OpPushImmediate32.h"
#include "game/OpPushIndirect.h"
#include "game/OpPushLocal.h"
#include "game/OpShiftLeft.h"
#include "game/OpShiftRightArithmetic.h"

/**
 * @note Address: 0x80135394
 * @note Size: 0x34
 * @note Match: 66.77%
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch table
 * at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). This is a real
 * stack-VM binary opcode: pops the top argSlots value as the shift
 * amount (argSlotIndex indexes the current top directly, unlike the
 * high table's post-push `list[-1]` convention), decrements
 * argSlotIndex, then replaces the new top in place with
 * `top >> poppedShiftAmount` (arithmetic, `sraw`). Real logic 100%
 * confirmed (verified instruction-by-instruction against ground-truth
 * disasm). NonMatching: 6 raw bytes differ, all within the address-
 * computation prologue - retail computes the popped-operand's address
 * via one register cached from BEFORE the argSlotIndex store, ours
 * schedules that load earlier; tried several statement reorderings
 * (explicit `old`/`old-1` locals, an intermediate address-of local,
 * reading via `argSlotIndex+1`), each either reproduced this same
 * scheduling tie or regressed to a structurally different (but
 * shorter) shared-base-register form - a genuine MWCC scheduling
 * tie-break, not a missing-logic gap.
 */
void OpShiftRightArithmetic(ActorEventRecord *dest, void *stack) {
    s32 rhs = dest->argSlots[dest->argSlotIndex];

    dest->argSlotIndex -= 1;
    dest->argSlots[dest->argSlotIndex] >>= rhs;
}

/**
 * @note Address: 0x801353C8
 * @note Size: 0x34
 * @note Match: 66.77%
 *
 * Byte-for-byte identical shape to OpShiftRightArithmetic above, but
 * `slw` (logical shift left) instead of `sraw`. Same NonMatching
 * class/residual as that sibling - see its own comment.
 */
void OpShiftLeft(ActorEventRecord *dest, void *stack) {
    s32 rhs = dest->argSlots[dest->argSlotIndex];

    dest->argSlotIndex -= 1;
    dest->argSlots[dest->argSlotIndex] <<= rhs;
}

/**
 * @note Address: 0x801353FC
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Unary stack-VM opcode: complements the current top of argSlots in
 * place (`nor r0,r0,r0` = bitwise NOT). No push/pop - argSlotIndex is
 * unchanged, confirming argSlots[argSlotIndex] (not argSlotIndex-1) is
 * this table's own "current top" slot.
 */
void OpBitwiseNot(ActorEventRecord *dest, void *stack) {
    dest->argSlots[dest->argSlotIndex] = ~dest->argSlots[dest->argSlotIndex];
}

/**
 * @note Address: 0x80135418
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Reads one inline 16-bit operand from the code stream
 * (codes[codeIndex+1]) and uses it as `field0xC + operand` to fetch a
 * value from argSlots. If that fetched value is < 0x1000, treats it as
 * a second argSlots index and re-fetches (local-variable dereference);
 * otherwise treats it as `0x1000 +` an index into the owner-relative
 * `field0x1C` table (global/constant dereference, same
 * value-minus-0x1000 split point OpPushGlobal below uses
 * unconditionally). Pushes whichever value that resolves to, then
 * advances codeIndex past the inline operand. True 100% - the global-
 * dereference branch needed `field0x1C - 0x4000` expressed as a
 * shifted-base pointer (index `value` directly) rather than
 * `field0x1C[value - 0x1000]` to fold the constant into the load's own
 * immediate field instead of a separate runtime subtract+lwzx.
 */
void OpPushIndirect(ActorEventRecord *dest, void *stack) {
    s32 operand = dest->codes[dest->codeIndex + 1];
    s32 value = dest->argSlots[dest->field0xC + operand];
    s32 result;

    if (value >= 0x1000) {
        result = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[value];
    } else {
        result = dest->argSlots[value];
    }

    dest->argSlotIndex += 1;
    dest->argSlots[dest->argSlotIndex] = result;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135494
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Reads one inline 16-bit operand and pushes argSlots[field0xC +
 * operand] directly (a "load local" opcode - the direct,
 * statically-known-local sibling of OpPushIndirect's runtime-resolved
 * fetch).
 */
void OpPushLocal(ActorEventRecord *dest, void *stack) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = dest->argSlots[dest->field0xC + operand];
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x801354E8
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Reads one inline 16-bit operand and pushes
 * `((s32*)field0x1C)[operand - 0x1000]` directly (a "load global/
 * constant" opcode - the direct, statically-known-global sibling of
 * OpPushIndirect's runtime-resolved fetch; same `-0x1000` index-space
 * split OpPushIndirect uses for its own large-value branch). True
 * 100% - same shifted-base-pointer addressing technique as
 * OpPushIndirect's own global branch.
 */
void OpPushGlobal(ActorEventRecord *dest, void *stack) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[operand];
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135538
 * @note Size: 0x50
 * @note Match: 98.00%
 *
 * Reads two inline 16-bit code words (codes[codeIndex+1]/[+2]) and
 * combines them into one 32-bit value (`hi << 16 | (lo & 0xffff)`),
 * pushing it as a literal immediate - a "push 32-bit constant" opcode
 * spanning 2 code words, advancing codeIndex by 2 instead of 1. Real
 * logic 100% confirmed. NonMatching: 6 raw bytes differ, a pure r5/r6
 * register-tiebreak in the merge (retail: lo in r5, hi<<16-then-merged
 * result in r6; ours: opposite pairing) - `(u16)lo | (hi << 16)`
 * assigned through an explicit `combined` local written in that exact
 * order was needed just to stop MWCC's rlwimi-with-embedded-shift
 * peephole from firing (which produced a shorter, structurally
 * different 76-byte form); several other operand/statement orderings
 * tried, none broke the remaining r5/r6 tie.
 */
void OpPushImmediate32(ActorEventRecord *dest, void *stack) {
    s32 lo = dest->codes[dest->codeIndex + 1];
    s32 hi = dest->codes[dest->codeIndex + 2];
    s32 combined;

    dest->argSlotIndex += 1;
    combined = (u16) lo;
    combined |= hi << 16;
    dest->argSlots[dest->argSlotIndex] = combined;
    dest->codeIndex += 2;
}

/**
 * @note Address: 0x80135588
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * The low table's own sibling of
 * game/ActorInitValueHandlers.c's OpInitOwnerHandleAndForwardResolvedOffset
 * (identical lazy owner-handle-allocation block: owner+0x4D8 slot,
 * owner+0x52C-indexed owner+0x4EC lookup forwarded to AllocWidgetRecord,
 * owner+0x4E8 callback), but sourcing its resolved-offset index from
 * this record's OWN stack top (argSlots[argSlotIndex], popped at the
 * end) instead of an external `list[-1]`, and CLEARING slotObj's own
 * +0x20 0x8000 bit (`clrlwi`) instead of setting it - the inverse
 * polarity of the high-table sibling. True 100%.
 */
void OpInitOwnerHandleClearFlagAndForwardResolvedOffset(ActorEventRecord *dest, void *stack) {
    u8 *owner = (u8 *) dest->ownerPtr;
    u32 *slot = (u32 *) (owner + 0x4D8);

    if (*slot == 0) {
        u16 idx = *(u16 *) (owner + 0x52C);
        u16 *entry = (u16 *) (owner + 0x4EC + idx * 8);
        u32 result = (u32) AllocWidgetRecord(entry[0], entry[1], entry[2], entry[3]);

        *slot = result;
        if (result != 0) {
            void (*cb)(s32) = *(void (**)(s32)) (owner + 0x4E8);

            if (cb != NULL) {
                cb(*slot);
            }
        }
    }

    *(s32 *) (owner + 0x4D4) = 1;

    if (*slot != 0) {
        u8 *table = *(u8 **) (owner + 8);
        void *resolved = table + *(s32 *) (table + dest->argSlots[dest->argSlotIndex] * 4);
        void *slotObj = (void *) *slot;

        dest->flags1 |= 0x10;
        dest->flags2 |= 0xC0;
        *(u16 *) ((u8 *) slotObj + 0x20) &= ~0x8000;
        fn_800BA7E8(slotObj, (u32) resolved, 0);
    }

    dest->argSlotIndex -= 1;
}
