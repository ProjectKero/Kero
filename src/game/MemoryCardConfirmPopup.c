#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/MemoryCardConfirmPopup.h"
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/TextLinePair.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"

/* One confirmation-popup row's frame: left cap, middle and right cap, first
 * for the highlighted row and then for the others. */
extern TexturedRect kConfirmPopupRowRects[6];

/**
 * @note Address: 0x80099F2C
 * @note Size: 0x100
 * @note Match: 100.00% (fuzzy)
 *
 * Opens the Memory Card Manager's two-item confirmation popup (lbl_80169FF8's
 * line pair for the current language) at (`x`, `y`), with item `selected`
 * (0 or 1) highlighted. The popup is already fully open and stays open once
 * answered; MemoryCardConfirmPopupCallback draws it.
 */
PadTriggerPopupRecord *OpenMemoryCardConfirmPopupAt(s16 x, s16 y, s32 selected) {
    return OpenMemoryCardConfirmPopup(x, y, selected);
}

/**
 * @note Address: 0x8009A02C
 * @note Size: 0x1C8
 * @note Match: 100.00% (fuzzy)
 *
 * The confirmation popup's owner hook (PadTriggerPopupCallback). It lets the
 * popup handle its input (op 2) and draws it in place of the kind's draw
 * function (op 3): each item is a framed row from resource slot 8's texture,
 * 0x28 pixels below the previous one, with the highlighted row's frame and
 * text colour.
 */
s32 MemoryCardConfirmPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    s32 x;
    s32 y;
    s32 rowY;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        x = record->pos.x;
        y = record->pos.y;
        if (IsResourceSlotLoaded(8) == 0) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, 0x430);
        }
        SetFontAtlas(0);
        for (i = 0; i < record->itemCount; i++) {
            rowY = y + i * 0x28;
            BindTextTexture(GetResourceSlotBinding(8));
            ClearVtxDesc(0);
            SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
            SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[0], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[1], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[2], 1, x, rowY);
            } else {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[3], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[4], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[5], 1, x, rowY);
            }
            DrawTextLine(x + 0x14, y + 0xC + i * 0x28, 0x12, record->items[i].text,
                         (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        }
    }
    return 1;
}
