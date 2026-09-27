#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/TypewriterText.h"

/**
 * @note Address: 0x8009DB04
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_SAVE_SCREEN. Returns whether the Save screen's typewriter
 * box (at `g_saveSlotSelectState` +0x1C) has finished its text.
 */
s32 IsSaveScreenMessageFinished(void) {
    return IsTypewriterTextFinished(*(TypewriterText **) ((u8 *) g_saveSlotSelectState + 0x1C));
}


/**
 * @note Address: 0x8009DB2C
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * The Save screen's counterpart of SetResultsMessageText: shows `text`
 * (or clears the box for NULL) in the typewriter box at
 * `g_saveSlotSelectState` +0x1C, positioned lower on screen, with no
 * shown-flag bookkeeping.
 */
void SetSaveScreenMessageText(const char *text) {
    void *base = g_saveSlotSelectState;

    SetTypewriterTextString(*(TypewriterText **) ((u8 *) base + 0x1C), text);
    SetTypewriterTextPosition(*(TypewriterText **) ((u8 *) base + 0x1C), 73.0f, 410.0f);
    SetTypewriterTextFont(*(TypewriterText **) ((u8 *) base + 0x1C), 0);
    SetTypewriterTextUnk26(*(TypewriterText **) ((u8 *) base + 0x1C), 0xA);
    SetTypewriterTextColor(*(TypewriterText **) ((u8 *) base + 0x1C), 0xC800);
    SetTypewriterTextCharInterval(*(TypewriterText **) ((u8 *) base + 0x1C), 0.05f);
    SetTypewriterTextFadeSpeed(*(TypewriterText **) ((u8 *) base + 0x1C), 4.0f);
}
