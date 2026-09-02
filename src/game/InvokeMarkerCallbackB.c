#include <dolphin/types.h>
#include "game/InvokeMarker.h"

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
