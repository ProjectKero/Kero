#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/SetTimingCountdownStep.h"
#include "game/PlayUISound.h"
#include "game/DrawTimingCountdown.h"


/**
 * @note Address: 0x8006E2F4
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * First arg (`a`) is dead. Sets g_timingCountdown.remaining to `b`; at 0
 * it also records the tick count as refTicks. Then plays one of 4 UI sound effects selected by `b`
 * (0=0x13b, 1=0x13a, 2=0x139, 3=0x138); any other value plays nothing.
 */
void SetTimingCountdownStep(s32 a, s32 b) {
    g_timingCountdown.remaining = (u8) b;
    if ((u8) b == 0) {
        g_timingCountdown.refTicks = g_timingCountdown.ticks;
    }

    switch (b) {
    case 3:
        PlayUISound(0x138);
        break;
    case 2:
        PlayUISound(0x139);
        break;
    case 1:
        PlayUISound(0x13A);
        break;
    case 0:
        PlayUISound(0x13B);
        break;
    }
}
