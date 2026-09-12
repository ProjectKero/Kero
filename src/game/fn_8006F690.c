#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/FreeRecordHeapBuffers.h"

/**
 * @note Address: 0x8006F690
 * @note Size: 0xDC
 * @note Match: 93%
 *
 * NonMatching: 3 real bugs fixed, 1 residual accepted (needs
 * -use_lmw_stmw on to even get this close - see its Object() entry).
 *
 * Fix 1: `&fn_8006F5A4` (a function's address, taken to pass as a
 * callback to fn_800BAF78) was declared `extern M2C_UNK fn_8006F5A4;`
 * (data) by m2c, which made MWCC choose sda21 addressing for it - wrong,
 * since function addresses are always far-addressed. Declaring it with
 * its real function signature and taking its address as a function
 * pointer fixes this to match retail's lis/addi exactly.
 * Fix 2: `fn_800BAF1C(ptr, kFloatHalf, kFloatHalf)` passes the same
 * global float twice; m2c's inline double-reference reloads it, but
 * MWCC's real codegen loads it once (f1) and copies to the 2nd arg
 * register (f2) via `fmr`. Materializing 2 locals (f1 = the load, f2 =
 * f1) reproduces retail's real fmr instruction instead of a 2nd load.
 * Fix 3 (2026-09-10): the cleanup call was still a stale K&R-style
 * `fn_800BB074()` extern, called with ZERO arguments - but that
 * function was already identified and landed elsewhere as
 * `FreeRecordHeapBuffers(void *arg0)` (game/FreeRecordHeapBuffers.c),
 * which takes the pointer being freed. Retail's real disasm keeps the
 * loaded pointer in r3 (shared between the null-check and the call
 * argument); our stale no-arg call forced the null-check into r0
 * instead, a real 2-word diff. Passing the pointer through
 * (`FreeRecordHeapBuffers(M2C_FIELD(temp_r31, void **, 0xC))`) closed
 * it exactly, confirmed via rawdiff (6 -> 4 word diffs).
 *
 * Residual: retail interleaves the ptr-reload for the `|= 0x400` flags
 * update AROUND the float-constant load/copy in a specific order
 * (reload, lfs, reload again, fmr, THEN the flags read/modify/write)
 * that no source statement ordering tried here reproduces exactly -
 * every variant either matches this exactly (this one) or regresses.
 * raw_bytes_match: 4/56 words differ, confined to that one interleaved
 * region; everything before and after is byte-identical.
 */
M2C_UNK fn_800BAF1C(void *, f32, f32);              /* extern */
M2C_UNK fn_800BAF78(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
void *fn_800BB0F4(s32, s32, s32, s32);              /* extern */
s32 fn_8006F5A4(void *, s32);                       /* extern */
extern void *lbl_8029C0D8;
extern const f32 kFloatHalf;

void fn_8006F690(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_r31;
    void *temp_r6;
    f32 f1, f2;

    temp_r31 = lbl_8029C0D8;
    if ((u32) M2C_FIELD(temp_r31, u32 *, 0xC) != 0U) {
        FreeRecordHeapBuffers(M2C_FIELD(temp_r31, void **, 0xC));
        M2C_FIELD(temp_r31, void **, 0xC) = NULL;
    }
    M2C_FIELD(temp_r31, void **, 0xC) = fn_800BB0F4(arg0, arg1, arg2, arg3);
    f1 = kFloatHalf;
    f2 = f1;
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0xC), u16 *, 0x20) =
        (u16) (M2C_FIELD(M2C_FIELD(temp_r31, void **, 0xC), u16 *, 0x20) | 0x400);
    fn_800BAF1C(M2C_FIELD(temp_r31, void **, 0xC), f1, f2);
    fn_800BAF78(M2C_FIELD(temp_r31, void **, 0xC), (M2C_UNK *) fn_8006F5A4, 0x10, 0);
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0xC), s32 *, 0x38) = 0x80FF;
    temp_r6 = M2C_FIELD(temp_r31, void **, 0xC);
    M2C_FIELD(temp_r6, s8 *, 0x1C) = 0;
    M2C_FIELD(temp_r6, s8 *, 0x1D) = 0xA;
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0xC), s16 *, 4) = 0xC0;
    M2C_FIELD(M2C_FIELD(temp_r31, void **, 0xC), s16 *, 6) = 0x50;
}
