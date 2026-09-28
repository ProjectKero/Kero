/* Memory Card Manager: entry 5 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), a 4-state sub-machine with its
 * own step in `subStep`: case 0 builds the popup from
 * message lbl_80169B4C[language][1] and the lbl_80169FF8 line pair,
 * case 1 polls CARDProbeEx and GetPadTriggerPopupResult, cases 2 and 3
 * advance the state. */
#include <dolphin/types.h>
#include "game/GetCardWorkerResult.h"
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/SaveSlotSelectState.h"
#include "game/LanguageStringTables.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/CardWorkerJobs.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

M2C_UNK fn_800BA768(void *);

s32 fn_8009BC80(SaveSlotSelectState *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    u8 temp_r0;
    WidgetRecord *widget;
    WidgetRecord *temp_r5;

    var_r31 = -1;
    temp_r0 = arg0->subStep;
    switch ((s32) temp_r0) {
    case 0:
        fn_800BA768(arg0->widget);
        SetWidgetRecordText(arg0->widget, lbl_80169B4C[GetLanguage()][1]);
        temp_r5 = arg0->widget;
        temp_r4 = temp_r5->flags & ~4;
        temp_r5->flags = (u16) temp_r4;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        arg0->subStep = 1;
        break;
    case 1:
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
        if ((var_r3 >= 2) || (var_r3 < 0)) {
            var_r31 = 0;
        }
        if ((var_r31 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
            if (sp10 == 0) {
                arg0->subStep = arg0->subStep + 1;
            } else {
                var_r31 = 7;
                arg0->flags = arg0->flags | 0x20000;
            }
        }
        if ((var_r31 != -1) || (arg0->subStep != 1)) {
            widget = arg0->widget;
            widget->flags = widget->flags | 4;
            ReleasePadTriggerPopupRecord(arg0->popup);
            arg0->popup = NULL;
        }
        break;
    case 2:
        SubmitCardFormatJob(0);
        arg0->messageKind = 8;
        arg0->subStep = arg0->subStep + 1;
        break;
    case 3:
        temp_r3_4 = GetCardWorkerResult();
        switch (temp_r3_4) {
        case -1:
            break;
        case 0:
        case -3:
            var_r31 = 0;
            arg0->messageKind = 0;
            break;
        default:
            var_r31 = 0xA;
            arg0->messageKind = 0xE;
            break;
        }
        break;
    }
    return var_r31;
}
