#include <dolphin/types.h>
#include "game/GetLevelStateByte.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x80098A5C
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns g_widgetRecordManager's own +1 byte field if g_widgetRecordManager is non-NULL, else
 * 0. Sole caller: game/StrokePlayLevelState.c's UpdateLevelStateStrokePlay.
 */
s32 MaybeGetLevelStateByte(void) {
    if (g_widgetRecordManager != NULL) {
        return *(g_widgetRecordManager + 1);
    }
    return 0;
}
