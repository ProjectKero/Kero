#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include "game/SaveSlotSelectState.h"
#include "game/LanguageStringTables.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/CardWorkerJobs.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/GetCardWorkerResult.h"
#include "game/GetConfigFields0x38To0x64.h"
#include "game/sweep/fn_800BA768.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include <dolphin/card.h>
#include <string.h>


/**
 * @note Address: 0x8009B8C4
 * @note Size: 0x3BC
 *
 * Save slot select phase 4: asks whether to delete the card's
 * "RibbitKing" save file. Step 0 finds the file (phase 0 if it's gone),
 * shows message 3 and opens the yes/no popup. Step 1 watches the card
 * (a missing or broken card returns phase 0) and, once answered, either
 * goes on to delete it (step 2) or starts a new save file in memory:
 * phase 7 with message 6 (no card space config), 7 (not enough free
 * pages for the file) or none. Step 2 submits the delete job; step 3
 * waits for it: phase 0 when done or failed, phase 10 with message 13
 * on error -5.
 *
 * NonMatching: register numbering only (the widget pointer and the loop
 * index).
 */
s32 fn_8009B8C4(SaveSlotSelectState *state) {
    s32 answer;
    s32 sectorSize;
    s32 memSize;
    s32 i;
    s32 result;
    s32 cardStatus;

    result = -1;
    switch ((s32) state->subStep) {
    case 0:
        for (i = 0; i < (s32) state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, lbl_8014C88C) == 0) {
                break;
            }
        }
        if (i >= (s32) state->recordCount) {
            return 0;
        }
        fn_800BA768(state->widget);
        SetWidgetRecordText(state->widget, lbl_80169B4C[GetLanguage()][2]);
        state->widget->flags = (u16) (state->widget->flags & ~4);
        state->prevMessageKind = 0;
        state->messageKind = 0;
        state->flags = state->flags & ~7;
        state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        state->subStep = 1;
        break;
    case 1:
        switch (CARDProbeEx(0, &memSize, &sectorSize)) {
        case -1:
            cardStatus = 0;
            break;
        case -128:
        case -3:
            cardStatus = 3;
            break;
        case -2:
            cardStatus = 2;
            break;
        case 0:
            cardStatus = 1;
            state->cardMemSize[0] = memSize;
            state->cardSectorSize[0] = sectorSize;
            break;
        default:
            cardStatus = 0;
            break;
        }
        if (cardStatus >= 2 || cardStatus < 0) {
            result = 0;
        }
        if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
            if (answer == 0) {
                state->subStep = state->subStep + 1;
            } else {
                u32 length = state->foundFileLength;
                u32 pages;
                u32 pagesLeft;

                result = 7;
                state->newSaveFile = 1;
                pages = (length + 0x1FFF) >> 13;
                state->savedSlotCount = 0;
                pagesLeft = 4 - pages;
                if (GetConfigField0x38() >= 1) {
                    if (GetConfigFieldRatio0x34Over0x3C() >= pagesLeft) {
                        state->messageKind = 0;
                    } else {
                        state->messageKind = 7;
                    }
                } else {
                    state->messageKind = 6;
                }
            }
        }
        if (result != -1 || state->subStep != 1) {
            state->widget->flags = state->widget->flags | 4;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;
    case 2:
        for (i = 0; i < (s32) state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, lbl_8014C88C) == 0) {
                break;
            }
        }
        if (i >= (s32) state->recordCount) {
            result = 0;
        } else {
            SubmitCardDeleteJob(0, state->records[i].fileNo);
            state->subStep = state->subStep + 1;
        }
        break;
    case 3:
        switch (GetCardWorkerResult()) {
        case -1:
            break;
        case 0:
            state->messageKind = 0;
        default:
            result = 0;
            break;
        case -5:
            result = 0xA;
            state->messageKind = 0xD;
            break;
        }
        break;
    }
    return result;
}
