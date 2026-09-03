#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x800267F8
 * @note Size: 0x6C
 *
 * Entry 449 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same walk-and-OR
 * shape as game/OpOrChainElementField.c above (no dedicated bounds check here,
 * only "count <= 0 -> return"): looks up `list[-3]`'s own +0x14 u16 in
 * an 8-byte-stride table reached via lbl_8029A810's own +0x1168 pointer
 * (same shared blob used elsewhere, e.g. game/DrawEngineFlush.c), then
 * walks that entry's own linked chain looking for the `list[-2]`'th
 * element and ORing `list[-1]` into its own +0xC u16 field.
 */
void OpOrChainElementFieldAlt(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *src = (u8 *) listI[-3];
    s32 idx2 = *(u16 *) (src + 0x14);
    u8 *base = *(u8 **) (lbl_8029A810 + 0x1168);
    u8 *elem = *(u8 **) (base + idx2 * 8 + 8);
    s32 n = *(u16 *) (elem + 0xE);
    s32 i;
    u8 *cur = elem + 0x20;

    for (i = 0; i < n; i++) {
        if (i == listI[-2]) {
            s32 val = *(u16 *) (cur + 0xC) | listI[-1];
            *(u16 *) (cur + 0xC) = (u16) val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}
