#include <dolphin/types.h>
#include "game/AppendTimedEventLogEntry.h"
#include "game/AppendTimedEventToLog.h"


/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Thin forwarder: passes `b`/`c` plus the fixed `g_timedEventLog` base
 * pointer and `a` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventLogEntry(f32 a, s32 b, s32 c) {
    AppendTimedEventToLog(&g_timedEventLog, b, c, a);
}
