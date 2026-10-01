#include <dolphin/types.h>
#include "game/CopyTexBindingCacheEntry.h"
#include "game/MTRandom.h"
#include "game/fn_800431C0.h"

extern const f32 lbl_8029D33C; /* 0.0f */
extern const f32 lbl_8029D348; /* 255.0f */
extern const f32 lbl_8029D354; /* 1.0f */
extern const f32 lbl_8029D360; /* 0.1f */
extern const f32 lbl_8029D364; /* 3.0f */

/**
 * @note Address: 0x800431C0
 * @note Size: 0xF8
 * @note Match: 96.18% (fuzzy)
 *
 * One step of a flickering texture animation on the record `rec`, whose
 * animation state sits at rec+0x2C: a countdown (+0x14) to the next texture
 * frame, taken from rec+0x40 and reduced by `dt`; when it runs out it is
 * restarted at 0.1 less what it overshot, the next of the 8 texture indices
 * (+0x2C, cursor at +0x3C) is copied in and rec+0x28 is set. A brightness
 * (+0x18) drains by 3 per second while above 0 and restarts at 1.0 with a
 * one in 32 chance per step once it is 0; it scaled to 255 becomes the
 * record's alpha (+0x18). `owner` is not read. Real struct names past the
 * offsets used here are unconfirmed - kept as raw offset casts.
 *
 * NonMatching: register numbering only (the zero constant and the brightness
 * swap f1/f2, the cursor temporaries r0/r3).
 */
void fn_800431C0(void *owner, u8 *rec, f32 dt) {
    u8 *anim = rec + 0x2C;
    f32 duration = *(f32 *) (rec + 0x40);
    u8 next;
    f32 zero;
    f32 brightness;

    if (duration > dt) {
        *(f32 *) (anim + 0x14) = duration - dt;
    } else {
        *(f32 *) (anim + 0x14) = lbl_8029D360 - (dt - duration);
        CopyTexBindingCacheEntry(rec, *(u16 *) (anim + anim[0x10] * 2));
        rec[0x28] = 1;
        next = anim[0x10] + 1;
        anim[0x10] = next;
        if (next >= 8) {
            anim[0x10] = 0;
        }
    }
    zero = lbl_8029D33C;
    brightness = *(f32 *) (anim + 0x18);
    if (zero == brightness) {
        if ((MTRandom() & 0x3FFF) < 0x200) {
            *(f32 *) (anim + 0x18) = lbl_8029D354;
        }
    } else {
        *(f32 *) (anim + 0x18) = brightness - lbl_8029D364 * dt;
        if (*(f32 *) (anim + 0x18) < zero) {
            *(f32 *) (anim + 0x18) = zero;
        }
    }
    *(s32 *) (rec + 0x18) = (s32) (lbl_8029D348 * *(f32 *) (anim + 0x18));
}
