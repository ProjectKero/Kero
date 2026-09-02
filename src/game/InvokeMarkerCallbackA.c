#include <dolphin/types.h>
#include "game/InvokeMarker.h"

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. A transparent forwarding wrapper:
 * both incoming parameters pass straight through untouched (retail
 * never sets up r3/r4 itself), with a fixed flags8 value of 0x7F added
 * as the 3rd argument to MaybeInvokeMarker (game/InvokeMarker.c) - a
 * debug/marker-visualization call gated behind a runtime flag,
 * disabled by default in this shipped build. Byte-for-byte identical
 * to MaybeInvokeMarkerCallbackB (game/InvokeMarkerCallbackB.c) at a
 * different address - a real duplicate, not a mistake. 4 direct `bl`
 * callers found (0x80010AA8, 0x80010B2C, 0x8002B26C, 0x8002B370).
 * Real purpose unconfirmed - flags 0x7F suggests a distinct "kind" of
 * marker/event from MaybeInvokeMarkerCallbackC's 0x40.
 */
void MaybeInvokeMarkerCallbackA(u16 flags16, void *pos) {
    MaybeInvokeMarker(flags16, pos, 0x7F);
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 *
 * Byte-for-byte identical to MaybeInvokeMarkerCallbackA
 * (game/InvokeMarkerCallbackA.c) - a real duplicate, not a mistake.
 * Extremely widely used - 130+ direct `bl` callers found, scattered
 * across nearly the entire binary (0x8000A3D8 through 0x80096160) -
 * whatever this is, it's called pervasively. Forwards to
 * MaybeInvokeMarker (game/InvokeMarker.c), a debug/marker-
 * visualization call gated behind a runtime flag, disabled by default
 * in this shipped build.
 */
void MaybeInvokeMarkerCallbackB(u16 flags16, void *pos) {
    MaybeInvokeMarker(flags16, pos, 0x7F);
}
