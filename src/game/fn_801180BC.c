#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern void MaybeUnlinkTaskFromChannelList(SlotRecord *task);
extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c */

/**
 * @note Address: 0x801180BC
 * @note Size: 0xA0
 *
 * Links `a` onto the head of channel `channelIdx`'s active-task list
 * (lbl_8028CDC0[channelIdx*0xBC]+0x48, the same list
 * game/UnlinkTaskFromChannelList.c unlinks from) - if `a` was already
 * linked somewhere, unlinks it first (MaybeUnlinkTaskFromChannelList)
 * and sets its own field0x24 bit 0x20. Also clears an unnamed byte at
 * +0xED (between SlotRecord.h's `linked`/`channelIdx` pair) before
 * touching the list. Sets `a->linked`/`a->channelIdx` to mark it
 * linked to this channel. Real struct/field names beyond SlotRecord.h's
 * existing ones are unconfirmed; no caller found yet.
 *
 * NonMatching, 7/40 raw diffs: all logic/operands/branches confirmed
 * correct via full instruction diff. The sole real gap is retail using
 * `lwzu r0,0x48(r4)` (load-with-update, folding the "+0x48" into the
 * table-base register in the same instruction as the load) where every
 * source form tried here (a plain offset cast, a pointer pre-advanced
 * by `0x48/sizeof(void*)`) instead compiles to a separate address
 * computation plus a plain `lwz`/`stw` pair - a load/store-addressing-
 * mode choice, not a logic difference.
 */
void fn_801180BC(SlotRecord *a, u8 channelIdx) {
    u8 *headPtr;
    void *oldHead;

    if (a->linked != 0) {
        MaybeUnlinkTaskFromChannelList(a);
        a->field0x24 |= 0x20;
    }
    *((s8 *) a + 0xed) = 0;

    headPtr = lbl_8028CDC0 + (channelIdx * 0xbc);
    oldHead = *(void **) (headPtr + 0x48);
    a->next = oldHead;
    if (oldHead != NULL) {
        ((SlotRecord *) a->next)->prev = a;
    }
    a->prev = NULL;
    *(void **) (headPtr + 0x48) = a;
    *((s8 *) a + 0xee) = 0;
    a->linked = 1;
    a->channelIdx = channelIdx;
}
