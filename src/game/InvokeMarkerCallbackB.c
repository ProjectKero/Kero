#include <dolphin/types.h>

extern void fn_800CD31C(s32 a, void *pos, s32 flags);

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 *
 * Byte-for-byte identical to MaybeInvokeMarkerCallbackA
 * (game/InvokeMarkerCallbackA.c) - a real duplicate, not a mistake.
 * Extremely widely used - 130+ direct `bl` callers found, scattered
 * across nearly the entire binary (0x8000A3D8 through 0x80096160) -
 * whatever this is, it's called pervasively.
 */
void MaybeInvokeMarkerCallbackB(s32 a, void *pos) {
    fn_800CD31C(a, pos, 0x7F);
}
