#include <dolphin/types.h>
#include "game/AppendTimedEventLogEntry.h"
#include "game/fn_8006DE18.h"

extern TimedEventLog3C g_timedEventLog; /* real backing storage: game/DolphinRuntimeState.c's own `TimedEventLog3C g_timedEventLog` - address-contiguous immediately before g_timedEventLogSet (see game/AppendTimedEventCluster_80060DE8.c). */

/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Thin forwarder: passes `b`/`c` plus the fixed `g_timedEventLog` base
 * pointer and `a` straight through to fn_8006DE18.
 */
void AppendTimedEventLogEntry(f32 a, s32 b, s32 c) {
    fn_8006DE18(&g_timedEventLog, b, c, a);
}
