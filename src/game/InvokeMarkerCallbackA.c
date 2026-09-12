#include <dolphin/types.h>
#include "game/InvokeMarker.h"

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A transparent forwarding wrapper: both incoming parameters pass
 * straight through untouched, with a fixed flags8 value of 0x7F added
 * as the 3rd argument to MaybeInvokeMarker (game/InvokeMarker.c) - a
 * debug/marker-visualization call gated behind a runtime flag,
 * disabled by default in this shipped build. `flags16` is a plain s32
 * parameter here (not u16) - retail never re-masks it before
 * forwarding to MaybeInvokeMarker's own s32 parameter.
 */
void MaybeInvokeMarkerCallbackA(s32 flags16, void *pos) {
    MaybeInvokeMarker(flags16, pos, 0x7F);
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Byte-for-byte identical to MaybeInvokeMarkerCallbackA - a real
 * duplicate, not a mistake. Extremely widely used (130+ direct `bl`
 * callers scattered across nearly the entire binary). Forwards to
 * MaybeInvokeMarker, a debug/marker-visualization call gated behind a
 * runtime flag, disabled by default in this shipped build.
 */
void MaybeInvokeMarkerCallbackB(s32 flags16, void *pos) {
    MaybeInvokeMarker(flags16, pos, 0x7F);
}
