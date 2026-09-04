#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];
extern void fn_8013069C(void *list);

/**
 * @note Address: 0x80078834
 * @note Size: 0x80
 *
 * Picks one of `a`'s own +0x74 sub-object's +0x30/+0x34 fields (+0x30
 * if its own +0x25 byte is 0 or 1, else +0x34) and writes it into the
 * CURRENT drawItemList's own +0x18 field (game/DrawItemListSetup.c's
 * `unk18` - RenderState's (lbl_8029A810) drawItemList itself is only
 * read here, never changed), then calls fn_8013069C(NULL) followed by
 * fn_8013069C(drawItemList) - the same invalidate-then-reapply
 * sequence game/DrawEngineFlush.c's own fn_8013069C doc comment
 * describes, duplicated in both branches rather than shared after a
 * join. Always returns 1. Real struct/field names for `a`'s own +0x74
 * sub-object are unconfirmed; no caller found yet. TRUE 100% via
 * raw_bytes_match.
 */
s32 RefreshDrawItemListField0x18(void *a) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    void *list = (void *) ((RenderState *) lbl_8029A810)->drawItemList;
    u8 kind = sub[0x25];

    if (kind == 0 || kind == 1) {
        *(s32 *) ((u8 *) list + 0x18) = *(s32 *) (sub + 0x30);
        fn_8013069C(NULL);
        fn_8013069C(list);
    } else {
        *(s32 *) ((u8 *) list + 0x18) = *(s32 *) (sub + 0x34);
        fn_8013069C(NULL);
        fn_8013069C(list);
    }
    return 1;
}
