#include <dolphin/types.h>
#include <game/SlotRecord.h>
#include "game/UnlinkTaskFromChannelList.h"

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c */

/**
 * @note Address: 0x801180BC
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Links `a` onto the head of channel `channelIdx`'s active-task list
 * (lbl_8028CDC0[channelIdx*0xBC]+0x48) - if `a` was already linked
 * somewhere, unlinks it first (MaybeUnlinkTaskFromChannelList) and
 * sets its own field0x24 bit 0x20. Clears `field0xED`/`field0xEE`,
 * then sets `a->linked`/`a->channelIdx` to mark it linked to this
 * channel. The list-head pointer is pre-advanced by +0x48 in place
 * (`oldHead = *(void **) (headPtr += 0x48);`) to match retail's real
 * load-with-update addressing - do not fold the +0x48 back into a
 * separate offset expression.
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
