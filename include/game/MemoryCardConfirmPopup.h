#ifndef GAME_MEMORYCARDCONFIRMPOPUP_H
#define GAME_MEMORYCARDCONFIRMPOPUP_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/TextLinePair.h"

extern const f32 lbl_8029EAF0; /* 1.0f */

PadTriggerPopupRecord *OpenMemoryCardConfirmPopupAt(s16 x, s16 y, s32 selected);
s32 MemoryCardConfirmPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg);

/* Opens the Memory Card Manager's two-item confirmation popup (lbl_80169FF8's
 * line pair for the current language) at (`x`, `y`), with item `selected`
 * (0 or 1) highlighted. The popup is already fully open and stays open once
 * answered; MemoryCardConfirmPopupCallback draws it. OpenMemoryCardConfirmPopupAt
 * is its out-of-line copy. */
static inline PadTriggerPopupRecord *OpenMemoryCardConfirmPopup(s16 x, s16 y, s32 selected) {
    s32 language = g_gameSettings.language;
    PadTriggerPopupRecord *popup = AllocPadTriggerPopupRecord();

    if (popup != NULL) {
        AddPadTriggerPopupItem(popup, 0, lbl_80169FF8[language].line0, selected == 0 ? PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED : 0);
        AddPadTriggerPopupItem(popup, 1, lbl_80169FF8[language].line1, selected == 1 ? PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED : 0);
        SetPadTriggerPopupPos(popup, x, y, 1);
        SetPadTriggerPopupSlidePos(popup, x, y, 1);
        popup->flags = popup->flags & ~0x4005;
        InitPadTriggerPopupRecord(popup, MemoryCardConfirmPopupCallback, 0x10, 0);
        popup->openness = lbl_8029EAF0;
    }
    return popup;
}

#endif
