#include <dolphin/types.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c */

/**
 * @note Address: 0x8011815C
 * @note Size: 0x60
 *
 * Unlinks a task/voice node (SlotRecord-shaped, per BuildDspCommandBuffer.c's
 * own circumstantial-evidence note on this same +0xEC/+0xEF/+0xC/+0x10
 * offset family) from the channel's own "+0x48" task list - the exact
 * list BuildDspCommandBuffer.c itself walks via each node's +0xC as
 * "next" (see its own `temp_r17 = M2C_FIELD(var_r14, void **, 0xC)`
 * traversal) - confirming +0xC is this list's "next" pointer and (by the
 * symmetry below) +0x10 is its "prev" pointer. No-op if the task isn't
 * currently linked (+0xEC == 0). If it has a predecessor (+0x10) that
 * predecessor's own "next" (+0xC) is repointed past it; otherwise it IS
 * the list head, so the owning channel record's own head pointer
 * (lbl_8028CDC0[+0xEF * 0xBC] + 0x48) is repointed instead. Symmetrically,
 * if it has a successor (+0xC) that successor's "prev" (+0x10) is
 * repointed to skip it. Finally clears the "linked" flag (+0xEC) so a
 * second call is a no-op.
 *
 * Called from BuildDspCommandBuffer.c (fn_8011815C there) every time a
 * task finishes or is abandoned mid-frame, always paired with
 * MaybeInvokeAnimCallback(task, 0) - "notify the callback this task is
 * done, then take it off the active list."
 *
 * NonMatching, 6/24 words differ (raw_bytes_match; corrected 2026-09-02 -
 * an earlier version of this comment had the gap backwards). Real gap:
 * retail actually RE-READS task+0x10 from memory for the final
 * "next->prev = prev" store instead of reusing the register `prev` was
 * already cached in - our compile was smarter and reused the live
 * register, which cost 4 bytes (92 vs retail's 96). Forcing the same
 * redundant re-read (`*(void**)(task+0x10)` instead of the `prev` local
 * at the final store) closed the whole tail (everything from the
 * "channelIdx" branch's join point onward is now byte-identical).
 * Residual 6-word gap is confined to the "task is list head" branch's
 * own register rotation (retail: channelIdx in r0, table base/accumulator
 * in r4, next-pointer in r5; ours: same 3 roles rotated onto r5/r4/r0
 * plus an extra r6) - a clean register-allocation tie-break, a good
 * permuter candidate if revisited.
 */
void MaybeUnlinkTaskFromChannelList(void *task) {
    void *prev;
    void *next;

    if (*(u8 *) ((u8 *) task + 0xEC) == 0) {
        return;
    }

    prev = *(void **) ((u8 *) task + 0x10);
    if (prev != NULL) {
        *(void **) ((u8 *) prev + 0xC) = *(void **) ((u8 *) task + 0xC);
    } else {
        u8 channelIdx = *(u8 *) ((u8 *) task + 0xEF);
        *(void **) (lbl_8028CDC0 + (channelIdx * 0xBC) + 0x48) = *(void **) ((u8 *) task + 0xC);
    }

    next = *(void **) ((u8 *) task + 0xC);
    if (next != NULL) {
        *(void **) ((u8 *) next + 0x10) = *(void **) ((u8 *) task + 0x10);
    }

    *(u8 *) ((u8 *) task + 0xEC) = 0;
}
