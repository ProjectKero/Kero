#include <dolphin/types.h>
#include <string.h>
#include "game/ConfigState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"

ConfigState g_configState;

u8 g_configStateIndex = 0xFF;

/**
 * @note Address: 0x80066F10
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 0x14 of `g_configState`'s 0x18 real bytes, leaving its
 * own `+0x14` field untouched.
 */
void ClearConfigStateHead(void) {
    memset(&g_configState, 0, 0x14);
}

/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * First arg (`a`) is dead. Resets the shared `g_configState`
 * config-state blob to `{ active=1, threshold=0, baseline=b, flags=0,
 * word10=0 }`, then, only if the active player has no pad assigned
 * (`padSlotIndex == -1`, i.e. a CPU/attract-mode player), overwrites
 * `threshold` with `(b * cpuAccuracy) / 100`.
 */
void ResetConfigState(s32 a, s32 b) {
    ConfigState *cfg = &g_configState;
    LevelData *level;

    cfg->active = 1;
    cfg->threshold = 0;
    cfg->baseline = b;
    cfg->flags = 0;
    cfg->word10 = 0;

    level = g_levelData;
    if (level->playerStates[level->activePlayer].padSlotIndex != -1) {
        return;
    }
    cfg->threshold = (b * level->playerStates[level->activePlayer].cpuAccuracy) / 100;
}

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

/**
 * @note Address: 0x80066E54
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real signature has an s32 argument (see game/
 * SetConfigStateWord.h) even though this body never reads it - both real
 * callers set up a genuine r3 argument before the `bl`. Resets
 * g_configState.active to 0. 2 direct bl callers found, neither yet
 * identified.
 */
void ResetConfigStateByte(s32 value) {
    g_configState.active = 0;
}

/**
 * @note Address: 0x80066E44
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Pure getter for g_configState.word10, pairing with SetConfigStateWord
 * (game/SetConfigStateWord.c). Real signature has an s32 argument (see
 * game/SetConfigStateWord.h) even though this body never reads it. Sole bl
 * caller at 0x8002ADC0 (OpGetConfigStateWord, game/
 * KeroNatives_8002AD5C.c).
 */
s32 GetConfigStateWord(s32 arg) {
    return g_configState.word10;
}

/**
 * @note Address: 0x80066E34
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - trivial setter for g_configState.word10. Part
 * of a small cluster of getters/setters into this same struct (see siblings
 * GetConfigStateWord.c/ResetConfigStateByte.c/ GetConfigStateWord0x4.c). 4
 * direct bl callers found, none yet identified.
 */
void SetConfigStateWord(s32 unused, s32 value) {
    g_configState.word10 = value;
}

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
