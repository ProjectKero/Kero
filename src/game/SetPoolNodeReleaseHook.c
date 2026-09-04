#include <dolphin/types.h>
#include "game/SetPoolNodeReleaseHook.h"

/**
 * @note Address: 0x8012CB54
 * @note Size: 0x8
 *
 * Sets the global g_poolNodeReleaseHook to arg0. Sibling of
 * game/SetPoolNodeListHead.c (same shape, different global). True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeSetPoolNodeReleaseHook(s32 arg0) {
    extern s32 g_poolNodeReleaseHook;

    g_poolNodeReleaseHook = arg0;
}
