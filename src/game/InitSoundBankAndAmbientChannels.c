#include <dolphin/types.h>
#include <string.h>
#include "game/AmbientSoundChannelState.h"
#include "doom/z_zone.h"
#include "game/SoundSystem.h"
#include "game/InitSoundBankAndAmbientChannels.h"
#include "game/AmbientSoundChannel.h"

/**
 * @note Address: 0x800CCF94
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Called once from game/MainLoop.c, at boot. Registers Z_Malloc/
 * Z_Free as the heap-allocator callbacks for InitSoundBankState
 * (game/InitSoundBankState.c, the real sound-engine init), then zeroes
 * the whole 8-slot g_ambientSoundChannelState array and resets every
 * slot's own `loadedTrackId` field to -1 (no track loaded).
 */
void InitSoundBankAndAmbientChannels(void) {
    s32 i;

    InitSoundBankState(Z_Malloc, Z_Free);
    memset(g_ambientSoundChannelState, 0, sizeof(g_ambientSoundChannelState));
    for (i = 0; i < 8; i++) {
        g_ambientSoundChannelState[i].loadedTrackId = -1;
    }
}
