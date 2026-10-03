#include <dolphin/types.h>
#include "game/ConfigState.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066E98
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Pure getter for g_configState.threshold. Real signature has an s32 argument
 * (see game/GetConfigStateWord0x4.h) even though this body never reads it -
 * the real caller sets up a genuine r3 argument before the `bl`. 2 direct bl
 * callers found, neither yet identified.
 */
s32 GetConfigStateWord0x4(s32 arg) {
    return g_configState.threshold;
}
