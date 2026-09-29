#include <dolphin/types.h>
#include "game/EffectPresetConstants.h"
#include "game/InitScatterPreset.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"
#include "game/fn_8008F928.h"
#include "game/fn_8008F95C.h"

extern const f32 lbl_8029E638; /* 0.15f */
extern const f32 lbl_8029E63C; /* 0.2f */
extern const f32 lbl_8029E640; /* 2 pi */
extern const f32 lbl_8029E644; /* 0.4f */
extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E64C; /* 0.8f */

/**
 * @note Address: 0x80088B64
 * @note Size: 0x12C
 * @note Match: 100% (fuzzy)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0xC), a random
 * spin (+0x60 to +0x6C) and a random scatter: a direction at a random angle
 * and distance moves the position fields +0x1C and +0x24, and the same
 * direction scaled by 0.8 becomes the velocity +0x28, +0x30. The owner's
 * effect then adds the record (fn_8008F928 with the position and velocity,
 * fn_8008F95C with scale 1). A second copy of InitScatterPreset, which retail
 * has for another effect's preset table.
 */
void InitScatterPresetCopy(void **owner, f32 *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spin;
    void *effect;

    record[1] = kPresetField3COne;
    record[2] = lbl_8029E638;
    record[3] = kPresetField40Zero;
    spin = lbl_8029E63C * MTRandomFloat();
    MTRandomFloat();
    record[0x18] = spin;
    record[0x19] = kPresetField40Zero;
    record[0x1A] = lbl_8029E640 * MTRandomFloat();
    record[0x1B] = lbl_8029E644 * (MTRandomFloat() - lbl_8029E648);
    scatter = lbl_8029E64C * MTRandomFloat();
    SinCosPoly(&sine, &cosine, lbl_8029E640 * MTRandomFloat());
    record[7] = cosine * scatter + record[7];
    record[9] = sine * scatter + record[9];
    record[0xA] = lbl_8029E64C * cosine;
    record[0xB] = kPresetField40Zero;
    record[0xC] = lbl_8029E64C * sine;
    effect = *owner;
    fn_8008F928(*(void **) effect, &record[7], &record[0xA]);
    fn_8008F95C(*(void **) effect, record, kPresetField3COne);
}
