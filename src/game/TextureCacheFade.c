#include <dolphin/types.h>
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/TextureCacheFade.h"


/* real 4-arg signature confirmed via disasm - r3 (this function's own
 * `entry` param) is never overwritten before this call, so it's still
 * live as the real 1st argument; m2c's own guess of a 2-arg
 * LoadTextureCacheEntry(1, flags|0x100) missed it (the classic K&R dead-register
 * trap, see kero_no_kr_functions memory). */









/**
 * @note Address: 0x800B98D8
 * @note Size: 0xEC
 * @note Match: 100.00% (fuzzy)
 *
 * Real behavior partially understood - named/landed via disasm+m2c
 * without full confidence in every field's exact role, hence "Maybe".
 * `entry` is a TextureCacheEntry: `image` gets `srcPtr`, and `boundIndex`
 * is the texture-cache index passed to GetTextureCacheSlot
 * (the same RenderState.texBindingCache, +0x1168 - include/game/
 * RenderPipelineState.h - texture-array lookup used by game/
 * MessageTextureCache.c). Calls LoadTextureCacheEntry(entry, 1, flags|0x100)
 * up front (real purpose unconfirmed - a mode/state setter of some
 * kind, not yet independently landed). If the slot (a DrawItemList) exists
 * and has items: resets `transparency` to 0.0f, clears the first item's
 * wrapS/wrapT, computes an alpha byte via
 * `(s8)(255.0f * (1.0f - transparency))` and stores it as the alpha of
 * both defaultChanColor and color0C, and sets unk04 = -1 (an "active"
 * sentinel, matching the fade-lerp shape seen in
 * game/SpawnGlowRingNode.c's own countdown - looks like this starts a
 * texture fade-out transition for the cache slot). Regardless of the
 * first lookup's outcome, re-looks-up the SAME slot again and (if
 * found) sets the first item's type/unk1/unk4/unk5 bytes to the
 * constant 2 (a state enum value, exact meaning unconfirmed).
 * `slot->items` is deliberately re-read fresh via a real pointer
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
 * exposed.
 */
void FlushTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags) {
    RenderState *rs;
    DrawItemList *slot;

    ((TextureCacheEntry *) entry)->image = srcPtr;
    LoadTextureCacheEntry(entry, 1, flags | 0x100);

    /* rs is materialized here, AFTER the LoadTextureCacheEntry call above - matching
     * retail's own real instruction order (confirmed via disasm: retail's
     * lis/addi pair for g_renderState's address sits right before this
     * function's first real use of it, not hoisted to function entry).
     * Declaring it up front at function scope instead made MWCC hoist the
     * address materialization ahead of the LoadTextureCacheEntry call, a real
     * regression caught via raw_bytes_match (see kero_message_channel_params
     * memory / game/TextLayout.c for the same class of gotcha). */
    rs = &g_renderState;
    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 alpha;

        slot->transparency = 0.0f;
        slot->items->wrapS = 0;
        slot->items->wrapT = 0;
        alpha = (s8) (255.0f * (1.0f - slot->transparency));
        slot->defaultChanColor.rgba.a = alpha;
        slot->color0C.rgba.a = alpha;
        slot->unk04 = -1;
    }

    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL) {
        slot->items->unk4 = 2;
        slot->items->type = 2;
        slot->items->unk5 = 2;
        slot->items->unk1 = 2;
    }
}

/**
 * @note Address: 0x800B99C4
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy)
 *
 * Stores `image` into `entry`'s own +0 field, then calls
 * LoadTextureCacheEntry(entry, a, b) (m2c's own first-cut guess had dropped this
 * call's leading `entry` argument entirely - a real 3-arg call, confirmed
 * via disasm: r3/`entry` is simply never re-set between function entry and
 * the `bl`, so it's still live from the caller). Looks up the shared
 * message-texture-cache slot for `entry->boundIndex` (same
 * g_renderState.texBindingCache as game/WorldHubStateInit.c) and, if the
 * slot exists and has items, stores `alpha` into its `transparency`,
 * writes `r`/`g` into the first item's wrapS/wrapT bytes, converts `alpha` to a byte via the same
 * `(s8)(255.0f*(1.0f-alpha))` shape as game/FlushMessageTextureCacheEntry.c,
 * and stores that byte as the alpha of defaultChanColor and color0C plus
 * sets unk04 to -1. Always returns 1. Real struct/field
 * names and function name unconfirmed; no caller found yet.
 *
 * `unused` (r5) is a genuine dead 3rd parameter - never referenced in the
 * body, but its register slot must still exist in the signature or every
 * downstream parameter shifts down one register and stops matching;
 * confirmed by the disasm's own r8/r9 source registers for `r`/`g`
 * (which only line up if r5 is consumed by something, here nothing).
 */
s32 UpdateTexBindingCacheFade(TextureCacheEntry *entry, void *image, s32 unused, s32 a, s32 b, s8 r, s8 g, f32 alpha) {
    DrawItemList *slot;

    *(void **) entry = image;
    LoadTextureCacheEntry(entry, a, b);
    slot = GetTextureCacheSlot(g_renderState.texBindingCache, entry->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 byteVal;
        f32 delta;

        slot->transparency = alpha;
        slot->items->wrapS = r;
        slot->items->wrapT = g;
        delta = 1.0f - slot->transparency;
        byteVal = (s8) (255.0f * delta);
        slot->defaultChanColor.rgba.a = byteVal;
        slot->color0C.rgba.a = byteVal;
        slot->unk04 = -1;
    }
    return 1;
}
