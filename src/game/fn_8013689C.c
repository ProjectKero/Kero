#include <dolphin/types.h>
#include "game/fn_8013689C.h"
#include "game/TextureCacheEntry.h"

extern void *lbl_8029C888; /* real .sbss pointer to a shared context blob -
                             * this function reads a pointer array starting
                             * at its own +0x20, indexed by `value` (stride
                             * 4) - real struct/field names unconfirmed. */

/**
 * @note Address: 0x8013689C
 * @note Size: 0x7C
 * @note Match: 76.77% (fuzzy)
 *
 * Resolves (and lazily "kicks" the load of, via LoadTextureCacheEntry) a texture
 * ID for message/glyph slot `value`, writing the resolved (or -1 on any
 * failure) ID into `ctx->4`. If the shared context `lbl_8029C888`
 * exists, looks up `((void**)((u8*)lbl_8029C888+0x20))[value]` (a real
 * pointer array starting at the context's own +0x20); if that entry
 * exists, and its own `+4` field is exactly -1 (unresolved), calls
 * `LoadTextureCacheEntry(slot, 0, 0)` to trigger loading it (the same lazy "kick
 * the load" idiom game/DrawActiveWidgetRecords.c's own comment on
 * LoadTextureCacheEntry documents), then returns the slot's own (now possibly
 * still -1, if the kick didn't finish synchronously) `+4` field either
 * way. Was previously unclaimed; confirmed 2 real callers (game/
 * SetActorTexturedBlendState.c/game/SetMessageBlendState.c) both call
 * this to resolve a texture ID before binding it. Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_8013689C(void *ctx, u16 value) {
    s32 result = -1;

    if (lbl_8029C888 != NULL) {
        void *slot = *(void **) ((u8 *) lbl_8029C888 + 0x20 + value * 4);

        if (slot != NULL) {
            if (*(s32 *) ((u8 *) slot + 4) == -1) {
                LoadTextureCacheEntry(slot, 0, 0);
            }

            result = *(s32 *) ((u8 *) slot + 4);
        }
    }

    *(s32 *) ((u8 *) ctx + 4) = result;
}
