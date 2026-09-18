#include <dolphin/types.h>

/**
 * @note Address: 0x8002E8FC
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Sibling of game/FindNthActorByTypeField.c's
 * MaybeFindNthActorByTypeField0x16 (immediately follows it in retail,
 * same list-walk logic) but with a plain pointer-return signature
 * instead of the ActorEventRecord/list[-N] one: walks the singly-linked
 * list at `container->8` (next-pointer at each node's own +4), looking
 * for the `wantedIndex`'th (0-indexed) node whose own +0x16 byte field
 * equals `typeValue`. Returns the matching node, or NULL if the list
 * runs out first. True 100%.
 */
void *fn_8002E8FC(void *container, s32 typeValue, s32 wantedIndex) {
    void *node = *(void **) ((u8 *) container + 8);
    s32 count = 0;

    while (node != NULL) {
        if (*(u8 *) ((u8 *) node + 0x16) == typeValue) {
            if (wantedIndex == count) {
                return node;
            }
            count++;
        }
        node = *(void **) ((u8 *) node + 4);
    }

    return NULL;
}
