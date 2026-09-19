#include <dolphin/types.h>
#include "game/fn_800CD290.h"
#include "game/InvokeDebugMarkerWrapper.h"
#include "game/SoundBankState.h"

/* CONFIRMED via direct DOL byte read (.rodata:0x8014CC14, 3 big-endian
 * words): {0, 0, 0} - same all-zero pattern as game/InvokeMarker.c's own
 * sibling lbl_8014CC08 constant. */
extern s32 lbl_8014CC14[3];

/**
 * @note Address: 0x800CD290
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Copies the 3-word constant lbl_8014CC14 onto the stack, copies `vec` onto
 * the stack too with its Y component negated, and forwards both copies -
 * plus `dst` (a caller-owned scratch record, e.g. ActorType13ExtraData's own
 * marker+4 forwarded pointer), literal `0xF`, `arg0`/`flags` truncated to
 * u16/u8, and g_songBankState.fieldC4 - to InvokeDebugMarkerWrapper. `farg0`
 * passes straight through untouched (received in f1, forwarded in f1).
 */
void fn_800CD290(s32 arg0, void *dst, f32 *vec, s32 flags, f32 farg0) {
    f32 adjustedPos[3];
    s32 copy[3];

    copy[0] = lbl_8014CC14[0];
    copy[1] = lbl_8014CC14[1];
    copy[2] = lbl_8014CC14[2];

    adjustedPos[0] = vec[0];
    adjustedPos[1] = -vec[1];
    adjustedPos[2] = vec[2];

    InvokeDebugMarkerWrapper((s32) dst, adjustedPos, copy, 0xF, (u16) arg0,
                              (u8) flags, 0, 0, farg0, g_songBankState.fieldC4);
}
