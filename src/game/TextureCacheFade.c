#include <dolphin/types.h>
#include <stddef.h>

#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/TextureCacheFade.h"
#include "game/DrawItemList.h"

/* Sets the slot's default and colour-0C alpha to `alpha`, invalidated. */
static inline void SetSlotAlpha(DrawItemList *slot, s8 alpha) {
    slot->defaultChanColor.rgba.a = alpha;
    slot->color0C.rgba.a = alpha;
    slot->unk04 = -1;
}

/**
 * @note Address: 0x800B99C4
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * Stores `image` into `entry`'s own +0 field, then calls
 * LoadTextureCacheEntry(entry, a, b) (r3/`entry` is never re-set
 * between function entry and the `bl`). Looks up the
 * shared texture-cache slot for `entry->boundIndex` (same
 * g_renderState.texBindingCache as WorldHubStateInit) and, if the slot exists
 * and has items, stores `alpha` into its `transparency`, writes `wrapS`/`wrapT` into
 * the first item's wrapS/wrapT bytes, converts `alpha` to a byte via the same
 * `(255.0f*(1.0f-alpha))` shape as FlushTextureCacheEntry, and
 * stores that byte as the alpha of defaultChanColor and color0C plus sets
 * unk04 to -1. Always returns 1.
 *
 * `unused` (r5) is a genuine dead 3rd parameter - never referenced in the
 * body, but its register slot must still exist in the signature or every
 * downstream parameter shifts down one register and stops matching;
 * confirmed by the disasm's own r8/r9 source registers for `wrapS`/`wrapT`
 * (which only line up if r5 is consumed by something, here nothing).
 */
s32 UpdateTexBindingCacheFade(TextureCacheEntry *entry, void *image, s32 unused, s32 bind, s32 bindFlags, s8 wrapS, s8 wrapT, f32 alpha) {
    DrawItemList *slot;

    *(void **) entry = image;
    LoadTextureCacheEntry(entry, bind, bindFlags);
    slot = GetTextureCacheSlot(g_renderState.texBindingCache, entry->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 byteVal;
        f32 delta;

        slot->transparency = alpha;
        slot->items->wrapS = wrapS;
        slot->items->wrapT = wrapT;
        delta = 1.0f - slot->transparency;
        byteVal = (255.0f * delta);
        SetSlotAlpha(slot, byteVal);
    }
    return 1;
}

/* real 4-arg signature confirmed via disasm - r3 (this function's own
 * `entry` param) is never overwritten before this call, so it is the 1st
 * argument. */

/**
 * @note Address: 0x800B98D8
 * @note Size: 0xEC
 * @note Match: 100%
 *
 * `entry` is a TextureCacheEntry: `image` gets `srcPtr`, and `boundIndex`
 * is the texture-cache index passed to GetTextureCacheSlot
 * (the same RenderState.texBindingCache, +0x1168 - include/game/
 * RenderPipelineState.h - texture-array lookup used by game/
 * MessageTextureCache.c). Calls LoadTextureCacheEntry(entry, 1, flags|0x100)
 * up front (a mode/state setter of some
 * kind). If the slot (a DrawItemList) exists
 * and has items: resets `transparency` to 0.0f, clears the first item's
 * wrapS/wrapT, computes an alpha byte via
 * `(255.0f * (1.0f - transparency))` and stores it as the alpha of
 * both defaultChanColor and color0C, and sets unk04 = -1 (an "active"
 * sentinel, matching the fade-lerp shape seen in
 * game/SpawnGlowRingNode.c's own countdown - looks like this starts a
 * texture fade-out transition for the cache slot). Regardless of the
 * first lookup's outcome, re-looks-up the SAME slot again and (if
 * found) sets the first item's type/unk1/unk4/unk5 bytes to the
 * constant 2 (a state enum value, exact meaning unconfirmed).
 * `slot->items` is deliberately re-read fresh via a real pointer
 * dereference each time it's used as a pointer (never cached in a
 * local).
 *
 * Four-argument signature, per all 11 real callers. `size` (r5) is computed
 * and passed by every one of them but this function's body never reads it - a
 * wider-caller/narrower-callee dead argument. `entry` (r3) is forwarded
 * unmodified by FlushTextRingSegment1/2 (see their comments). The final
 * 4-store block re-fetches `entry->0x20` before each store instead of
 * caching it in a local, as the file's first usage block does.
 */
void FlushTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags) {
    RenderState *rs;
    DrawItemList *slot;

    ((TextureCacheEntry *) entry)->image = srcPtr;
    LoadTextureCacheEntry(entry, 1, flags | 0x100);

    /* rs is materialized here, AFTER the LoadTextureCacheEntry call above - matching
     * retail's own real instruction order. Declaring it up front at function
     * scope instead made MWCC hoist the address materialization ahead of the
     * LoadTextureCacheEntry call, a real regression caught via
     * raw_bytes_match. */
    rs = &g_renderState;
    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 alpha;

        slot->transparency = 0.0f;
        slot->items->wrapS = 0;
        slot->items->wrapT = 0;
        alpha = (255.0f * (1.0f - slot->transparency));
        SetSlotAlpha(slot, alpha);
    }

    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL) {
        slot->items->unk4 = 2;
        slot->items->type = 2;
        slot->items->unk5 = 2;
        slot->items->unk1 = 2;
    }
}
