#include <dolphin/types.h>
#include "game/DolphinRuntimeState.h"
#include "game/ResetConfigThreshold.h"


/**
 * @note Address: 0x80066E18
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * If g_configState's own offset-0 flag is set, copies its +0x8 s32 field
 * into its +0x4 field - the same +0x4 field game/GetConfigStateWord0x4.c's
 * GetConfigStateWord0x4 reads and game/SetConfigStateWord.c's sibling
 * setter writes. No confirmed caller found yet.
 */
void ResetConfigThreshold(s32 value) {
    if (g_configState.active != 0) {
        g_configState.threshold = g_configState.baseline;
    }
}
