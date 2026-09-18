#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kPresetField40Zero;
extern const f32 kPresetField48Value512;

/**
 * @note Address: 0x80089840
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Preset-init, same shape as game/fn_80088680.c: id=0xd (+0xc),
 * +0x48=kPresetField48Value512. The 3 float temps `t2, t1, t0` must
 * stay declared in that reverse order to reproduce retail's real
 * register assignment - do not reorder them.
 */
void fn_80089840(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField48Value512;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
