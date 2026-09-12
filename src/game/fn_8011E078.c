#include <dolphin/types.h>

/* Declared with its own real 0x214-byte array size (matching
 * game/PersistentGameState.c's own definition) rather than a plain
 * `extern u32` - a small-scalar-sized extern here would make MWCC treat
 * this reference as small-data eligible, but the real global is far
 * too large for .sbss and the linker hard-fails ("requires that symbol
 * be in a small data section but is in .bss") if it tries. */
extern u8 lbl_8027DBB0[0x214];
extern f32 lbl_8029FCC8;

/**
 * @note Address: 0x8011E078
 * @note Size: 0x5C
 *
 * First-time decompile of a previously fully-unclaimed gap. No caller
 * found yet; real name/role unconfirmed. Computes `(arg0 * lbl_8029FCC8)
 * / lbl_8027DBB0` as a float ratio, truncated to an unsigned int -
 * `lbl_8027DBB0` here is really PersistentGameState's own leading u32
 * field (that global's own real .bss slot is already claimed as a raw
 * 0x214-byte array; a real struct/field-name split is out of this
 * claim's own scope).
 */
u32 fn_8011E078(u32 arg0) {
    return (u32) ((lbl_8029FCC8 * (f32) arg0) / (f32) *(u32 *) lbl_8027DBB0);
}
