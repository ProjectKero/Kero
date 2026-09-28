#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/SaveSlotSelectState.h"
#include "game/WaitAndFadeSaveSlotSelectTransition.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/CardWorkerJobs.h"
#include "game/StopCardWorkerThread.h"
#include "game/GetCardWorkerResult.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"
#include "game/PlayUISound.h"
#include "game/SaveSlotState.h"
#include "game/ProbeCardStatus.h"

extern u8 g_saveDataBuffer[0x418];

extern const f32 lbl_8029EAF0; /* 1.0f */
extern const f32 lbl_8029EB1C; /* 0.1f */

/**
 * @note Address: 0x8009CEDC
 * @note Size: 0x188
 * @note Match: 100.00% (fuzzy)
 *
 * Phases 2 and 3 of the save slot picker (lbl_8016EFF0): fades to black,
 * unmounts the Memory Card (or just stops the card worker thread if none is
 * mounted), and once the fade has finished and the worker is idle requests
 * the next game state - GAME_STATE_HOLE_PREVIEW from phase 2, back to
 * GAME_STATE_FRONT_END from phase 3 (ProbeSaveSlotSelectCard's B-button
 * exit). The save picker's counterpart of WaitAndFadeSaveScreenTransition.
 */
s32 WaitAndFadeSaveSlotSelectTransition(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextState;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveSlotSelectFadeOutColorStart;
        colorEnd.c = kSaveSlotSelectFadeOutColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, lbl_8029EAF0, lbl_8029EB1C);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        } else {
            StopCardWorkerThread(0);
        }

        state->subStep = 1;
    }

    if (state->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            state->cardMounted = 0;
            StopCardWorkerThread(0);
        } else {
            return -1;
        }
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration && GetCardWorkerResult() == 0) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        if (state->phase == 2) {
            nextState = GAME_STATE_HOLE_PREVIEW;
        } else {
            nextState = GAME_STATE_FRONT_END;
        }
        g_nextGameStateIndex = nextState;
    }

    return -1;
}

/**
 * @note Address: 0x8009D064
 * @note Size: 0x1D4
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 1 of the save slot picker (lbl_8016EFF0): moves the slot cursor
 * (wrapping over the 4 slots), leaves through phase 3 on B, and otherwise
 * probes channel 0's Memory Card. When its classification (`cardStatus`)
 * changes, a ready card goes on to
 * phase 4 (mount the card, fn_8009CDCC) and a missing card or a wrong
 * device to phase 7 with the matching message.
 */
s32 ProbeSaveSlotSelectCard(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextPhase = -1;
    s32 step;
    s32 status;

    if (state->subStep == 0) {
        state->recordCount = 0;
        state->unk69 = 0;
        state->cardStatus = 0;
        ((SaveSlotData *) (g_saveDataBuffer + 0x18))[3].kdMagic = 0;
        ((SaveSlotData *) (g_saveDataBuffer + 0x18))[2].kdMagic = 0;
        ((SaveSlotData *) (g_saveDataBuffer + 0x18))[1].kdMagic = 0;
        ((SaveSlotData *) (g_saveDataBuffer + 0x18))[0].kdMagic = 0;
        state->subStep = 1;
    }

    {
        u32 trg = pad->trg;

        step = 0;
        if (trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            step = -1;
        }
        if (trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            step = 1;
        }
    }
    if (step != 0) {
        step += state->cursor;
        if (step < 0) {
            step = 3;
        } else if (step > 3) {
            step = 0;
        }
        state->cursor = step;
        PlayUISound(0x177);
    }

    if (pad->trg & PAD_BUTTON_B) {
        PlayUISound(0x17B);
        return 3;
    }

    status = ClassifyCardProbe(state, 0);
    if (state->cardStatus != status) {
        state->cardStatus = status;
        switch (status) {
        case 1:
            nextPhase = 4;
            state->messageKind = 0;
            break;
        case 3:
            nextPhase = 7;
            state->messageKind = 1;
            break;
        case 2:
            nextPhase = 7;
            state->messageKind = 5;
            break;
        }
    }

    return nextPhase;
}
