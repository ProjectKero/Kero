#include <dolphin/types.h>
#include <string.h>
#include <game/ActorEventRecord.h>
#include "game/OpPushResult.h"
#include "game/OpStringEquals.h"

/**
 * @note Address: 0x8013568C
 * @note Size: 0xA0
 * @note Match: 99.70% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Binary stack-VM
 * opcode: pops the top 2 argSlots values (top = a string-table index,
 * one below = another string-table index), resolves each through
 * owner+8's own relative-offset table (`table + *(s32*)(table +
 * idx*4)` - same formula as the already-landed ResolveRelOffsetEntry/
 * OpInitOwnerHandleAndForwardResolvedOffset), strcmp()s them, and
 * pushes 1/0 for equal/not-equal - a real "compare two strings by
 * table index" opcode. Real logic 100% confirmed (control flow -
 * including the real per-branch duplicated decrement+store, not a
 * shared merge - matches instruction-for-instruction; writing the
 * push as an explicit if/else over strcmp()'s raw result, not a
 * `cmp == 0` boolean expression, was needed to stop MWCC from folding
 * it into a branchless cntlzw/srwi idiom retail doesn't use).
 * NonMatching: 4 raw bytes differ, a pure load-scheduling tie between
 * the two resolved-index reads (retail loads argSlots[argSlotIndex]
 * before argSlots[argSlotIndex-1]; several equivalent orderings/
 * pointer-arithmetic forms tried, all either reproduced this exact
 * tie or diverged further) - not chased further.
 */
void OpStringEquals(ActorEventRecord *dest, void *stack) {
    u8 *owner = (u8 *) dest->ownerPtr;
    u8 *table = *(u8 **) (owner + 8);
    s32 idxTop = dest->argSlots[dest->argSlotIndex];
    s32 idxBelow = dest->argSlots[dest->argSlotIndex - 1];
    char *strBelow = (char *) (table + *(s32 *) (table + idxBelow * 4));
    char *strTop = (char *) (table + *(s32 *) (table + idxTop * 4));
    s32 cmp = strcmp(strBelow, strTop);

    dest->argSlotIndex -= 1;
    if (cmp == 0) {
        dest->argSlots[dest->argSlotIndex] = 1;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0;
    }
}

/**
 * @note Address: 0x8013572C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unary stack-VM opcode: pushes dest->result onto argSlots. No inline
 * operand, no codeIndex advance - a plain "push the shared scratch
 * result" opcode, likely used right after a preceding opcode (from
 * either table) wrote a value into `result`.
 */
void OpPushResult(ActorEventRecord *dest, void *stack) {
    dest->argSlotIndex += 1;
    dest->argSlots[dest->argSlotIndex] = dest->result;
}
