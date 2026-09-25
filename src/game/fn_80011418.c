#include <dolphin/types.h>
#include "game/fn_80011418.h"
#include "game/GetTextureCacheSlot.h"

extern u8 lbl_8029A810[0x1420]; /* real shared render-state global - see
                                  * game/ActorEventHandlerCluster_80026A30.c's
                                  * own use of the same +0x1168 base. */

/**
 * @note Address: 0x80011418
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body never reads it). If `b`'s own +0x118
 * pointer is non-NULL: walks `b->0xD0`'s own +4/+8 pointer chain to
 * read a texture id halfword at +0x2E, looks up a texture cache slot
 * via GetTextureCacheSlot(lbl_8029A810->0x1168, texId) (same helper
 * game/ActorEventHandlerCluster_80026A30.c's own OpSetMessageTexCache-
 * SlotField0x8 uses), and if that slot's own +0x1E byte is nonzero,
 * writes `b->0x118`'s own +0x27 byte plus `b`'s own +0xE0 halfword
 * into the slot's own +0x20 pointer's own +0x8 halfword field (same
 * "slot->0x20->0x8" write target as that other function). Was
 * previously unclaimed; no real caller found via static analysis yet -
 * the pre-existing header's real 2-arg signature already correct.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
void fn_80011418(void *a, void *b) {
    u8 *bB = (u8 *) b;
    u8 *extra = *(void **) (bB + 0x118);

    if (extra != NULL) {
        u8 *root = *(void **) (bB + 0xd0);
        u8 *arrBase = *(void **) (root + 4);
        u8 *elem = *(void **) (arrBase + 8);
        s32 texId = *(u16 *) (elem + 0x2e);
        void *base = *(void **) (lbl_8029A810 + 0x1168);
        u8 *slot = (u8 *) GetTextureCacheSlot(base, texId);

        if (slot != NULL && slot[0x1e] != 0) {
            u16 val = (u16) (extra[0x27] + *(u16 *) (bB + 0xe0));
            *(u16 *) ((u8 *) *(void **) (slot + 0x20) + 8) = val;
        }
    }
}
