#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/UpdateSaveScreenActorState.h"
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/PadTriggerPopup.h"
#include "game/PlayUISound.h"
#include "game/UnlockBottleCap.h"
#include "game/CardWorkerJobs.h"
#include "game/GetCardWorkerResult.h"


/**
 * @note Address: 0x8009F0EC
 * @note Size: 0x240
 *
 * Save screen phase 0: runs the save dialogue with the event scripts.
 * The first frame hides the widget, drops any popup, starts the dialogue
 * at step 10 with the save result (after another phase) or at step 0,
 * and unmounts the memory card if mounted; the unmount is retried until
 * the card worker reports done (0) or no card (-3).
 *
 * By dialogStep: 0 and 2 put the cursor on yes and no; 1 and 3 ask yes
 * or no (up/down moves, A answers with the cursor, B cancels with -1)
 * and advance the step; 5 and 6 go to phases 3 and 4; 10 shows the save
 * result; 20 counts the save (the 50th unlocks King Hippity-Hop,
 * UnlockBottleCap 0x29) and returns phase 1.
 *
 * NonMatching: the code matches, but its jump table belongs to the save
 * screen TU's .data (0x80172BC0 onward, with g_saveScreenStateHandlers),
 * which a unit on its own can't reach at the 4-aligned 0x80172CCC.
 */
s32 UpdateSaveScreenActorState(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    ActorEventRecordManager *events = g_scene->eventRecords;
    u32 bits;

    if (state->subStep == 0) {
        state->widget->flags |= 4;

        if (state->popup != NULL) {
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }

        if (state->prevPhase != 0) {
            events->dialogStep = 0xA;
            events->dialogChoice = state->saveResult;
        } else {
            events->dialogStep = 0;
        }

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }

        state->subStep += 1;
    }

    if (state->cardMounted != 0) {
        switch (GetCardWorkerResult()) {
        case -1:
            break;
        case -3:
        case 0:
            state->cardMounted = 0;
            break;
        default:
            SubmitCardUnmountJob(0);
            break;
        }
    }

    switch (events->dialogStep) {
    case 0:
        state->cursor = 0;
        break;

    case 1:
    case 3:
        state->flags |= 1;

        if ((pad->trg & (PAD_BUTTON_DOWN | PAD_BUTTON_UP | PAD_SYNTH_SUBSTICK_UP |
                PAD_SYNTH_SUBSTICK_DOWN | PAD_SYNTH_STICK_UP | PAD_SYNTH_STICK_DOWN)) != 0) {
            state->cursor ^= 1;
            PlayUISound(0x177);
        }

        bits = pad->trg;
        if (bits & (PAD_BUTTON_B | PAD_BUTTON_A)) {
            if (bits & PAD_BUTTON_B) {
                PlayUISound(0x17B);
                events->dialogChoice = -1;
            } else if (bits & PAD_BUTTON_A) {
                events->dialogChoice = (state->cursor == 0);
                PlayUISound(0x178);
            }
            events->dialogStep += 1;
            state->flags &= ~1;
        }
        break;

    case 2:
        state->cursor = 1;
        break;

    case 5:
        return 3;

    case 6:
        return 4;

    case 10:
        state->cursor = (state->saveResult == 1);
        break;

    case 20:
        if (g_currentSaveSlot->saveCount < 50 && ++g_currentSaveSlot->saveCount >= 50) {
            UnlockBottleCap(0x29);
        }
        state->saveResult = 0;
        return 1;

    default:
        break;
    }

    return -1;
}
