#include <dolphin/types.h>
#include "game/SoundSystem.h"
#include "game/SoundMode.h"
#include "game/SetSeVolume.h"
#include "game/SetBgmVolume.h"
#include "game/GetSfxEmitterExtraDataSize.h"

s8 g_volumeLevels[4] = {0, 60, 100, 127};

/**
 * @note Address: 0x800CC688
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Always returns the constant 0x84. Confirmed sole caller is
 * ActorTree, which uses this as actor type 13's extra-data
 * buffer size (a per-type dispatch that's 0 for most types, a fixed
 * 0x120 for type 8, this dynamic-looking-but-constant value for type
 * 13).
 */
s32 GetSfxEmitterExtraDataSize(void) {
    return 0x84;
}

/**
 * @note Address: 0x800CC658
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Fades the music to Options volume setting `level` over 20 ms.
 */
void SetBgmVolume(s32 level) {
    FadeBgmMasterVolume(g_volumeLevels[level], 20);
}

/**
 * @note Address: 0x800CC628
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Fades the sound effects to Options volume setting `level` over 20 ms.
 */
void SetSeVolume(s32 level) {
    FadeSeMasterVolume(g_volumeLevels[level], 20);
}

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 * @note Match: 100%
 *
 * 1-arg thunk, not 0-arg - confirmed via retail disasm
 * (0x800CC608-0x800CC627): a plain stwu/mflr/stw 0x10-frame around a single
 * `bl 0x800CDE34` (ApplySoundMode), with r3 never touched in between, so
 * this function's own argument passes straight through to the callee (the
 * classic hidden-register-forward idiom, same class as ArcSinPoly's float
 * case). Every real caller already passes a value - OptionsMenu's Stereo/Mono
 * options row, PicwickMenuGrid, SaveSlotSelectState,
 * game/HolePreviewStateCluster.c - each via its own local 1-arg extern.
 */
void SetSoundMode(s32 arg0) {
    ApplySoundMode(arg0);
}
