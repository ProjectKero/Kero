#include <dolphin/types.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x800638D4
 * @note Size: 0x78
 *
 * Walks an actor pool-node list starting at `actor` (same node shape as
 * game/PoolNodeList.c/game/AllocActor.c: +0x4 next sibling, +0x10 flags,
 * +0x16 type byte). For each node whose type is 3 and whose flags word
 * has neither of bits 0x40/0x80 set, frees its extra-data buffer's
 * (+0x74) own +0x34 resource pointer via GameHeapFree if non-NULL, then
 * zeroes it - the standard "GameHeapFree(ptr); ptr = 0;" idiom (see
 * include/game/GameHeap.h). Real struct/field names beyond the ones
 * already confirmed by the sibling files above are unconfirmed.
 *
 * TRUE 100% - confirmed via raw_bytes_match, 0/30 instructions differ.
 */
void MaybeFreeType3ActorExtraDataResources(void *actor) {
    void *node = actor;

    do {
        if (*(u8 *) ((u8 *) node + 0x16) == 3 && !(*(s32 *) ((u8 *) node + 0x10) & 0xC0)) {
            void *extraData = *(void **) ((u8 *) node + 0x74);
            if (*(u32 *) ((u8 *) extraData + 0x34) != 0) {
                GameHeapFree(*(void **) ((u8 *) extraData + 0x34));
                *(u32 *) ((u8 *) extraData + 0x34) = 0;
            }
        }
        node = *(void **) ((u8 *) node + 4);
    } while (node != NULL);
}
