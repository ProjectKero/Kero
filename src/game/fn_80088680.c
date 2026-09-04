#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kPresetField40Zero;
extern const f32 kPresetField48Value32;
extern const f32 kPresetField48Value128;

/**
 * @note Address: 0x80088680
 * @note Size: 0x30
 *
 * Preset-init: sets +0xa=0, +0xc=0x11 (both u16), +0x34=0 (s32),
 * +0x3c/+0x40 to shared constants kPresetField3COne/kPresetField40Zero, and
 * +0x48 to kPresetField48Value32. Byte-identical duplicate of fn_80088B04
 * (game/fn_80088B04.c) - part of a small family of preset-init
 * functions sharing this same shape (see also game/fn_800886B0.c,
 * game/fn_80089840.c). Real struct/field names unconfirmed; no caller
 * found yet.
 *
 * TRUE 100% (was 7/14 raw diffs, same residual on all 6 functions in
 * this family): retail hoists all 3 float loads to registers f2/f1/f0
 * (in that order) interleaved with the integer stores, then does all
 * 3 float stores together at the end. The fix was declaring 3 named
 * float temps (one per constant) in REVERSE order (last-used first:
 * `f32 t2, t1, t0;`) right before assigning them in forward/use order
 * - MWCC's register allocator assigns FPRs in descending order of
 * declaration for this shape, matching retail's f2/f1/f0 exactly.
 * Plain declaration order (t0,t1,t2) instead gave f0/f1/f2 (ascending,
 * only the middle one matching) - a pure register-numbering tie-break,
 * not a scheduling-order one; the earlier "every source ordering
 * tried" note hadn't tried reversed-declaration-order-of-3-named-temps
 * specifically.
 */
void fn_80088680(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField48Value32;
    *(u16 *) (base + 0xc) = 0x11;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}

/**
 * @note Address: 0x800886B0
 * @note Size: 0x30
 *
 * Preset-init, same shape as fn_80088680 above: id=0xd (+0xc),
 * +0x48=kPresetField48Value128. Byte-identical duplicate of fn_80088B34
 * (game/fn_80088B04.c).
 *
 * TRUE 100% (was 7/14 raw diffs) - same reversed-declaration-order
 * fix as fn_80088680 above - see that function's own comment for the
 * full writeup.
 */
void fn_800886B0(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField48Value128;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
