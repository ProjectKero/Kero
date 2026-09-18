#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012D7E0.h"

extern u8 lbl_8029A810[0x1420];
/* real 4-arg signature confirmed via disasm - r3 (this function's own
 * `entry` param) is never overwritten before this call, so it's still
 * live as the real 1st argument; m2c's own guess of a 2-arg
 * fn_8012D7E0(1, flags|0x100) missed it (the classic K&R dead-register
 * trap, see kero_no_kr_functions memory). */
extern f32 lbl_8029ED90;
extern f32 lbl_8029ED94;
extern f32 lbl_8029ED98;

/**
 * @note Address: 0x800B98D8
 * @note Size: 0xEC
 * @note Match: 91.80%
 *
 * Real behavior partially understood - named/landed via disasm+m2c
 * without full confidence in every field's exact role, hence "Maybe".
 * `entry` is treated as a small struct: +0x0 gets `srcPtr` stored
 * directly, +0x8 is a texture-cache index passed to GetMessageTexCacheSlot
 * (the same RenderState.messageTexCacheBase, +0x1168 - include/game/
 * RenderPipelineState.h - texture-array lookup used by game/
 * MessageTextureCache.c). Calls fn_8012D7E0(entry, 1, flags|0x100)
 * up front (real purpose unconfirmed - a mode/state setter of some
 * kind, not yet independently landed). If the texture-cache slot exists and
 * its own +0x20 sub-pointer is non-NULL: resets a "fade progress"
 * float at slot+0x14 to lbl_8029ED90, clears 2 bytes at
 * subPtr+0xD/+0xE, computes an alpha-ish byte via
 * `(s8)(lbl_8029ED94 * (lbl_8029ED98 - progress))` and stores it at
 * both slot+0x3 and slot+0xF, and sets slot+0x4 = -1 (an "active"
 * sentinel, matching the fade-lerp shape seen in
 * game/CreateFadeTask.c's own countdown - looks like this starts a
 * texture fade-out transition for the cache slot). Regardless of the
 * first lookup's outcome, re-looks-up the SAME slot again and (if
 * found) sets 4 bytes in its +0x20 sub-struct (offsets 0/1/4/5) to the
 * constant 2 (a state enum value, exact meaning unconfirmed).
 * `entry->unk20` is deliberately re-read fresh via a real pointer
 * dereference each time it's used as a pointer (never cached in a
 * local) - matches this project's established "always re-fetch a
 * nested pointer field" tell (see kero_dont_cache_pointer_fields
 * memory). Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B7C90_text.s).
 *
 * REAL SIGNATURE IS 4-ARG, not 3 - resolved 2026-09-18 after
 * cross-referencing all 11 real callers (previously only
 * game/Message.c's FlushTextRingSegment1/FlushTextRingSegment2 were
 * checked, both of which never touch r3 at all - their own `entry`
 * parameter forwards straight through unmodified, exactly the
 * "hidden register forward" idiom already established for ArcSinPoly's
 * float case, just via an integer register here). `size` (r5) is a
 * real value every one of the 11 callers computes and passes, but this
 * function's own body never reads it - a genuine wider-caller/
 * narrower-callee dead argument (see kero_wider_caller_type_than_callee_storage
 * memory), not evidence of a 3-arg ABI. The previously-tried "dummy 3rd
 * parameter to shift flags into r6" fix was on the right track but
 * incomplete (didn't also fix FlushTextRingSegment1/2's own dropped
 * `entry` forward) - see that function's own updated comment. Fixing
 * this closed FlushTextRingSegment1/2 to TRUE 100% each (the old "6/14,
 * register-number-shift-by-one tie-break" framing was entirely caused
 * by the dropped argument, not a real register-allocation plateau).
 * Also fixed the final 4-store block's own `entry->0x20` field to
 * re-fetch fresh before each store instead of caching in a local
 * (matches the SAME re-fetch convention this file's first usage block
 * already followed) - closed a length mismatch this signature fix
 * exposed. Real residual: 8 words, a load-order swap between
 * lbl_8029ED94/lbl_8029ED98 in the alpha computation - tried computing
 * the subtraction into a named temp first (the usual relative-order
 * lever), no effect; not chased further.
 */
void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags) {
    RenderState *rs;
    void *slot;

    *(void **) entry = srcPtr;
    fn_8012D7E0(entry, 1, flags | 0x100);

    /* rs is materialized here, AFTER the fn_8012D7E0 call above - matching
     * retail's own real instruction order (confirmed via disasm: retail's
     * lis/addi pair for lbl_8029A810's address sits right before this
     * function's first real use of it, not hoisted to function entry).
     * Declaring it up front at function scope instead made MWCC hoist the
     * address materialization ahead of the fn_8012D7E0 call, a real
     * regression caught via raw_bytes_match (see kero_message_channel_params
     * memory / game/LayoutTextLine.c for the same class of gotcha). */
    rs = (RenderState *) lbl_8029A810;
    slot = GetMessageTexCacheSlot(rs->messageTexCacheBase, *(s32 *) ((u8 *) entry + 8));
    if (slot != NULL && *(void **) ((u8 *) slot + 0x20) != NULL) {
        s8 alpha;

        *(f32 *) ((u8 *) slot + 0x14) = lbl_8029ED90;
        (*(u8 **) ((u8 *) slot + 0x20))[0xD] = 0;
        (*(u8 **) ((u8 *) slot + 0x20))[0xE] = 0;
        alpha = (s8) (lbl_8029ED94 * (lbl_8029ED98 - *(f32 *) ((u8 *) slot + 0x14)));
        *(s8 *) ((u8 *) slot + 0x3) = alpha;
        *(s8 *) ((u8 *) slot + 0xF) = alpha;
        *(s32 *) ((u8 *) slot + 0x4) = -1;
    }

    slot = GetMessageTexCacheSlot(rs->messageTexCacheBase, *(s32 *) ((u8 *) entry + 8));
    if (slot != NULL) {
        (*(u8 **) ((u8 *) slot + 0x20))[4] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[0] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[5] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[1] = 2;
    }
}
