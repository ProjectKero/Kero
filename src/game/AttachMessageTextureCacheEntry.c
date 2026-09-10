#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012D7E0.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013F684
 * @note Size: 0x8C
 *
 * Stores `entry` into `ctx`'s own +0x34 field, then (if non-NULL) lazily
 * materializes `entry`'s own +0x4 handle via fn_8012D7E0 if it's still
 * the -1 sentinel (same "lazy resource init" idiom as game/fn_80066AFC.c
 * and game/fn_800BF0FC.c), looks up `entry`'s message-texture-cache slot
 * (RenderState.messageTexCacheBase, +0x8 as the cache index - same call
 * shape as game/FlushMessageTextureCacheEntry.c), and sets 4 bytes of
 * the slot's own +0x20 sub-struct (offsets 0/1/4/5) to the state
 * constant 2 - byte-identical to FlushMessageTextureCacheEntry.c's own
 * 2nd lookup block (see that file's comment for the same field/const).
 * Additionally sets the slot's own +0x1F byte to 0x84, which that
 * sibling function doesn't touch. Real struct/field names for `ctx`/
 * `entry` beyond the ones already confirmed by the sibling files above
 * are unconfirmed - kept as raw offset casts.
 *
 * TRUE 100% - confirmed via raw_bytes_match. 2 real fixes over the
 * initial translation: `slot->+0x20` needed a fresh pointer dereference
 * for each of the 4 stores (never cached into a local) - the opposite
 * convention from FlushMessageTextureCacheEntry.c's own 2nd lookup
 * block, which DOES cache it; and the +0x1F store needed a plain
 * unsigned `0x84` literal rather than an explicit `(s8)0x84` cast, since
 * the cast forces MWCC to sign-extend the `li` immediate (disassembles
 * as `li r0, -0x7c`) instead of retail's plain positive `li r0, 0x84`.
 */
void MaybeAttachMessageTextureCacheEntry(void *ctx, void *entry) {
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
