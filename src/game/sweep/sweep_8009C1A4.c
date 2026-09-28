#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include "game/ProbeCardStatus.h"
#include "game/sweep/fn_800BA768.h"
#include "game/SaveSlotSelectState.h"
#include "game/LanguageStringTables.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"


/**
 * @note Address: 0x8009C1A4
 * @note Size: 0x268
 *
 * Save slot select phase 10: shows message 10 with a yes/no popup (no
 * default) while watching the card - no card sets message 1 and, like a
 * wrong device, returns phase 0. Once answered: no goes to phase 13, yes
 * to phase 15 with any of flags 0x1F0000 set, else phase 2.
 */
s32 fn_8009C1A4(SaveSlotSelectState *state) {
    s32 answer;
    s32 result;

    result = -1;
    if (state->subStep == 0) {
        fn_800BA768(state->widget);
        SetWidgetRecordText(state->widget, lbl_80169B4C[GetLanguage()][9]);
        state->widget->flags = (u16) (state->widget->flags & ~4);
        state->prevMessageKind = 0;
        state->messageKind = 0;
        state->flags = state->flags & ~7;
        state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 0);
        state->subStep = 1;
    }
    switch (ClassifyCardProbe(state, 0)) {
    case 3:
        state->messageKind = 1;
        /* fallthrough */
    default:
    case 2:
        result = 0;
        break;
    case 0:
    case 1:
        break;
    }
    if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
        if (answer == 0) {
            result = 0xD;
        } else if (state->flags & 0x1F0000) {
            result = 0xF;
        } else {
            result = 2;
        }
    }
    if (result != -1) {
        state->widget->flags = state->widget->flags | 4;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }
    return result;
}
