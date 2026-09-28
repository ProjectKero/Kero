/* Memory Card Manager: entry 8 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), the "Erase Ribbit King save
 * data?" prompt. Builds the popup from message lbl_80169B4C[language][11]
 * and the lbl_80169FF8 line pair, then polls CARDProbeEx and
 * GetPadTriggerPopupResult; confirming clears the selected slot's "KD"
 * magic in g_saveDataBuffer. */
#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/SaveSlotSelectState.h"
#include "game/LanguageStringTables.h"
#include "game/GameSettings.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/GetLanguage.h"

M2C_UNK fn_800BA768(void *);
extern u8 g_saveDataBuffer[0x418];

s32 fn_8009B638(SaveSlotSelectState *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r3;
    u8 temp_r4_2;
    WidgetRecord *widget;
    WidgetRecord *temp_r3_3;
    s32 temp_r4;

    if (arg0->subStep == 0) {
        fn_800BA768(arg0->widget);
        SetWidgetRecordText(arg0->widget, lbl_80169B4C[GetLanguage()][11]);
        widget = arg0->widget;
        temp_r4 = widget->flags & ~4;
        widget->flags = (u16) temp_r4;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~0xE;
        arg0->flags = arg0->flags | 0x30;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        arg0->unk6F = 1;
        arg0->subStep = 1U;
    }
    var_r29 = -1;
    temp_r3_2 = CARDProbeEx(0, &sp8, &spC);
    switch (temp_r3_2) {
    case -1:
        var_r3 = 0;
        break;
    case -128:
    case -3:
        var_r3 = 3;
        break;
    case -2:
        var_r3 = 2;
        break;
    case 0:
        var_r3 = 1;
        arg0->cardMemSize[0] = sp8;
        arg0->cardSectorSize[0] = spC;
        break;
    default:
        var_r3 = 0;
        break;
    }
    if ((var_r3 != 1) && (var_r3 != 0)) {
        var_r29 = 0;
    }
    if ((var_r29 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
        if (sp10 == 0) {
            temp_r4_2 = arg0->cursor;
            var_r29 = 0xD;
            M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) = M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & ~(1 << temp_r4_2);
            M2C_FIELD((g_saveDataBuffer + (temp_r4_2 << 8)), s16 *, 0x18) = 0;
        } else {
            var_r29 = 0;
        }
    }
    if (var_r29 != -1) {
        temp_r3_3 = arg0->widget;
        temp_r3_3->flags = temp_r3_3->flags | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return var_r29;
}
