#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002E8B0
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Walks a singly-linked list starting at `list[-3]`'s own `+8` field
 * (next-pointer at each node's own `+4`), looking for the
 * `list[-1]`'th (0-indexed) node whose own `+0x16` byte field equals
 * `list[-2]`. Writes the matching node pointer into `dest->result`,
 * or 0 if the list runs out before that many matches are found. The
 * redundant `if (container && container) {}` guard right before
 * `goto found`, and caching `node` into a `result` local every
 * iteration rather than only at `found:`, are both required to
 * reproduce retail's real branch shape and register allocation - do
 * not simplify them away.
 */
void OpFindNthActorByTypeField0x16(ActorEventRecord *dest, s32 *list) {
    void *container = (void *) ARG(s32, 3);
    s32 count = 0;
    s32 typeValue = ARG(s32, 2);
    s32 result;
    s32 wantedIndex = ARG(s32, 1);
    void *node = *(void **) ((u8 *) container + 8);

    while (node != NULL) {
        result = (s32) node;
        if (*(u8 *) ((u8 *) node + 0x16) == typeValue) {
            if (wantedIndex == count) {
                if (container && container) {
                }
                goto found;
            }
            count++;
        }
        node = *(void **) ((u8 *) node + 4);
    }

    node = NULL;
    result = (s32) node;

found:
    dest->result = result;
}
