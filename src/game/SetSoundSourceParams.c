#include <dolphin/types.h>

extern f32 lbl_8029E6F4;

/**
 * @note Address: 0x8008AE7C
 * @note Size: 0x14
 *
 * true 100% - MWCC's own instruction scheduler (part of -O4) always
 * hoisted the independent `fsubs` right after the `lfs` regardless of
 * source statement order, moving it ahead of the first `stfs`; needed
 * `-schedule off` (this file only) to make MWCC emit the natural
 * load/store/subtract/store source order verbatim, matching retail.
 * Called from game/ConfigureSoundSource.c as part of a sound-source
 * setup sequence (loop mode/pan/volume/pitch defaults) - sets a sound
 * handle's own +8 field to `param0` verbatim, and +0xC to
 * `param1 - lbl_8029E6F4`. No other bl callers found. Real struct/field
 * names (likely pan/volume or pitch-related) unconfirmed.
 */
void MaybeSetSoundSourceParams(void *handle, f32 param0, f32 param1) {
    f32 offset = lbl_8029E6F4;
    *(f32 *) ((u8 *) handle + 8) = param0;
    *(f32 *) ((u8 *) handle + 0xC) = param1 - offset;
}
