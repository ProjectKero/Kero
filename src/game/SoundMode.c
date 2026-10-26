#include "game/SoundSystem.h"
#include "game/SoundMode.h"
#include "game/SetSeVolume.h"
#include "game/SetBgmVolume.h"
#include "game/GetSfxEmitterExtraDataSize.h"
#include "musyx/musyx.h"

s8 g_volumeLevels[4] = {0, 60, 100, 127};

/**
 * @note Address: 0x800CC688
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Always returns 0x84, actor type 13's extra-data buffer size. Its sole
 * caller is ActorTree's per-type size lookup (0 for most types, 0x120 for
 * type 8, this for type 13).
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
 * Applies sound mode `mode` (ApplySoundMode). Callers: OptionsMenu's
 * Stereo/Mono options row, PicwickMenuGrid, SaveSlotSelectState and
 * game/HolePreviewStateCluster.c.
 */
void SetSoundMode(s32 mode) {
    ApplySoundMode(mode);
}
