#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80026784
 * @note Size: 0x74
 *
 * Entry 450 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: looks up `list[-3]` in an array (bounds-
 * checked against a u16 count) reached via `list[-4]`'s own +0x74/+0xD0
 * pointer chain, then walks that entry's own linked chain (each
 * element's own +0x20 field is the stride to the next) up to its own
 * +0xE count, looking for the `list[-2]`'th element and ORing `list[-1]`
 * into its own +0xC u16 field. Real struct/field names unconfirmed.
 */
void OpOrChainElementField(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *a = (u8 *) listI[-4];
    s32 idx = listI[-3];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *arr = *(u8 **) (table + 0xD0);
    u16 count = *(u16 *) (arr + 0x2);

    if (idx < count) {
        u8 **arrBase = *(u8 ***) (arr + 0x4);
        u8 *elem = arrBase[idx];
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
}
