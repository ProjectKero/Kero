#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/PadTriggerPopup.h"
#include "game/RenderPipelineState.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/PopupItemListCallback.h"

/**
 * @note Address: 0x80008E08
 * @note Size: 0x1A4
 * @note Match: 98.49% (fuzzy)
 *
 * The callback of the popup kind used by the Champion dialog and the world
 * hub pause menu (InitPadTriggerPopupRecord with kind 0x10). Op 2 (update)
 * does nothing and returns 0. Op 3 (draw) loads resource slot 8's texture if
 * it is not there yet and draws each item as a row: three backdrop pieces
 * (the highlighted set for the cursor's item, the plain one for the rest),
 * 40 units apart, and the item's text in a different color for the
 * highlighted one. Returns 1 for any op but 2.
 *
 * NonMatching: register numbering only (retail keeps the popup in r30 and
 * the loop counter in r31).
 */
s32 PopupItemListCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    s32 dy;
    s32 textY;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        if (!IsResourceSlotLoaded(8)) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, 0x430);
        }
        SetFontAtlas(0);
        dy = 0;
        textY = 0xD0;
        for (i = 0; i < record->itemCount; i++) {
            BindTextTexture(GetResourceSlotBinding(8));
            ClearVtxDesc(0);
            SetVtxAttr(0, 9, 1, 1, 3, 0);
            SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
            FlushChannelState();
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetY(&lbl_801647C4[0], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[1], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[2], 1, dy);
            } else {
                DrawQuadOffsetY(&lbl_801647C4[3], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[4], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[5], 1, dy);
            }
            DrawTextLineById(0xFE, textY, record->items[i].text, (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
            dy += 0x28;
            textY += 0x28;
        }
    }
    return 1;
}
