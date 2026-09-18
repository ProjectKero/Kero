#include <dolphin/types.h>
#include <stddef.h>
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
 * @note Match: 100%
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
 * The scan loop's own walking pointer starts at `a` itself and applies
 * `texCacheSlots`'s own offset at each load via `offsetof`
 * (include/stddef.h - the real MSL header, freshly ported this
 * session) rather than via `a->texCacheSlots`-style field syntax -
 * matches retail's real compiled shape (offset applied per-load, not
 * folded into the loop pointer's own init) while still naming the
 * real field/type, not a bare magic-number cast.
 */
void fn_8013AFD4(TrackedObj *a) {
    s32 i;
    void *base;
    u8 *p;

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
    p = (u8 *) a;
    for (i = 0; i < 5; i++, p += 4) {
        s32 slot = *(s32 *) (p + offsetof(TrackedObj, texCacheSlots));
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
