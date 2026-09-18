#include <dolphin/types.h>
#include "game/SwitchAnimChannel.h"

extern const f32 lbl_8029CAE4;
extern const f32 lbl_8029CAD4;

/**
 * @note Address: 0x80022460
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * `obj = a->0x74`. Sets obj->0x7A to 7, obj->0xC4 to lbl_8029CAE4, and
 * updates obj's own flags word (obj+0): clears bits 0x60002227, sets
 * bit 0x10000000 always, bit 0x40000000 only if `arg5` is 0, and bit
 * 0x800 always. If `arg4` isn't -1, calls SwitchAnimChannel(a, arg4)
 * and sets obj->0xA0/0xA4/0xA8 all to lbl_8029CAD4. Real struct/field
 * names beyond the confirmed offsets are unconfirmed.
 */
void SetActorStateAndForward(void *a, s32 arg4, s32 arg5) {
    u8 *obj = *(void **) ((u8 *) a + 0x74);
    u32 flags;

    *(u8 *) (obj + 0x7A) = 7;
    *(f32 *) (obj + 0xC4) = lbl_8029CAE4;

    flags = *(u32 *) (obj + 0) & 0x9FFFDDD8;
    flags |= 0x10000000;
    if (arg5 == 0) {
        flags |= 0x40000000;
    }
    flags |= 0x800;
    *(u32 *) (obj + 0) = flags;

    if (arg4 != -1) {
        f32 v;

        SwitchAnimChannel(a, arg4);
        v = lbl_8029CAD4;
        *(f32 *) (obj + 0xA0) = v;
        *(f32 *) (obj + 0xA4) = v;
        *(f32 *) (obj + 0xA8) = v;
    }
}
