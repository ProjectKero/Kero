#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c */

/**
 * @note Address: 0x8011815C
 * @note Size: 0x60
 *
 * Unlinks a task/voice node from the channel's own "+0x48" task list - the
 * exact list BuildDspCommandBuffer.c itself walks via each node's +0xC as
 * "next" (see its own `temp_r17 = M2C_FIELD(var_r14, void **, 0xC)`
 * traversal) - confirming +0xC is this list's "next" pointer and (by the
 * symmetry below) +0x10 is its "prev" pointer; both now real SlotRecord
 * fields (game/SlotRecord.h). No-op if the task isn't currently linked
 * (`linked` == 0). If it has a predecessor (`prev`) that predecessor's own
 * `next` is repointed past it; otherwise it IS the list head, so the
 * owning channel record's own head pointer (lbl_8028CDC0[channelIdx * 0xBC]
 * + 0x48) is repointed instead. Symmetrically, if it has a successor
 * (`next`) that successor's `prev` is repointed to skip it. Finally clears
 * the `linked` flag so a second call is a no-op.
 *
 * Called from BuildDspCommandBuffer.c (fn_8011815C there) every time a
 * task finishes or is abandoned mid-frame, always paired with
 * MaybeInvokeAnimCallback(task, 0) - "notify the callback this task is
 * done, then take it off the active list."
 *
 * NonMatching, 6/24 words differ (raw_bytes_match; corrected 2026-09-02 -
 * an earlier version of this comment had the gap backwards). Real gap:
 * retail actually RE-READS task->prev from memory for the final
 * "next->prev = prev" store instead of reusing the register `prev` was
 * already cached in - our compile was smarter and reused the live
 * register, which cost 4 bytes (92 vs retail's 96). Forcing the same
 * redundant re-read (`task->prev` instead of the `prev` local at the final
 * store) closed the whole tail (everything from the "channelIdx" branch's
 * join point onward is now byte-identical). Residual 6-word gap is
 * confined to the "task is list head" branch's own register rotation
 * (retail: channelIdx in r0, table base/accumulator in r4, next-pointer in
 * r5; ours: same 3 roles rotated onto r5/r4/r0 plus an extra r6) - a clean
 * register-allocation tie-break. Retyping `task` from `void *` to
 * `SlotRecord *` (2026-09-03, consolidation pass) reconfirmed this gap is
 * unchanged - raw_bytes_match is identical before and after (same 6-word
 * residual) - so the struct-typed signature is kept. Ran the permuter
 * against this exact residual twice: first a bounded ~11.6k-iteration
 * run plateaued at base score 40. UPDATE 2026-09-06: a longer ~27k-
 * iteration run beat that verdict - a false negative from too short a
 * run, per this project's standing "don't trust a short run's silence"
 * rule. Found score 40 -> 30 via an inert
 * `if ((task->next && task->next) && task->next) {}` perturbation
 * (genuinely load-bearing for the register allocator, no logical
 * meaning - removing it regresses the match) plus an explicit
 * `(unsigned int)` cast on the `0x48` literal. Still not byte-exact
 * (98.33% -> 98.75% fuzzy) - the residual register-rotation gap in the
 * "task is list head" branch persists, just smaller.
 */
void MaybeUnlinkTaskFromChannelList(SlotRecord *task) {
    SlotRecord *prev;
    SlotRecord *next;

    if (task->linked == 0) {
        return;
    }

    prev = (SlotRecord *) task->prev;
    if (prev != NULL) {
        prev->next = task->next;
    } else {
        u8 channelIdx = task->channelIdx;
        if ((task->next && task->next) && task->next) {
        }
        *(void **) (lbl_8028CDC0 + (channelIdx * 0xBC) + ((unsigned int) 0x48)) = task->next;
    }

    next = (SlotRecord *) task->next;
    if (next != NULL) {
        next->prev = task->prev;
    }

    task->linked = 0;
}
