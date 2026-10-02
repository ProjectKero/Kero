#include <dolphin/types.h>
#include "game/AppendTimedEventPhaseLogEntry.h"
#include "game/AppendTimedEventToLog.h"

extern TimedEventLog3C lbl_80263B28; /* real backing storage: game/DolphinRuntimeState.c's own `TimedEventLog3C lbl_80263B28` - see game/ResetTimedEventPhaseLogs.c. This is the append caller that file's own comment noted wasn't found yet. */

/**
 * @note Address: 0x8005ADF4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Thin forwarder: passes `b`/`c` plus the fixed `lbl_80263B28` base
 * pointer and `a` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventPhaseLogEntry(f32 a, s32 b, s32 c) {
    AppendTimedEventToLog(&lbl_80263B28, b, c, a);
}
