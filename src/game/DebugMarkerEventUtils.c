#include <dolphin/types.h>
#include "game/InvokeDebugMarkerWrapper.h"
#include "game/fn_80119718.h"
#include "game/SoundCriticalSection.h"
#include "game/fn_80109248.h"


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

/**
 * @note Address: 0x80119B68
 * @note Size: 0x64
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Address-
 * contiguous sibling of InvokeDebugMarkerWrapper above - same
 * g_debugMarkerEnabled gate (returns -1 if clear) and same fn_80119718
 * forwarding shape (raw flags16 + a 0x80000000-tagged copy, plus a
 * trailing 0 for fn_80119718's own a10), but with a shorter own
 * argument list and no float argument at all - this call site's own
 * disasm has zero float instructions anywhere, so retail genuinely
 * calls fn_80119718 here without ever touching f1/f2 (consistent with
 * fn_80119718 still being an unconfirmed pre-ANSI-K&R-style auto-blob
 * passthrough - the 2 call sites in this same file now genuinely
 * disagree on argument count, not a bug in either). Declared as a
 * function-local extern narrower than the file's own
 * game/fn_80119718.h include (used by InvokeDebugMarkerWrapper above)
 * since a file-scope redeclaration with a different signature is a
 * real MWCC error once both call sites share one TU. Real struct/
 * field/function names unconfirmed; no caller found yet.
 */
s32 fn_80119B68(s32 a0, void *a1, void *a2, s32 a3, u16 flags16, u8 flags8, s32 a7, s32 a8, s32 a9) {
    extern s32 fn_80119718(s32 a0, void *a1, void *a2, s32 a3, u16 flags16, u32 taggedFlags16, u8 flags8, s32 a7, s32 a8, s32 a9, s32 a10);

    if (!g_debugMarkerEnabled) {
        return -1;
    }
    return fn_80119718(a0, a1, a2, a3, flags16, 0x80000000 | flags16, flags8, a7, a8, a9, 0);
}

/**
 * @note Address: 0x80119BCC
 * @note Size: 0xA8
 * @note Match: 100%
 *
 * If g_debugMarkerEnabled is set: enters the sound critical section,
 * and if `node`'s own +0x10 flags word has bit 0x10000 set, unlinks
 * `node` from a doubly-linked list (prev at +0x0, next at +0x4) -
 * updating the shared list-head lbl_8029C6D8 (same global
 * game/ResetDebugMarkerEventState.c resets to 0) when `node` was the
 * head - clears the low 16 bits of +0x10, and forwards `node`'s own
 * +0x3c field to fn_80109248 (a real 1-arg call, NOT a bare
 * `fn_80109248()` - see that function's own header for the correction)
 * unless it's exactly -1. Always exits the critical section before
 * returning. Returns 1 if g_debugMarkerEnabled was set, 0 otherwise.
 * Part of the same debug-marker event-list system as game/DebugMarker.c/
 * GetMarkerStateBit.c. Real struct/field names beyond that are
 * unconfirmed; no caller found yet. TRUE 100% via raw_bytes_match - the
 * +0x3c check needed an unsigned 0xffffffff compare (not a signed
 * `!= -1`) to reproduce retail's addis+cmplwi "compare to -1" idiom
 * (cmplwi's immediate can't encode -1 directly, so MWCC adds 0x10000
 * first and compares the low 16 bits to 0xffff instead - only true when
 * the original value was exactly -1/0xffffffff).
 */
s32 UnlinkDebugMarkerEventNode(void *node) {
    u8 *n = (u8 *) node;

    if (g_debugMarkerEnabled) {
        EnterSoundCriticalSection();
        if (*(s32 *) (n + 0x10) & 0x10000) {
            u8 *prev = *(u8 **) (n + 0x0);
            u8 *next;
            s32 field3C;
            extern void *lbl_8029C6D8;

            if (prev != NULL) {
                *(u8 **) (prev + 0x4) = *(u8 **) (n + 0x4);
            }
            next = *(u8 **) (n + 0x4);
            if (next != NULL) {
                *(u8 **) (next + 0x0) = *(u8 **) (n + 0x0);
            } else {
                lbl_8029C6D8 = *(u8 **) (n + 0x0);
            }
            *(s32 *) (n + 0x10) = (u16) *(s32 *) (n + 0x10);
            field3C = *(s32 *) (n + 0x3c);
            if ((u32) field3C != 0xffffffffU) {
                fn_80109248(field3C);
            }
        }
        ExitSoundCriticalSection();
        return 1;
    }
    return 0;
}
