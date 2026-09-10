#include <dolphin/types.h>

extern void fn_80012E04(void *a, void *b, void *c, f32 d); /* still undecompiled */
/* fn_8012BF64's real, decompiled signature (game/fn_8012BF64.c) is
 * f32(void *ctx, f32 delta) - this call site's own confirmed True 100%
 * bytes genuinely pass `b1` (a raw pointer, not a float) as arg1 and
 * discard the return value; a real historical prototype mismatch from
 * separate compilation, not a bug - kept local rather than switching to
 * the shared header (which would force an invalid pointer-to-float
 * conversion here anyway). */
extern void fn_8012BF64(void *a, void *b);

/**
 * @note Address: 0x80010690
 * @note Size: 0x54
 *
 * Dispatches on `b`'s own `+0x7A` state byte: state 0 clears `b->0xB8`
 * to 0 then calls the still-undecompiled fn_80012E04(a, b, a+0x38,
 * b->0x9C); state 1 forwards straight to the still-undecompiled
 * fn_8012BF64(a, b); any other state does nothing. Real struct names
 * beyond the confirmed offsets are unconfirmed. True 100%.
 */
void fn_80010690(void *a, void *b) {
    u8 *a1 = (u8 *) a;
    u8 *b1 = (u8 *) b;

    switch (*(u8 *) (b1 + 0x7A)) {
    case 0:
        *(u32 *) (b1 + 0xB8) = 0;
        fn_80012E04(a1, b1, a1 + 0x38, *(f32 *) (b1 + 0x9C));
        break;
    case 1:
        fn_8012BF64(a1, b1);
        break;
    }
}
