#ifndef GAME_MEMORYCARDCONFIRMPOPUP_H
#define GAME_MEMORYCARDCONFIRMPOPUP_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/TextLinePair.h"
#include "game/fn_8009A02C.h"

extern const f32 lbl_8029EAF0; /* 1.0f */

/* Opens the Memory Card Manager's two-item confirmation popup (lbl_80169FF8's
 * line pair) with the given item flags: already fully open, and staying
 * open once answered. */
static inline PadTriggerPopupRecord *OpenMemoryCardConfirmPopup(u8 flags0, u8 flags1) {
    s32 language = g_gameSettings.language;
    PadTriggerPopupRecord *popup = AllocPadTriggerPopupRecord();

    if (popup != NULL) {
        AddPadTriggerPopupItem(popup, 0, lbl_80169FF8[language].line0, flags0);
        AddPadTriggerPopupItem(popup, 1, lbl_80169FF8[language].line1, flags1);
        SetPadTriggerPopupPos(popup, 0x1B3, 0x154, 1);
        SetPadTriggerPopupSlidePos(popup, 0x1B3, 0x154, 1);
        popup->flags = popup->flags & ~0x4005;
        InitPadTriggerPopupRecord(popup, fn_8009A02C, 0x10, 0);
        popup->openness = lbl_8029EAF0;
    }
    return popup;
}

#endif
