#include <dolphin/types.h>

extern void fn_800CD3C8(u16 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm. Sibling of MaybeInvokeMarkerCallbackC
 * (game/InvokeMarkerCallbackC.c): same fn_800CD3C8(u16, u8, u8) target,
 * but with the fixed/forwarded argument roles swapped - here the middle
 * argument is the fixed 0x7F flags value (matching MaybeInvokeMarkerCallbackA/B's
 * flags8) and the caller's own 2nd argument is forwarded straight through
 * as the 3rd slot instead of being replaced by a constant.
 */
void fn_800CC56C(u16 a, u8 c) {
    fn_800CD3C8(a, 0x7f, c);
}
