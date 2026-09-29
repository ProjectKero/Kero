#include <dolphin/types.h>
#include "game/EffectPresetConstants.h"
#include "game/InitRandomHeadingPresetB.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"

extern const f32 lbl_8029E640; /* 2 pi */
extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E660; /* 0.7f */
extern const f32 lbl_8029E6AC; /* 0.6f */
extern const f32 lbl_8029E6C0; /* 3.5f */
extern const f32 lbl_8029E6C4;
extern const f32 lbl_8029E6C8;
extern const f32 lbl_8029E6CC;
extern const f32 lbl_8029E6D0;

/**
 * @note Address: 0x8008A4F8
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x6C, in the
 * words below) and a random heading scaled by kPresetInitTwo: +0x28 is
 * twice the cosine and +0x30 twice the sine of a random angle, +0x2C zero.
 */
void InitRandomHeadingPresetB(void *owner, f32 *record) {
    f32 cosine;
    f32 sine;

    record[1] = lbl_8029E6C0;
    record[2] = lbl_8029E648;
    record[3] = lbl_8029E6C4;
    record[0x10] = lbl_8029E660;
    record[0x14] = lbl_8029E6C8;
    record[0x11] = lbl_8029E660;
    record[0x15] = lbl_8029E6C8;
    record[0x12] = lbl_8029E660;
    record[0x16] = lbl_8029E6C8;
    record[0x13] = lbl_8029E6AC;
    record[0x17] = lbl_8029E6CC;
    record[0x18] = kPresetField40Zero;
    record[0x19] = lbl_8029E6D0;
    record[0x1A] = kPresetField40Zero;
    record[0x1B] = kPresetField40Zero;
    SinCosPoly(&sine, &cosine, lbl_8029E640 * MTRandomFloat());
    record[0xA] = kPresetInitTwo * cosine;
    record[0xB] = kPresetField40Zero;
    record[0xC] = kPresetInitTwo * sine;
}
