#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A transparent forwarding wrapper, same shape as PlaySfxAtPositionA/B (both
 * parameters pass straight through untouched), but it calls
 * StartSfxVoice (LevelExitSoundCategoryThunks), which masks its 3
 * arguments to u16/u8/u8 and forwards them plus a fixed 0 to sndFXStartEx -
 * no position/float handling, unlike the PlaySfxAtPosition family. It is part
 * of the level-exit sound-category thunk cluster
 * (game/InvokeMarkerCallbackD.c and game/InvokeMarkerCallbackE.c also target
 * StartSfxVoice). `b` is a plain byte value here, not a pointer. 2
 * direct `bl` callers (0x8002B58C, 0x80045B48).
 */
#include "game/SoundSystem.h"
#include "game/PlaySfxAtVolume.h"

void PlaySfxAtVolume(s32 a, s32 b) {
    StartSfxVoice(a, b, 0x40);
}
