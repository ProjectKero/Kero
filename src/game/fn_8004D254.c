#include <dolphin/types.h>

extern u8 lbl_802639C0[0x130];

typedef struct {
    void *ptr;
} PtrElem;

typedef struct {
    f32 f;
} FloatElem;

/**
 * @note Address: 0x8004D254
 * @note Size: 0x2C
 *
 * Appends to a global list at `lbl_802639C0`: writes `value` into a
 * u32 array at +0xE8 and `f` into a parallel f32 array at +0x10C, both
 * indexed by the u16 counter at +0xE6, then increments that counter.
 * True 100% - needed both a struct-array-subscript cast (see
 * kero_indexed_load_store_plateau) to fix a register tie-break AND
 * widening the loop-local `count` to `s32` (despite the field itself
 * being u16) to avoid MWCC re-masking the shift-by-2 as an explicit
 * 16-bit-source rlwinm. Real struct/field names and the counter's
 * real meaning unconfirmed.
 */
void fn_8004D254(void *value, f32 f) {
    s32 count = *(u16 *) (lbl_802639C0 + 0xE6);

    ((PtrElem *) (lbl_802639C0 + 0xE8))[count].ptr = value;
    ((FloatElem *) (lbl_802639C0 + 0x10C))[count].f = f;

    count = *(u16 *) (lbl_802639C0 + 0xE6);
    *(u16 *) (lbl_802639C0 + 0xE6) = count + 1;
}
