#include <dolphin/types.h>
#include "game/ConfigState.h"
#include "game/DolphinRuntimeState.h"
#include "game/CompareConfigStateWords.h"


/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * If `g_configState.active` is clear, returns 0. Otherwise returns
 * `g_configState.threshold >= g_configState.baseline` (a plain signed
 * comparison, real 0/1 boolean).
 */
s32 CompareConfigStateWords(s32 arg) {
    s32 a;
    s32 b;

    if (g_configState.active == 0) {
        return 0;
    }
    a = g_configState.threshold;
    b = g_configState.baseline;
    return a >= b;
}
