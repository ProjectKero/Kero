#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x800BAF1C (4 functions, through 0x800BAFC4)
 * @note Match: 100% (fuzzy)
 *
 * Graduated out of game/sweep/sweep_800BAF1C.c and game/sweep/
 * sweep_800BAF78.c: these 4 setters build up a small callback-driven
 * drawable object ("newObj" below - real struct/type name unconfirmed).
 * Confirmed via full disasm of this cluster's sole traced caller,
 * still-undecompiled fn_8006F690 (0x8006F690, size 0xDC):
 *
 *   fn_8006F690(a,b,c,d):
 *     conditionally releases (fn_800bb074), then always reallocates
 *     (fn_800bb0f4(a,b,c,d)) a "newObj" pointer cached at a persistent
 *     manager singleton's own +0xC field (the manager itself lives at
 *     -0x7b68(r13), a fixed global slot);
 *     newObj->flags(+0x20) |= 0x400;
 *     fn_800BAF1C(newObj, K, K)     // K = one shared f32 sdata2 constant
 *                                   // for BOTH farg0/farg1 - looks like a
 *                                   // default uniform scale of 1.0
 *     fn_800BAF78(newObj, fn_8006F5A4, 0x10, 0)
 *     newObj->0x38 = 0x80FF; newObj->4/6 = 192/80 (both literal, already
 *     16-aligned pixel dimensions); newObj->0x1C/0x1D = 0/0xA (literal,
 *     matches fn_800BAF28's own [0]/[1] shape but inlined here instead of
 *     called through it).
 *
 * fn_800BAF78's arg1 here is fn_8006F5A4 itself - a REAL, still-
 * undecompiled function (0x8006F5A4/0xAC bytes) - stored verbatim into
 * newObj+0x74 and later invoked as a draw callback. Disasm of fn_8006F5A4
 * traces a complete, real draw sequence that pins down what this object
 * actually is: it loads the persistent manager's own +0x88 field as a
 * texture id and calls `BindTextTexture(texId)` (game/
 * MessageTextureCache.c - the project's own real, already-landed message/
 * glyph-texture binder), sets `SetRenderOption(RENDER_OPTION_..=0x18,
 * 1)`, resets tev stage 0 (`MaybeResetTevStage(0)`), configures 2 tev
 * stages (`MaybeSetTevStageParam(0,9,1,1,3,0)` /
 * `MaybeSetTevStageParam(0,0xd,1,1,3,0xe)`), calls
 * `MaybeFlushChannelState()`, then `DrawQuad(&literalTexturedRect, 1)`
 * (game/DrawQuad.h's real 2-arg (TexturedRect*, s16 depth) signature,
 * matched exactly by the call's own register setup) against a hardcoded
 * literal rect at 0x8017C4D8. In short: this specific caller configures
 * newObj as a small on-screen textured quad that draws whatever texture
 * id the manager singleton currently has cached - i.e. a generic
 * "drawable panel/quad with a callback" object being set up here to draw
 * a message/text-cache texture (192x80 px), not a render-target/pixel-
 * buffer allocator as an earlier pass's weaker hypothesis suggested.
 *
 * newObj+0x74 is confirmed to be a CALLBACK function pointer here (a real
 * function's address stored and later called through), not a sub-object
 * pointer - a genuine case of this project's generic "+0x74" offset
 * meaning something different on this struct than the task/channel
 * pointer role it plays on many other structs in this codebase.
 *
 * fn_800BAF34's own +0x10/+0x11 ("cell width/height" multiplier bytes)
 * and the aligned stride it computes into +4/+6 are shared with game/
 * sweep/sweep_800BA768.c's fn_800BA768 (same 2 offsets, same roles) -
 * see that file's own comment; fn_800BA768's callers are a disjoint set
 * from fn_8006F690's, so it's not confirmed to be literally the same
 * struct, just very likely a sibling/cousin type using the same layout
 * convention.
 */
void fn_800BAF1C(f32 *arg0, f32 farg0, f32 farg1) {
    arg0[2] = farg0;

    arg0[3] = farg1;
}

void fn_800BAF28(s16 *arg0, s16 arg1, s16 arg2) {
    arg0[0] = arg1;

    arg0[1] = arg2;
}

void fn_800BAF34(void *arg0, s16 arg1, s16 arg2) {
    M2C_FIELD(arg0, s16 *, 0x18) = arg1;

    M2C_FIELD(arg0, s16 *, 0x1A) = arg2;

    M2C_FIELD(arg0, s16 *, 4) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, s16 *, 0x18)) + 0xF) & 0xFFFFFFF0) + 0x20);

    M2C_FIELD(arg0, s16 *, 6) = (s16) ((((M2C_FIELD(arg0, u8 *, 0x11) * M2C_FIELD(arg0, s16 *, 0x1A)) + 0xF) & 0xFFFFFFF0) + 0x20);
}

void fn_800BAF78(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(s32 *) ((u8 *) arg0 + 0x74) = arg1;
    *(s32 *) ((u8 *) arg0 + 0x6C) = arg2;
    if (arg2 & 2) {
        *(s32 *) ((u8 *) arg0 + 0x70) = (s32) GameHeapAlloc(arg3);
    } else {
        *(s32 *) ((u8 *) arg0 + 0x70) = arg3;
    }
}
