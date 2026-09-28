#include <dolphin/types.h>
#include "game/sweep/fn_800BA768.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/LanguageStringTables.h"

#include "game/GetLanguage.h"

/**
 * @note Address: 0x8009C40C
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Shows save-screen message `code` (1-based) in the state's widget right
 * away. Called by several `g_saveScreenStateHandlers` entries
 * (game/fn_8009E2E8.c, game/fn_8009E868.c, game/fn_8009DE74.c,
 * game/fn_8009E0C4.c) with codes 2/0x11/0xF/3. It is the same lookup
 * UpdateSaveScreenState makes when `messageKind` changes, done directly:
 * it clears `messageKind`/`prevMessageKind` so nothing stays pending.
 * Retail re-reads `state->widget` at each use.
 *
 * The `GetLanguage` call goes straight into the table subscript; storing it
 * in a local first gives an `add+lwz -4` shape instead of retail's
 * `subi+lwzx`.
 */
void ShowSaveScreenMessage(SaveSlotSelectState *state, s32 code) {
    char **messages;

    fn_800BA768(state->widget);
    messages = lbl_80169B4C[GetLanguage()];
    SetWidgetRecordText(state->widget, messages[code - 1]);
    state->widget->flags &= ~4;
    state->prevMessageKind = 0;
    state->messageKind = 0;
}
