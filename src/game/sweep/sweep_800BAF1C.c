/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): full disasm of
 * this cluster's sole confirmed caller, still-undecompiled fn_8006F690
 * (0x8006F690, size 0xDC, calls BOTH this file's fn_800BAF1C AND
 * game/sweep/sweep_800BAF78.c's fn_800BAF78 back to back), reveals a
 * lot of real structure worth recording even though it doesn't pin down
 * a confident name:
 *  - fn_8006F690 conditionally releases (fn_800bb074) then always
 *    reallocates (fn_800bb0f4(arg0,arg1,arg2,arg3), all 4 args
 *    forwarded from fn_8006F690's own params) a "newObj" pointer cached
 *    in a global at -0x7b68(r13).
 *  - Sets newObj's own +0x20 flags |= 0x400.
 *  - Calls fn_800BAF1C(newObj, C, C) - the SAME float constant
 *    (loaded once, fmr'd into the 2nd FP register) passed for BOTH
 *    farg0/farg1 - i.e. offsets 8/0xC get initialized to one shared
 *    default (a scale? both axes starting equal is consistent with a
 *    uniform default scale of 1.0, not confirmed which sdata2 constant
 *    it is).
 *  - Calls fn_800BAF78(newObj, fn_8006F5A4, 0x10, 0) - `fn_8006F5A4` (a
 *    REAL, still-undecompiled FUNCTION, 0x8006F5A4/0xAC bytes) is
 *    passed as a raw pointer and stored verbatim at newObj+0x74 by
 *    fn_800BAF78 - i.e. +0x74 here holds a CALLBACK function pointer,
 *    not a sub-object pointer (this project's +0x74 field is a
 *    generic "task/channel" pointer in many OTHER structs - this is a
 *    DIFFERENT struct reusing the same offset for a different role,
 *    a real, confirmed instance of two unrelated structs sharing an
 *    offset convention, not the same type). Mode flags 0x10 -> +0x6C,
 *    and since bit 2 is clear, +0x70 gets the literal 0, not a
 *    GameHeapAlloc'd buffer (see sweep_800BAF78.c's own comment).
 *  - Directly pokes newObj+0x38 = 0x80FF (a literal constant, likely a
 *    handle/resource ID) and newObj+4/+6 = 192/80 (both already
 *    16-aligned - plausible pixel dimensions for an atlas/render-target,
 *    but set as LITERAL constants here rather than computed via THIS
 *    file's own fn_800BAF34 align-to-16 formula, meaning fn_800BAF34 is
 *    used by some OTHER, not-yet-found caller with non-constant
 *    dimensions) - also pokes newObj+0x1C=0, +0x1D=0xA directly
 *    (matching fn_800BAF28's own [0]/[1] field shape, s16 pair, but
 *    again inlined rather than called through fn_800BAF28 here).
 * Net effect: this specific caller builds what looks like a small
 * render-target/texture-atlas-like object (aligned pixel dimensions,
 * a callback pointer, a default scale pair) but I could not identify
 * the object's real type/name - fn_8006F5A4 (the callback) is small
 * (0xAC bytes) and decompiling it next would very likely reveal the
 * object's true purpose (update vs draw vs something else). Left
 * undecompiled/unnamed for the next investigator; see
 * sweep_800BAF78.c and sweep_800BA768.c for the rest of this same
 * cluster's other functions (800BA768 shares fields +0x10/+0x11 -
 * "cell width/height" - with this file's own fn_800BAF34). */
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

