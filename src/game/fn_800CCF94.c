#include <dolphin/types.h>
#include <string.h>
#include "game/AmbientSoundChannelState.h"
#include "game/GameHeap.h"

/* fn_800CDEB8 (0x800CDEB8, size 0x238) is still fully unclaimed - real
 * signature unconfirmed beyond what this call site's own disasm shows
 * (2 function-pointer arguments, matching GameHeapAlloc/GameHeapFree's
 * own real prototypes). */
extern void fn_800CDEB8(void *(*alloc)(u32), void (*free)(void *));

/**
 * @note Address: 0x800CCF94
 * @note Size: 0x70
 *
 * First-time decompile of a previously fully-unclaimed gap. Registers
 * GameHeapAlloc/GameHeapFree as the heap-allocator callbacks for the
 * still-unclaimed fn_800CDEB8 (likely a sound-engine init call, given
 * its size and this file's own address sitting in the sound/music
 * engine region alongside MaybeAcquireSoundChannel/
 * MaybeUpdateMusicStreamState - see game/ResetDebugMarkerEventState.c's
 * own comment), then zeroes the whole 8-slot g_ambientSoundChannelState
 * array and resets every slot's own `loadedTrackId` field to -1 (no
 * track loaded). No caller found yet; real function name unconfirmed.
 */
void fn_800CCF94(void) {
    s32 i;

    fn_800CDEB8(GameHeapAlloc, GameHeapFree);
    memset(g_ambientSoundChannelState, 0, sizeof(g_ambientSoundChannelState));
    for (i = 0; i < 8; i++) {
        g_ambientSoundChannelState[i].loadedTrackId = -1;
    }
}
