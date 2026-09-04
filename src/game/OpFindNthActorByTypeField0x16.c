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
 * TRUE 100% (2026-09-04, permuter-found). The old 1-instruction gap
 * (retail's "found" exit is a genuinely separate `bne`-then-
 * unconditional-`b` pair rather than one merged conditional branch)
 * closed via a redundant `container && container` no-op guard right
 * before `goto found` (forces the same branch-pair shape retail has -
 * MWCC otherwise always collapses it to a single `beq`), plus caching
 * `node`'s value into a `result` local at the top of every loop
 * iteration (and again at the natural loop exit) instead of reading
 * `node` directly at the `found:` label - this specific declaration
 * position (right after `typeValue`, before `wantedIndex`) and
 * every-iteration placement is what makes MWCC put `wantedIndex` in a
 * fresh register instead of reusing the dying `list` pointer's,
 * matching retail's real r4/r8 allocation exactly. Also needed
 * `wantedIndex == count` (not `count == wantedIndex`) to match retail's
 * `cmpw` operand order. raw_bytes_match confirmed identical.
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
