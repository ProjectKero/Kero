#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include <string.h>
#include "game/ClearTimingCountdown.h"
#include "game/DrawTimingCountdown.h"


/**
 * @note Address: 0x8006E3AC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Zeroes all 0x10 real bytes of g_timingCountdown.
 */
void ClearTimingCountdown(void) {
    memset(&g_timingCountdown, 0, sizeof(TimingCountdown));
}
