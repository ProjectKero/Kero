#include <dolphin/types.h>
#include "game/fn_80119B10.h"

extern u8 g_debugMarkerEnabled;

/* fn_80119718 (0x80119718, size 0x3F8) still full auto-blob passthrough,
 * not independently landed - signature below is derived directly from this
 * function's own ground-truth disasm (register-by-register: r3/r4/r5/r6
 * pass through unchanged; r7 (flags16) ALSO passes through unchanged since
 * this function never overwrites it; the outgoing r8 is a freshly computed
 * value - (flags16 & 0xFFFF) | 0x80000000 - not a passthrough of the
 * incoming r8 (flags8), which instead moves to r9; the incoming r9 (always
 * 0 from this function's own sole caller) moves to r10; the incoming r10
 * (always 0 too) is saved to stack+8; two NEW zero words are written to
 * stack+0xC/+0x10 that have no corresponding parameter on fn_80119B10's own
 * signature; the trailing float is never touched, so it passes through in
 * f1 unchanged) - not independently confirmed against fn_80119718's own
 * body since it isn't decompiled yet. */
extern s32 fn_80119718(s32 a0, void *a1, void *a2, s32 a3, u16 flags16, u32 taggedFlags16, u8 flags8, s32 a7, s32 a8, s32 a9, s32 a10, f32 a11);

/**
 * @note Address: 0x80119B10
 * @note Size: 0x58
 *
 * Thin gate + argument-repacking wrapper: returns -1 immediately unless
 * g_debugMarkerEnabled is set (same flag gating game/DebugMarker.c/
 * game/GetMarkerStateBit.c), otherwise forwards to fn_80119718 with the
 * arguments reshuffled (see that extern's own comment for the exact
 * reshuffle) and 2 extra literal-0 words appended. Sole confirmed caller:
 * game/InvokeMarker.c's MaybeInvokeMarker.
 */
s32 fn_80119B10(s32 a, f32 *pos, s32 *copy, s32 b, u16 flags16, u8 flags8, s32 c, s32 d, f32 e) {
    if (!g_debugMarkerEnabled) {
        return -1;
    }
    return fn_80119718(a, pos, copy, b, flags16, 0x80000000 | flags16, flags8, c, d, 0, 0, e);
}
