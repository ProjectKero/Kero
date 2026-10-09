#include <dolphin/types.h>
#include "game/HelpPopupCallback.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/LocalizedText.h"

/**
 * @note Address: 0x800BF0A8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * The help popup's callback: op 3 draws it with DrawScoreboardMessageText,
 * and op 2 forwards the pad buttons to HandleHelpPopupInput unless flags bits
 * 0x1800 are set. Every other op returns 0.
 */
s32 HelpPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    if (op == 3) {
        return DrawScoreboardMessageText(record, arg);
    }
    if (op == 2 && (record->flags & 0x1800) == 0) {
        return HandleHelpPopupInput(record, arg);
    }
    return 0;
}
