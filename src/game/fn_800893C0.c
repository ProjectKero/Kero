#include <dolphin/types.h>
#include "game/EffectPresetConstants.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"
#include "game/fn_80050F5C.h"
#include "game/fn_80050F90.h"
#include "game/fn_800893C0.h"

extern const f32 lbl_8029E63C; /* 0.2f */
extern const f32 lbl_8029E640; /* 2 pi */
extern const f32 lbl_8029E644; /* 0.4f */
extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E670;
extern const f32 lbl_8029E680;
extern const f32 lbl_8029E684;
extern const f32 lbl_8029E688;

/**
 * @note Address: 0x800893C0
 * @note Size: 0x15C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_80089870: fills an effect preset record with fixed values
 * (+0x4 to +0xC), a random spin (+0x60 to +0x6C) and a random scatter that
 * moves the position fields +0x1C and +0x24 (and drops +0x20 by 5), but
 * sets the velocity +0x28, +0x30 to the opposite direction. The owner's
 * effect then adds the record (fn_80050F5C with the position and velocity,
 * fn_80050F90 with scale 1). Retail loads 0.2 afresh at each use, hence no
 * common subexpression elimination.
 */
#pragma opt_common_subs off
void fn_800893C0(void **owner, f32 *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spinA;
    f32 spinB;
    void **effect;

    record[1] = kPresetField3COne;
    record[2] = lbl_8029E680;
    record[3] = kPresetField40Zero;
    spinA = -(lbl_8029E688 * MTRandomFloat() - lbl_8029E684);
    spinB = lbl_8029E63C * MTRandomFloat() + lbl_8029E63C;
    record[0x18] = spinA;
    record[0x19] = kPresetField3COne * (spinB - spinA);
    record[0x1A] = lbl_8029E640 * MTRandomFloat();
    record[0x1B] = lbl_8029E644 * (MTRandomFloat() - lbl_8029E648);
    scatter = lbl_8029E688 * MTRandomFloat() + lbl_8029E63C;
    SinCosPoly(&sine, &cosine, lbl_8029E640 * MTRandomFloat());
    record[7] = cosine * scatter + record[7];
    record[8] = record[8] - kFive;
    record[9] = sine * scatter + record[9];
    record[0xA] = lbl_8029E670 * -cosine;
    record[0xB] = kPresetField40Zero;
    record[0xC] = lbl_8029E670 * -sine;
    effect = (void **) *owner;
    fn_80050F5C(*effect, &record[7], &record[0xA]);
    fn_80050F90(*effect, record, kPresetField3COne);
}
#pragma opt_common_subs reset
