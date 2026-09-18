#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c */

/**
 * @note Address: 0x8011815C
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Unlinks a task/voice node from the channel's own "+0x48" task list - the
 * exact list BuildDspCommandBuffer.c itself walks via each node's +0xC as
 * "next" (see its own `temp_r17 = M2C_FIELD(var_r14, void **, 0xC)`
 * traversal) - confirming +0xC is this list's "next" pointer and (by the
 * symmetry below) +0x10 is its "prev" pointer; both now real SlotRecord
 * fields (game/SlotRecord.h). No-op if the task isn't currently linked
 * (`linked` == 0). If it has a predecessor (`prev`) that predecessor's own
 * `next` is repointed past it; otherwise it IS the list head, so the owning
 * channel record's own head pointer (lbl_8028CDC0[channelIdx * 0xBC] + 0x48)
 * is repointed instead. Symmetrically, if it has a successor (`next`) that
 * successor's `prev` is repointed to skip it. Finally clears the `linked`
 * flag so a second call is a no-op.
 *
 * Called from BuildDspCommandBuffer.c (fn_8011815C there) every time a task
 * finishes or is abandoned mid-frame, always paired with
 * MaybeInvokeAnimCallback(task, 0) - "notify the callback this task is done,
 * then take it off the active list."
 *
 * Retail re-reads `task->prev` from memory for the final `next->prev = prev`
 * store instead of reusing the register `prev` was already cached in -
 * reproduced here by re-reading `task->prev` instead of the `prev` local at
 * that final store. An inert `if ((task->next && task->next) && task->next)
 * {}` perturbation is genuinely load-bearing for the register allocator (no
 * logical meaning - removing it regresses the match), together with an
 * explicit `(unsigned int)` cast on the `0x48` literal. The "task is list
 * head" branch's own register rotation needs 3 further artificial
 * perturbations with no confirmed basis in real retail source -
 * `nextField`/`channelRecord`/`nextVal` are register-allocator nudges, not
 * real retail locals: (1) `nextField = &task->next` materialized once, near
 * the top, and dereferenced for the final `next = *nextField` read instead of
 * a second plain `task->next` field access - even though `task->next` is
 * never mutated anywhere in this function (so both forms are logically
 * identical); (2) splitting the channel-head store's address computation into
 * a named `channelRecord` pointer local instead of one inline `lbl_8028CDC0 +
 * channelIdx*0xBC + 0x48` expression; (3) capturing `task->next` into
 * `nextVal` before the inert if-check instead of reading it fresh at the
 * store. None of these change behavior - they are purely there to reproduce
 * retail's exact register choices.
 */
void MaybeUnlinkTaskFromChannelList(SlotRecord *task) {
    SlotRecord *prev;
    SlotRecord *next;
    void **nextField;
    u8 *channelRecord;
    void *nextVal;

    if (task->linked == 0) {
        return;
    }

    nextField = (void **) &task->next;
    prev = (SlotRecord *) task->prev;
    if (prev != NULL) {
        prev->next = task->next;
    } else {
        u8 channelIdx = task->channelIdx;
        channelRecord = lbl_8028CDC0;
        channelRecord = channelIdx * 0xBC + channelRecord;
        nextVal = task->next;
        if ((task->next && task->next) && task->next) {
        }
        *(void **) (channelRecord + (unsigned int) 0x48) = nextVal;
    }

    next = (SlotRecord *) *nextField;
    if (next != NULL) {
        next->prev = task->prev;
    }

    task->linked = 0;
}
