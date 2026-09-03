#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002E8B0
 * @note Size: 0x4C
 *
 * Batch-mined from g_actorInitValueHandlers. Walks a singly-linked
 * list starting at `list[-3]`'s own `+8` field (next-pointer at each
 * node's own `+4`), looking for the `list[-1]`'th (0-indexed) node
 * whose own `+0x16` byte field equals `list[-2]`. Writes the matching
 * node pointer into `dest->result`, or 0 if the list runs out before
 * that many matches are found.
 *
 * NOT byte-matched (1 instruction/4 bytes short): retail's "found"
 * exit is a genuinely separate `bf eq`-then-unconditional-`b` pair
 * (skip the increment, then a distinct jump to the store) rather than
 * one merged conditional branch straight to the store; every
 * source-level phrasing tried here (`if (count == wanted) goto
 * found;`, and the inverted `if (count != wanted) {count++;} else
 * {goto found;}`) gets collapsed by MWCC into a single `bt eq` branch
 * regardless. The redundant `node = NULL;` right after the loop
 * (confirmed necessary - without it retail's own redundant `li r4, 0`
 * on the natural-exit path doesn't appear at all) is the correct fix
 * for a real, independently-confirmed structural difference; this
 * remaining one-instruction gap looks like the same class of
 * MWCC -O4 branch-merging quirk documented elsewhere in this project.
 */
void OpFindNthActorByTypeField0x16(ActorEventRecord *dest, s32 *list) {
    void *container = (void *) ARG(s32, 3);
    s32 typeValue = ARG(s32, 2);
    s32 wantedIndex = ARG(s32, 1);
    void *node = *(void **) ((u8 *) container + 8);
    s32 count = 0;

    while (node != NULL) {
        if (*(u8 *) ((u8 *) node + 0x16) == typeValue) {
            if (count == wantedIndex) {
                goto found;
            }
            count++;
        }
        node = *(void **) ((u8 *) node + 4);
    }
    node = NULL;

found:
    dest->result = (s32) node;
}
