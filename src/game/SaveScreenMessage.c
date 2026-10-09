#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotSelect.h"
#include "game/TypewriterText.h"
#include "game/SaveScreenMessage.h"

/**
 * @note Address: 0x8009DB04
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_SAVE_SCREEN. Returns whether the Save screen's typewriter
 * box (`g_saveSlotSelectState->typewriter`) has finished its text.
 */
s32 IsSaveScreenMessageFinished(void) {
    return IsTypewriterTextFinished(g_saveSlotSelectState->typewriter);
}


/**
 * @note Address: 0x8009DB2C
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * The Save screen's counterpart of SetResultsMessageText: shows `text`
 * (or clears the box for NULL) in the typewriter box
 * `g_saveSlotSelectState->typewriter`, positioned lower on screen, with no
 * shown-flag bookkeeping.
 */
void SetSaveScreenMessageText(const char *text) {
    SaveSlotSelectState *state = g_saveSlotSelectState;

    SetTypewriterTextString(state->typewriter, text);
    SetTypewriterTextPosition(state->typewriter, 73.0f, 410.0f);
    SetTypewriterTextFont(state->typewriter, 0);
    SetTypewriterTextUnk26(state->typewriter, 0xA);
    SetTypewriterTextColor(state->typewriter, 0xC800);
    SetTypewriterTextCharInterval(state->typewriter, 0.05f);
    SetTypewriterTextFadeSpeed(state->typewriter, 4.0f);
}
