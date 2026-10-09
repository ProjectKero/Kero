#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/WorldHubState.h"
#include "game/WorldHub.h"
#include "game/WorldHubPauseMenu.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/TextLinePair.h"
#include "game/FrontEnd.h"
#include "game/ForwardToGetSoundModeByte.h"

/**
 * @note Address: 0x80043A74
 * @note Size: 0x2D8
 * @note Match: 100.00% (fuzzy)
 *
 * The world hub's pause menu, run instead of the phase handlers while
 * `state->paused` is set. Step 0 is the plain pause screen, which START
 * closes. Otherwise it opens a CONTINUE/QUIT popup; QUIT asks Yes/No, and
 * Yes quits to the front end. Every other answer closes the menu.
 */
void UpdateWorldHubPauseMenu(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 language = GetLanguage();
    s32 result;

    if (state->pauseMenuStep == 0) {
        if (pad->trg & PAD_BUTTON_START) {
            state->paused = FALSE;
            StartChampionFade();
        }
    } else if (state->pauseMenuStep == 1) {
        state->activePopupWidget = AllocPadTriggerPopupRecord();
        if (state->activePopupWidget != NULL) {
            AddPadTriggerPopupItem(state->activePopupWidget, 0, g_pauseMenuPrompts[language].line0, PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED);
            AddPadTriggerPopupItem(state->activePopupWidget, 1, g_pauseMenuPrompts[language].line1, 0);
        }
        SetPadTriggerPopupPos(state->activePopupWidget, 0xE0, 0xC4, 1);
        SetPadTriggerPopupSlidePos(state->activePopupWidget, 0xE0, 0xC4, 1);
        state->activePopupWidget->flags = (u16) (state->activePopupWidget->flags & ~0x4005);
        InitPadTriggerPopupRecord(state->activePopupWidget, PopupItemListCallback, 0x10, 0);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        state->activePopupWidget->flags |= 5;
        state->pauseMenuStep++;
    } else if (state->pauseMenuStep == 2) {
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            state->activePopupWidget = NULL;
            if (result == 1) {
                state->activePopupWidget = AllocPadTriggerPopupRecord();
                if (state->activePopupWidget != NULL) {
                    AddPadTriggerPopupItem(state->activePopupWidget, 0, g_confirmPrompts[language].line0, 0);
                    AddPadTriggerPopupItem(state->activePopupWidget, 1, g_confirmPrompts[language].line1, PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED);
                }
                SetPadTriggerPopupPos(state->activePopupWidget, 0xE0, 0xC4, 1);
                SetPadTriggerPopupSlidePos(state->activePopupWidget, 0xE0, 0xC4, 1);
                state->activePopupWidget->flags = (u16) (state->activePopupWidget->flags & ~0x4005);
                InitPadTriggerPopupRecord(state->activePopupWidget, PopupItemListCallback, 0x10, 0);
                state->activePopupWidget->flags |= 5;
                state->pauseMenuStep++;
            } else {
                state->paused = FALSE;
                StartChampionFade();
            }
        }
    } else if (state->pauseMenuStep == 3) {
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            state->activePopupWidget = NULL;
            ClearPadSlotFlags(1);
            if (result == 0) {
                OnLevelMessageClosed(0);
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_FRONT_END;
            } else {
                state->paused = FALSE;
                StartChampionFade();
            }
        }
    }

    if (!state->paused) {
        OnLevelMessageClosed(0);
    }
}
