#include <dolphin/types.h>
#include "game/SetResultsMessageText.h"
#include "game/ResultsScreenContext.h"
#include "game/TypewriterText.h"



/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Shows `text` in the Results screen's typewriter box, or clears it when
 * `text` is NULL, and sets or clears the context's message-shown flag
 * (bit 2) to match.
 */
void SetResultsMessageText(const char *text) {
    ResultsScreenContext *state = g_resultsScreenContext;

    SetTypewriterTextString(state->messageText, text);
    SetTypewriterTextPosition(state->messageText, 86.0f, 50.0f);
    SetTypewriterTextFont(state->messageText, 0);
    SetTypewriterTextUnk26(state->messageText, 0x12);
    SetTypewriterTextColor(state->messageText, 0xC800);
    SetTypewriterTextCharInterval(state->messageText, 0.05f);
    SetTypewriterTextFadeSpeed(state->messageText, 4.0f);

    if (text != NULL) {
        state->flags |= 4;
    } else {
        state->flags &= ~4;
    }
}
