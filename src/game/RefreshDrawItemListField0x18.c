#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"


/**
 * @note Address: 0x80078834
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Picks one of `a`'s own +0x74 sub-object's +0x30/+0x34 fields (+0x30
 * if its own +0x25 byte is 0 or 1, else +0x34) and writes it into the
 * current drawItemList's own +0x18 field, then calls SetDrawItemList(NULL)
 * followed by SetDrawItemList(drawItemList). Always returns 1.
 */
s32 RefreshDrawItemListField0x18(void *a) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    void *list = (void *) g_renderState.drawItemList;
    u8 kind = sub[0x25];

    if (kind == 0 || kind == 1) {
        *(s32 *) ((u8 *) list + 0x18) = *(s32 *) (sub + 0x30);
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    } else {
        *(s32 *) ((u8 *) list + 0x18) = *(s32 *) (sub + 0x34);
        SetDrawItemList(NULL);
        SetDrawItemList(list);
    }
    return 1;
}
