#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/RemoveSoundListener.h"
#include "game/SoundBankState.h"

/**
 * @note Address: 0x800CD028
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Removes the game's 3D sound listener from MusyX, if it was added.
 */
void RemoveSoundListener(void) {
    if (g_songBankState.listenerActive != 0) {
        g_songBankState.listenerActive = 0;
        sndRemoveListener(&g_songBankState.listener);
    }
}
