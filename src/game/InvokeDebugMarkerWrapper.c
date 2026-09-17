#include <dolphin/types.h>
#include "game/InvokeDebugMarkerWrapper.h"
#include "game/fn_80119718.h"

extern u8 g_debugMarkerEnabled;

/* fn_80119718 (0x80119718, size 0x3F8) still full auto-blob passthrough,
 * not independently landed. Genuinely takes 2 float args (confirmed via its
 * own prologue: `fmr f30,f1` / `fmr f29,f2`, stored to +0x2C/+0x38 of the
 * record it builds) - the first (f1/+0x2C) is a real value threaded all
 * the way from MaybeInvokeMarkerCallbackA/B's own callers (see game/
 * InvokeMarkerCallbackA.c/game/InvokeMarker.c), not dead/uninitialized. */

/**
 * @note Address: 0x80119B10
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Thin gate + argument-repacking wrapper: returns -1 immediately unless
 * g_debugMarkerEnabled is set (same flag gating game/DebugMarker.c/
 * game/GetMarkerStateBit.c), otherwise forwards to fn_80119718 with the
 * arguments reshuffled (r3/r4/r5/r6 unchanged; r7=flags16 unchanged; a
 * freshly computed (flags16 & 0xFFFF) | 0x80000000 tag word; flags8 moved
 * up a slot; 2 extra literal-0 words appended) and both floats passed
 * through unchanged. Sole confirmed caller: game/InvokeMarker.c's
 * MaybeInvokeMarker.
 */
s32 InvokeDebugMarkerWrapper(s32 a, f32 *pos, s32 *copy, s32 b, u16 flags16, u8 flags8, s32 c, s32 d, f32 extraFloat, f32 e) {
    if (!g_debugMarkerEnabled) {
        return -1;
    }
    return fn_80119718(a, pos, copy, b, flags16, 0x80000000 | flags16, flags8, c, d, 0, 0, extraFloat, e);
}
