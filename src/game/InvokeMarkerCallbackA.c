#include <dolphin/types.h>

extern void fn_800CD31C(s32 a, void *pos, s32 flags);

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. A transparent forwarding wrapper:
 * both incoming parameters pass straight through untouched (retail
 * never sets up r3/r4 itself), with a fixed flags value of 0x7F added
 * as the 3rd argument to fn_800CD31C (still auto-blob passthrough, not
 * independently landed - takes a byte-ish ctx value, a 3-float
 * position pointer whose Y component gets negated, and this flags
 * byte, then calls fn_80119B10). Byte-for-byte identical to
 * MaybeInvokeMarkerCallbackB (game/InvokeMarkerCallbackB.c) at a
 * different address - a real duplicate, not a mistake. 4 direct `bl`
 * callers found (0x80010AA8, 0x80010B2C, 0x8002B26C, 0x8002B370).
 * Real purpose unconfirmed - flags 0x7F suggests a distinct "kind" of
 * marker/event from MaybeInvokeMarkerCallbackC's 0x40.
 */
void MaybeInvokeMarkerCallbackA(s32 a, void *pos) {
    fn_800CD31C(a, pos, 0x7F);
}
