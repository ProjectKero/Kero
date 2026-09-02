#include <dolphin/types.h>

extern f32 lbl_8029E6F4;

/**
 * @note Address: 0x8008AE7C
 * @note Size: 0x14
 *
 * NonMatching: real logic 100% correct - retail interleaves as
 * load-const/store1/subtract/store2, this compile does
 * load-const/subtract/store1/store2 (tried both the natural statement
 * order and hoisting the subtraction into its own local; this form
 * has the smallest residual, 2 of 5 words), a scheduling tie-break
 * not chased further. Called from game/ConfigureSoundSource.c as part
 * of a sound-source setup sequence (loop mode/pan/volume/pitch
 * defaults) - sets a sound handle's own +8 field to `param0`
 * verbatim, and +0xC to `param1 - lbl_8029E6F4`. No other bl callers
 * found. Real struct/field names (likely pan/volume or pitch-related)
 * unconfirmed.
 */
void MaybeSetSoundSourceParams(void *handle, f32 param0, f32 param1) {
    f32 result = param1 - lbl_8029E6F4;
    *(f32 *) ((u8 *) handle + 8) = param0;
    *(f32 *) ((u8 *) handle + 0xC) = result;
}
