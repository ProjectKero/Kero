#include <dolphin/types.h>

extern u8 g_debugMarkerEnabled;

/* Local extern deliberately narrower than include/game/fn_80119718.h's
 * project-wide 12-arg (trailing f32) declaration - this call site's own
 * disasm has zero float instructions anywhere, so retail genuinely
 * calls fn_80119718 here without ever touching f1/f2. fn_80119718 is
 * itself still an unconfirmed auto-blob passthrough (see
 * game/InvokeDebugMarkerWrapper.c's own comment and the fn_80119b10_missing_10th_arg
 * memory) - the two call sites disagreeing on argument count is
 * consistent with the real retail source calling it without a fixed
 * prototype (pre-ANSI K&R style), not a bug in either caller. */
extern s32 fn_80119718(s32 a0, void *a1, void *a2, s32 a3, u16 flags16, u32 taggedFlags16, u8 flags8, s32 a7, s32 a8, s32 a9, s32 a10);

/**
 * @note Address: 0x80119B68
 * @note Size: 0x64
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Address-
 * contiguous sibling of game/InvokeDebugMarkerWrapper.c - same g_debugMarkerEnabled
 * gate (returns -1 if clear) and same fn_80119718 forwarding shape
 * (raw flags16 + a 0x80000000-tagged copy, plus a trailing 0 for
 * fn_80119718's own a10), but with a shorter own argument list and no
 * float argument at all. Real struct/field/function names unconfirmed;
 * no caller found yet.
 */
s32 fn_80119B68(s32 a0, void *a1, void *a2, s32 a3, u16 flags16, u8 flags8, s32 a7, s32 a8, s32 a9) {
    if (!g_debugMarkerEnabled) {
        return -1;
    }
    return fn_80119718(a0, a1, a2, a3, flags16, 0x80000000 | flags16, flags8, a7, a8, a9, 0);
}
