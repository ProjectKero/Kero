#include <dolphin/types.h>
#include <string.h>
#include "game/AmbientSoundChannelState.h"
#include "game/GameHeap.h"

extern void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *));

/**
 * @note Address: 0x800CCF94
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Called once from game/MainLoop.c, at boot. Registers GameHeapAlloc/
 * GameHeapFree as the heap-allocator callbacks for InitSoundBankState
 * (game/InitSoundBankState.c, the real sound-engine init), then zeroes
 * the whole 8-slot g_ambientSoundChannelState array and resets every
 * slot's own `loadedTrackId` field to -1 (no track loaded).
 */
void InitSoundBankAndAmbientChannels(void) {
    s32 i;

    InitSoundBankState(GameHeapAlloc, GameHeapFree);
    memset(g_ambientSoundChannelState, 0, sizeof(g_ambientSoundChannelState));
    for (i = 0; i < 8; i++) {
        g_ambientSoundChannelState[i].loadedTrackId = -1;
    }
}
