#include <dolphin/types.h>
#include "game/fn_8004EA90.h"

extern const f32 kOnePointTwo;
extern const f32 kOne2;
extern const f32 kPointTwo2;
extern const f32 kOnePointFive2;
extern const f32 kHalfPi2;

/**
 * @note Address: 0x8004EA90
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Initializes lbl_80263AF0: unk00[0..2] = pi/2, then 1.2/1.0/0.2/1.5 in
 * unk00[3]/unk10/unk14/unk18, the five actor handles, and `f`/`g` as
 * scale/unk30. Called by OpForwardFiveLookupsTwoFloats1 with five
 * g_renderSlotHandleTable entries.
 */
void fn_8004EA90(s32 a, s32 b, s32 c, s32 d, s32 e, f32 f, f32 g) {
    lbl_80263AF0.unk00[3] = kOnePointTwo;
    lbl_80263AF0.unk10 = kOne2;
    lbl_80263AF0.unk14 = kPointTwo2;
    lbl_80263AF0.unk18 = kOnePointFive2;
    lbl_80263AF0.unk00[2] = lbl_80263AF0.unk00[1] = lbl_80263AF0.unk00[0] = kHalfPi2;
    lbl_80263AF0.actors[0] = (Actor *) a;
    lbl_80263AF0.actors[1] = (Actor *) b;
    lbl_80263AF0.actors[2] = (Actor *) c;
    lbl_80263AF0.actors[3] = (Actor *) d;
    lbl_80263AF0.actors[4] = (Actor *) e;
    lbl_80263AF0.scale = f;
    lbl_80263AF0.unk30 = g;
}
