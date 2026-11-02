#include "game/SoundSystem.h"
#include "game/InitMusicStream.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/InitSoundBankAndAmbientChannels.h"
#include "game/AmbientSoundChannel.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing; takes (and ignores) the level message argument its caller
 * LevelStateUpdate sets up.
 */
void OnLevelMessageClosed(s32 message) {
}

/**
 * @note Address: 0x800CD004
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Returns the applied sound mode byte (GetAppliedSoundMode).
 */
s32 GetSoundMode(void) {
    return GetAppliedSoundMode();
}

/**
 * @note Address: 0x800CCF94
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Called once from MainLoop, at boot. Registers Z_Malloc/
 * Z_Free as the heap-allocator callbacks for InitSoundBankState
 * (the sound-engine init), then zeroes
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

/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Forwards to InitMusicStreamState. Called from GameBoot's boot-sequence
 * dispatch table (case 7).
 */
void InitMusicStream(void) {
    InitMusicStreamState();
}
