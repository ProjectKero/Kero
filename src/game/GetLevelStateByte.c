#include <dolphin/types.h>
#include "game/GetLevelStateByte.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x80098A5C
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns lbl_8029C188's own +1 byte field if lbl_8029C188 is non-NULL, else
 * 0. Sole caller: game/StrokePlayLevelState.c's UpdateLevelStateStrokePlay.
 */
s32 MaybeGetLevelStateByte(void) {
    if (lbl_8029C188 != NULL) {
        return *(lbl_8029C188 + 1);
    }
    return 0;
}
