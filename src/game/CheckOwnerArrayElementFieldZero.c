#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029E5C
 * @note Size: 0x24
 *
 * TRUE 100%. base = dest->ownerPtr (+0x28), element = base +
 * ARG(s32,1)*0x42C (the same 0x42C stride ActorEventRecord/
 * AllocCounted1068ByteArray's elements use elsewhere in this project -
 * real relationship, if any, between this array and either of those NOT
 * confirmed), and dest->result is set to 1 if element's own +0x530
 * field is zero, else 0 (a cntlzw/srwi "is-zero-as-1-or-0" idiom, not a
 * real shift value). Note the read offset (0x530) exceeds the element
 * stride (0x42C) - genuinely reads past one element's own bounds into
 * the next, not a bug in this reading; retail's own compiled code does
 * the exact same thing.
 *
 * Landed via the indexed-load-store plateau's documented recipe for
 * OFFSET(0x530) >= STRIDE(0x42C): re-derive index' = index+1,
 * remainder = 0x530 % 0x42C = 0x104, cast the base pointer ONCE to a
 * genuine 0x42C-sized struct type with the field pinned at offset
 * 0x104, and index with `elements[index+1].field0x104` - real
 * struct-array subscript syntax, not raw-pointer-arithmetic-then-cast.
 * MWCC then algebraically folds the `+1`'s extra `*0x42C` back into the
 * final load's immediate offset (0x104+0x42C=0x530) while computing the
 * base address with the ORIGINAL index, exactly matching retail. An
 * earlier attempt at this same `[index+1]` shape (documented as tried
 * and rejected before this fix landed) used a plain array cast rather
 * than a real struct type sized exactly to the stride - the struct
 * padding is what makes MWCC recognize the member access as legitimate
 * and fold the constant. Batch-mined from g_actorInitValueHandlers.
 */
typedef struct {
    u8 pad0[0x104];
    s32 field0x104;
    u8 pad1[0x42C - 0x104 - 4];
} OwnerArrayElement;

void MaybeCheckOwnerArrayElementFieldZero(ActorEventRecord *dest, s32 *list) {
    OwnerArrayElement *elements = (OwnerArrayElement *) dest->ownerPtr;
    dest->result = (elements[ARG(s32, 1) + 1].field0x104 == 0) ? 1 : 0;
}
