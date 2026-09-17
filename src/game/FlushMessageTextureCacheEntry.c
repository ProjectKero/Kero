#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012D7E0.h"

extern u8 lbl_8029A810[0x1420];
/* real 3-arg signature confirmed via disasm - r3 (this function's own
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
 * @note Match: 86.69%
 *
 * Real behavior partially understood - named/landed via disasm+m2c
 * without full confidence in every field's exact role, hence "Maybe".
 * `entry` is treated as a small struct: +0x0 gets `value` stored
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
 * (build/GKREB2/asm/auto_01_800B7C90_text.s). Called from
 * game/Message.c's FlushTextRingSegment1/FlushTextRingSegment2 (whose
 * own `size`-shaped 2nd argument name may not reflect this function's
 * real use of the value, which is just stored verbatim, not used as a
 * byte count here). raw_bytes_match 13/61 for this function; both real
 * callers sit at 6/14 - a genuine unresolved oddity, not just a
 * register-choice tie-break: this function's OWN disasm unambiguously
 * reads its args from r3(entry)/r4(value)/r6(flags, via the
 * fn_8012D7E0 call's `ori r5,r6,0x100`), but FlushTextRingSegment1/2's
 * own real call sites compute entry/value into r4/r5 instead and never
 * touch r3 at all - inconsistent with a single shared ABI unless
 * something about this specific call (interprocedural register
 * allocation across a visible-at-compile-time static callee, or a
 * m2c/disasm misreading not yet found) changes the convention. Tried
 * adding a genuine dummy 3rd parameter (matching m2c's own arg0/arg1/
 * arg3 gap, skipping arg2) to shift `flags` into r6 - this REGRESSED
 * the callers (6/14 to 7/15), so reverted; the 3-arg version already
 * here scores better empirically despite the register-mapping puzzle
 * being unresolved. Not chased further - flagging for a future pass
 * rather than guessing further.
 */
void MaybeFlushMessageTextureCacheEntry(void *entry, s32 value, s32 flags) {
    RenderState *rs;
    void *slot;

    *(s32 *) entry = value;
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
        u8 *sub = *(u8 **) ((u8 *) slot + 0x20);
        sub[4] = 2;
        sub[0] = 2;
        sub[5] = 2;
        sub[1] = 2;
    }
}
