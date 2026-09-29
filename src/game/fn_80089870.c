#include <dolphin/types.h>
#include "game/EffectPresetConstants.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"
#include "game/fn_80050F5C.h"
#include "game/fn_80050F90.h"
#include "game/fn_80089870.h"

extern const f32 lbl_8029E63C; /* 0.2f */
extern const f32 lbl_8029E640; /* 2 pi */
extern const f32 lbl_8029E644; /* 0.4f */
extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E660;
extern const f32 lbl_8029E670;
extern const f32 lbl_8029E67C;
extern const f32 lbl_8029E680;
extern const f32 lbl_8029E694;
extern const f32 lbl_8029E698;

/**
 * @note Address: 0x80089870
 * @note Size: 0x158
 * @note Match: 100% (fuzzy)
 *
 * Sibling of InitScatterPreset: fills an effect preset record with fixed
 * values (+0x4 to +0xC), a random spin (+0x60 to +0x6C) and a random
 * scatter that moves the position fields +0x1C and +0x24 (and drops +0x20 by
 * 5) and sets the velocity +0x28, +0x30 to the direction scaled by 0.4. The
 * owner's effect then adds the record (fn_80050F5C with the position and
 * velocity, fn_80050F90 with scale 0.5).
 */
void fn_80089870(void **owner, f32 *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spinA;
    f32 spinB;
    void **effect;

    record[1] = kPresetInitTwo;
    record[2] = lbl_8029E680;
    record[3] = kPresetField40Zero;
    spinA = -(lbl_8029E660 * MTRandomFloat() - lbl_8029E694);
    spinB = lbl_8029E698 * MTRandomFloat() + lbl_8029E67C;
    record[0x18] = spinA;
    record[0x19] = lbl_8029E648 * (spinB - spinA);
    record[0x1A] = lbl_8029E640 * MTRandomFloat();
    record[0x1B] = lbl_8029E644 * (MTRandomFloat() - lbl_8029E648);
    scatter = lbl_8029E670 * MTRandomFloat() + lbl_8029E63C;
    SinCosPoly(&sine, &cosine, lbl_8029E640 * MTRandomFloat());
    record[7] = cosine * scatter + record[7];
    record[8] = record[8] - kFive;
    record[9] = sine * scatter + record[9];
    record[0xA] = lbl_8029E644 * cosine;
    record[0xB] = kPresetField40Zero;
    record[0xC] = lbl_8029E644 * sine;
    effect = (void **) *owner;
    fn_80050F5C(*effect, &record[7], &record[0xA]);
    fn_80050F90(*effect, record, lbl_8029E648);
}
