#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012D7E0.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013F684
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Stores `entry` into `ctx`'s own +0x34 field, then (if non-NULL)
 * lazily materializes `entry`'s own +0x4 handle via fn_8012D7E0 if
 * it's still the -1 sentinel, looks up `entry`'s message-texture-cache
 * slot (RenderState.messageTexCacheBase, +0x8 as the cache index), and
 * sets 4 bytes of the slot's own +0x20 sub-struct (offsets 0/1/4/5) to
 * the state constant 2, and its own +0x1F byte to 0x84.
 */
void AttachMessageTextureCacheEntry(void *ctx, void *entry) {
    RenderState *rs;
    void *slot;

    *(void **) ((u8 *) ctx + 0x34) = entry;
    if (entry != NULL) {
        if (*(s32 *) ((u8 *) entry + 4) == -1) {
            fn_8012D7E0(entry, 1, 0x410);
        }
        rs = (RenderState *) lbl_8029A810;
        slot = GetMessageTexCacheSlot(rs->messageTexCacheBase, *(s32 *) ((u8 *) entry + 8));
        (*(u8 **) ((u8 *) slot + 0x20))[4] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[0] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[5] = 2;
        (*(u8 **) ((u8 *) slot + 0x20))[1] = 2;
        *(u8 *) ((u8 *) slot + 0x1F) = 0x84;
    }
}
