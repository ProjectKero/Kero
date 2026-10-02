#include <dolphin/types.h>
#include <string.h>
#include "game/ResetTimedEventPhaseLogs.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/fn_8006DE64.h"

extern TimedEventLog3C lbl_80263B28; /* real backing storage: game/DolphinRuntimeState.c's own `TimedEventLog3C lbl_80263B28` */

/**
 * @note Address: 0x8005ADB8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Clears g_timedEventPhaseLogs, then resets lbl_80263B28.
 */
void ResetTimedEventPhaseLogs(void) {
    memset(&g_timedEventPhaseLogs, 0, sizeof(g_timedEventPhaseLogs));
    fn_8006DE64(&lbl_80263B28);
}
