#include <dolphin/types.h>
#include "game/AppendTimedEventPhaseLogEntry.h"
#include "game/AppendTimedEventToLog.h"


/**
 * @note Address: 0x8005ADF4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Thin forwarder: passes `b`/`c` plus the fixed `g_timedEventPhaseLog` base
 * pointer and `a` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventPhaseLogEntry(f32 a, s32 b, s32 c) {
    AppendTimedEventToLog(&g_timedEventPhaseLog, b, c, a);
}
