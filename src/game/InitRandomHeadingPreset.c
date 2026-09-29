#include <dolphin/types.h>
#include "game/EffectPresetConstants.h"
#include "game/InitRandomHeadingPreset.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"

extern const f32 lbl_8029E640; /* 2 pi */
extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E688; /* 0.1f */
extern const f32 lbl_8029E6A8; /* -0.4f */
extern const f32 lbl_8029E6AC; /* 0.6f */
extern const f32 lbl_8029E6B0; /* -0.8f */
extern const f32 lbl_8029E6B4; /* -1.0f */
extern const f32 lbl_8029E6B8; /* -0.4f */

/**
 * @note Address: 0x8008A15C
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x68, in the
 * words below) and a random heading: +0x28 is the cosine and +0x30 the sine
 * of a random angle, +0x2C zero.
 *
 * `owner` is not read; the record is the second argument.
 */
void InitRandomHeadingPreset(void *owner, f32 *record) {
    f32 cosine;
    f32 sine;

    record[1] = lbl_8029E648;
    record[2] = kPresetField3COne;
    record[3] = kPresetInitTwo;
    record[0x10] = kPresetField3COne;
    record[0x14] = lbl_8029E6A8;
    record[0x11] = kPresetField3COne;
    record[0x15] = lbl_8029E6A8;
    record[0x12] = lbl_8029E6AC;
    record[0x16] = lbl_8029E6B0;
    record[0x13] = lbl_8029E648;
    record[0x17] = lbl_8029E6B4;
    record[0x18] = lbl_8029E688;
    record[0x19] = lbl_8029E6B8;
    record[0x1A] = kPresetField40Zero;
    record[0x1B] = kPresetField40Zero;
    SinCosPoly(&sine, &cosine, lbl_8029E640 * MTRandomFloat());
    record[0xA] = cosine;
    record[0xB] = kPresetField40Zero;
    record[0xC] = sine;
}
