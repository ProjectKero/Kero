#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. A transparent forwarding wrapper,
 * same shape as MaybeInvokeMarkerCallbackA/B (both parameters pass
 * straight through untouched) but NOT the same target shape - despite
 * living right next to fn_800CD31C (MaybeInvokeMarker's real address),
 * this instead calls fn_800CD3C8 (still auto-blob passthrough, not
 * independently landed), a much simpler function that just masks its
 * 3 arguments to u16/u8/u8 and forwards them plus a fixed 0 to
 * fn_8010A154 - no position/float handling at all, unlike the
 * MaybeInvokeMarker family. `b` is a plain byte value here, not a
 * pointer. 2 direct `bl` callers found (0x8002B58C, 0x80045B48).
 */
extern void fn_800CD3C8(u16 a, u8 b, u8 c);

void MaybeInvokeMarkerCallbackC(u16 a, u8 b) {
    fn_800CD3C8(a, b, 0x40);
}
