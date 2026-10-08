#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/PreloadMusicTrack.h"
#include "game/ForwardToSetMusicStreamVolumeRamp.h"
#include "game/OpPreloadMusicTrack.h"
#include "game/OpSetMusicStreamVolumeRamp.h"


/**
 * @note Address: 0x8002ABA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Preloads music track stack[-1]'s file (PreloadMusicTrack).
 */
void OpPreloadMusicTrack(KeroFiber *unused, void *ctx) {
    PreloadMusicTrack(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ABCC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Ramps the music stream's volume to stack[-2] over stack[-1] ms
 * (SetMusicStreamVolumeRamp).
 */
void OpSetMusicStreamVolumeRamp(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToSetMusicStreamVolumeRamp(stack[-2], stack[-1]);
}
