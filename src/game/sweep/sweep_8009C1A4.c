/* Memory Card Manager: entry 10 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c). fn_8009BF64's setup with the
 * message lbl_80169B4C[language][9] and the two lines' flags
 * swapped, then a two-switch cascade on the poll result plus an
 * `arg0->+4 & 0x1F0000` check on completion.
 *
 * NonMatching: register allocation differs throughout (retail keeps arg0 in
 * r30 and hoists `li r31, -1` into the prologue). */
#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/SaveSlotSelectState.h"
#include "game/LanguageStringTables.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

M2C_UNK fn_800BA768(void *);

s32 fn_8009C1A4(SaveSlotSelectState *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    WidgetRecord *temp_r3_3;
    WidgetRecord *temp_r5;

    var_r31 = -1;
    if (arg0->subStep == 0) {
        fn_800BA768(arg0->widget);
        SetWidgetRecordText(arg0->widget, lbl_80169B4C[GetLanguage()][9]);
        temp_r5 = arg0->widget;
        temp_r4 = temp_r5->flags & ~4;
        temp_r5->flags = (u16) temp_r4;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 0);
        arg0->subStep = 1;
    }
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
    switch (var_r3) {
    case 3:
        arg0->messageKind = 1;
        /* fallthrough */
    default:
    case 2:
        var_r31 = 0;
        break;
    }
    if ((var_r31 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 0xD;
        } else if (arg0->flags & 0x1F0000) {
            var_r31 = 0xF;
        } else {
            var_r31 = 2;
        }
    }
    if (var_r31 != -1) {
        temp_r3_3 = arg0->widget;
        temp_r3_3->flags = temp_r3_3->flags | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return var_r31;
}
