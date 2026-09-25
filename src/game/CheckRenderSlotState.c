#include <dolphin/types.h>
#include "game/CheckRenderSlotState.h"
#include "game/fn_800B0A2C.h"

/**
 * @note Address: 0x800B0A2C
 * @note Size: 0x44
 * @note Match: 97.06% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps `node`
 * in r5 across the loop and the +0x10 field temp in r3, this swaps
 * them) after matching retail's exact branch senses and unsigned mask
 * compare - 8/17-instruction residual, accepted as an honest tiebreak.
 *
 * Walks the linked list starting at `*list` (same node shape as this
 * file's own CheckRenderSlotState: +0 next pointer, +0x16 state byte,
 * +0x10 flags word). For each node: if its state is NOT 2 and NOT 9
 * (the same pair CheckRenderSlotState itself checks), returns
 * immediately (stopping the whole walk). Otherwise, if the node's own
 * +0x10 flags word already has every bit of `mask` set, returns
 * immediately too. Otherwise ORs `mask` into the node's own +0x10 and
 * advances to the next node. Was previously unclaimed, address-
 * contiguous right after this file's own CheckRenderSlotState; 3 real
 * call sites confirmed (0x80037b8c and 2 siblings), all themselves
 * still fully unclaimed.
 */
void fn_800B0A2C(void **list, u32 mask) {
    u8 *node = (u8 *) *list;

    while (node != NULL) {
        s32 state = node[0x16];

        if (state != 2) {
            if (state != 9) {
                return;
            }
        }

        {
            u32 flags = *(u32 *) (node + 0x10);

            if ((flags & mask) == mask) {
                return;
            }

            *(s32 *) (node + 0x10) = flags | mask;
        }

        node = *(u8 **) node;
    }
}

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * If `*list` is non-NULL and its own state byte (+0x16) is 2 or 9,
 * sets flag bit 0x01000000 on its +0x10 field.
 */
void CheckRenderSlotState(void **list) {
    u8 *node = (u8 *) *list;

    if (node != NULL) {
        s32 state = node[0x16];
        if (state == 2 || state == 9) {
            *(s32 *) (node + 0x10) |= 0x01000000;
        }
    }
}
