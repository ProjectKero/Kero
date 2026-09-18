#include <dolphin/types.h>
#include "game/fn_8013AFD4.h"
#include "game/GameHeap.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/TrackedObj.h"

extern u8 lbl_8029A810[0x1420];
extern const f32 lbl_8029FED4;

/**
 * @note Address: 0x8013AFD4
 * @note Size: 0xD0
 * @note Match: 95%
 *
 * First-time decompile of a previously fully-unclaimed gap - the
 * `TrackedObj` destructor (game/TrackedObj.h; see
 * game/MaybeResetActorManager.c's `fn_8013AFD4(base->trackedObj)` call
 * site). Frees `a`'s own 2 heap buffers if set (clearing each
 * afterward), resets `texCacheSlots[0..4]` to -1, then loops over
 * those SAME 5 (now already -1) slots calling
 * GetMessageTexCacheSlot(RenderState.messageTexCacheBase, slot) and
 * clearing the returned entry's own +0x14 field whenever a slot value
 * is non-negative - retail's own compiled order means this loop body
 * never actually runs (the slots were just unconditionally reset to
 * -1 immediately above), reproduced here exactly rather than
 * "optimized away" since real retail bytes have it. Finishes by
 * resetting the Vec3 (posX/Y/Z) to 0, unk68 to -1, unk50 to 0, and
 * unk27 to 0.
 *
 * NonMatching, 2 real word diffs: retail's loop pointer starts at `a`
 * itself (offset applied at each LOAD inside the loop: `lwz r4,
 * 0x54(r28)`), while `p = a->texCacheSlots` (real struct-field array
 * access) computes the address ONCE at initialization instead (`addi
 * r28, r27, 0x54` then `lwz r4, 0x0(r28)`) - genuinely not
 * reproducible via any legal C struct-member-access expression (tried
 * both a pointer-walk over the array field and direct `a->texCacheSlots[i]`
 * indexing, worse at 8 diffs). Kept as real struct-field access anyway
 * per this project's standing priority (real struct shape over exact
 * byte match) - a raw `(u8*)a`-cast pointer-walk DOES reach TRUE 100%
 * here but throws away the struct field identity for this one loop.
 * CONFIRMED genuine plateau via decomp-permuter (2026-09-18, ~7000+
 * candidates across a genetic-mode run): best score never approached
 * byte-exact, and the single best-scoring candidate found was
 * semantically invalid (moved `p = a->texCacheSlots;` to AFTER the
 * loop that dereferences `p`, an uninitialized-pointer bug that merely
 * scored well under the text-similarity metric) - not a missed
 * permutation, a real dead end for this specific struct-field form.
 */
void fn_8013AFD4(TrackedObj *a) {
    s32 i;
    void *base;
    s32 *p;

    if (a->buffer0 != NULL) {
        GameHeapFree(a->buffer0);
        a->buffer0 = NULL;
    }
    if (a->buffer1 != NULL) {
        GameHeapFree(a->buffer1);
        a->buffer1 = NULL;
    }

    a->texCacheSlots[0] = -1;
    a->texCacheSlots[1] = -1;
    a->texCacheSlots[2] = -1;
    a->texCacheSlots[3] = -1;
    a->texCacheSlots[4] = -1;

    base = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
    p = a->texCacheSlots;
    for (i = 0; i < 5; i++, p++) {
        s32 slot = *p;
        if (slot >= 0) {
            s32 *entry = (s32 *) GetMessageTexCacheSlot(base, slot);
            *entry = -1;
        }
    }

    a->posX = lbl_8029FED4;
    a->posY = lbl_8029FED4;
    a->posZ = lbl_8029FED4;
    a->unk68 = -1;
    a->unk50 = 0;
    a->unk27 = 0;
}
