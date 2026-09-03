#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *GetMessageTexCacheSlot(void *base, s32 index);
extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80026A8C
 * @note Size: 0xAC
 *
 * Entry 432 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same table-lookup +
 * chain-walk shape as game/ActorEventHandlerCluster_80026630.c's OpOrChainElementField: looks up `list[-3]` in an
 * array reached via `list[-4]`'s own +0x74/+0xD0 pointer chain, then
 * walks that entry's own linked chain (own +0x20 stride) looking for
 * the `list[-2]`'th element; when found, looks up a texture cache slot
 * via GetMessageTexCacheSlot (lbl_8029A810's own +0x1168 base, the
 * matched element's own +0xE texture id - same helper
 * game/BindTextRenderState.c uses) and writes `list[-1]` plus the
 * table root's own +0x58 field into the slot's own +0x20 pointer's own
 * +0x8 u16 field (the slot is itself a pointer to the real destination,
 * one more indirection than game/ActorEventHandlerCluster_80026630.c's OpOrChainElementField's plain element write).
 */
void fn_80026A8C(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *a = (u8 *) listI[-4];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *root = *(u8 **) (table + 0xD0);
    u8 **arrBase = *(u8 ***) (root + 0x4);
    u8 *elem = arrBase[listI[-3]];
    s32 n = *(u16 *) (elem + 0xE);
    u8 *cur = elem + 0x20;
    s32 i;

    for (i = 0; i < n; i++) {
        if (i == listI[-2]) {
            s32 texId = *(u16 *) (cur + 0xE);
            void *base = *(void **) (lbl_8029A810 + 0x1168);
            void *slot = GetMessageTexCacheSlot(base, texId);
            u16 val = (u16) (listI[-1] + *(u16 *) (root + 0x58));

            *(u16 *) (*(u8 **) ((u8 *) slot + 0x20) + 0x8) = val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}
