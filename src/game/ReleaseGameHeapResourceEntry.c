#include <dolphin/types.h>
#include "game/GameHeap.h"

extern void fn_8007B960(void);
extern s32 fn_8007C0A4(void *arg0);

/**
 * @note Address: 0x800BED28
 * @note Size: 0x70
 *
 * If `a->0xc`'s own +0x6c byte is less than 6: calls fn_8007B960()
 * unless that byte is exactly 0, then always calls fn_8007C0A4(a->0xc).
 * Frees `a->0x10` via GameHeapFree if set (clearing the field), then
 * clears `a->0x0`. Real struct/field names unconfirmed; no caller
 * found yet.
 *
 * TRUE 100%. The real check order is byte==0 first (skip straight to
 * the fn_8007C0A4 call), THEN a dead `val < 0` test (always false,
 * since the byte is zero-extended into a plain `s32 val` local - no
 * sign extension anywhere), THEN `val >= 6`. The fix was reading the
 * byte through a `u8 *` into an `s32 val` local (a genuine zero-
 * extending widen, not a signed byte read) and writing the range check
 * as a literal `val < 0 || val >= 6` guard-clause `goto` sharing the
 * single `fn_8007C0A4` call site - MWCC keeps the redundant `< 0` check
 * because it doesn't know `val`'s value originated from an unsigned
 * byte. Previous attempts (nested if, byte==0 checked first, u8/s32/s8
 * field types) never combined a zero-extending read with this exact
 * `||`-range-check shape.
 */
void ReleaseGameHeapResourceEntry(void *a) {
    u8 *base = (u8 *) a;
    s32 val = *(u8 *) (*(u8 **) (base + 0xc) + 0x6c);

    if (val != 0) {
        if (val < 0 || val >= 6) {
            goto after;
        }
        fn_8007B960();
    }
    fn_8007C0A4(*(void **) (base + 0xc));
after:
    if (*(void **) (base + 0x10) != NULL) {
        GameHeapFree(*(void **) (base + 0x10));
        *(void **) (base + 0x10) = NULL;
    }
    *(s32 *) (base + 0x0) = 0;
}
