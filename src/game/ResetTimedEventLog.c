#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include "game/ResetTimedEventLog.h"
#include "game/PairedTimedEventLogs.h"

/**
 * @note Address: 0x800776AC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Clears g_pairedTimedEventLogs (all but unk84).
 */
void ResetTimedEventLog(void) {
    memset(&g_pairedTimedEventLogs, 0, offsetof(PairedTimedEventLogs, unk84));
}
