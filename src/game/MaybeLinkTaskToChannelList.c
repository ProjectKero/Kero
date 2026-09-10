#include <dolphin/types.h>
#include <game/SlotRecord.h>
#include "game/UnlinkTaskFromChannelList.h"

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c */

/**
 * @note Address: 0x801180BC
 * @note Size: 0xA0
 *
 * Links `a` onto the head of channel `channelIdx`'s active-task list
 * (lbl_8028CDC0[channelIdx*0xBC]+0x48, the same list
 * game/UnlinkTaskFromChannelList.c unlinks from) - if `a` was already
 * linked somewhere, unlinks it first (MaybeUnlinkTaskFromChannelList)
 * and sets its own field0x24 bit 0x20. Also clears `field0xED`/`field0xEE`
 * (between SlotRecord.h's `linked`/`channelIdx` pair - real "fresh task"
 * resets, named here from this function's own evidence cross-referenced
 * against dsp/BuildDspCommandBuffer.c, see SlotRecord.h's own comment on
 * both) before/while touching the list. Sets `a->linked`/`a->channelIdx`
 * to mark it linked to this channel. No caller found yet.
 *
 * TRUE 100% (raw_bytes_match, 0/40 diffs). Was 7/40 raw diffs: the gap
 * was retail's `lwzu r0,0x48(r4)` (load-with-update, folding the "+0x48"
 * into the table-base register in the same instruction as the load,
 * then reusing that already-advanced register for the later store to
 * +0x0) - closed by writing the C as an explicit pointer pre-advance
 * (`oldHead = *(void **) (headPtr += 0x48);` then `*(void **) headPtr =
 * a;`, no `+0x48` re-added), same idiom as dolphin/dvd/dvdlow_6.c's
 * DI_COVER_STATUS fix. The remaining 2/40-word register-preference gap
 * (base-address computation split as `headPtr = lbl_8028CDC0; headPtr +=
 * channelIdx * 0xbc;` two statements instead of one combined
 * expression) was also a real, closable register-allocation effect, not
 * a permuter artifact - splitting it this way is the only variant tried
 * that reached 0 diffs.
 */
void MaybeLinkTaskToChannelList(SlotRecord *a, u8 channelIdx) {
    u8 *headPtr;
    void *oldHead;

    if (a->linked != 0) {
        MaybeUnlinkTaskFromChannelList(a);
        a->field0x24 |= 0x20;
    }
    a->field0xED = 0;

    headPtr = lbl_8028CDC0;
    headPtr += channelIdx * 0xbc;
    oldHead = *(void **) (headPtr += 0x48);
    a->next = oldHead;
    if (oldHead != NULL) {
        ((SlotRecord *) a->next)->prev = a;
    }
    a->prev = NULL;
    *(void **) headPtr = a;
    a->field0xEE = 0;
    a->linked = 1;
    a->channelIdx = channelIdx;
}
