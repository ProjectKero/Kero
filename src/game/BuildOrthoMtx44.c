#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/BuildOrthoMtx44.h"

extern const f32 lbl_8029FD80; /* 1.0f */
extern const f32 lbl_8029FD84; /* 2.0f */

/**
 * @note Address: 0x8012CD60
 * @note Size: 0x10C
 * @note Match: 100% (fuzzy)
 *
 * The game's own orthographic projection builder (not SDK code: it shares
 * one constant pool with the neighboring game functions, and no SDK
 * revision's MTXOrtho clears the matrix with memset first). Retail leads with a real
 * memset(m, 0, sizeof(Mtx44)) clear (so the off-diagonal zero fields are
 * never separately stored), then computes each surviving field directly
 * into the register it's stored from - mathematically identical to
 * the SDK formula (confirmed field by field against the disassembly)
 * but computes the z row via `1.0f / (n - f)` instead of
 * `-(1.0f) * (1.0f / (f - n))`, which produces the same value without an
 * explicit negate. Saves t/b/l/r/n/f into f26-f31 (full paired-single
 * stfd+psq_st save/restore, real 0x70-byte frame) across the memset
 * call. Hand-transcribed directly from disasm as raw asm - m2c/plain C
 * could not reproduce the exact paired-single save convention or
 * instruction scheduling. The `lfs fN, lbl_8029FDxx(r0)` loads are real
 * .sdata2-relative accesses; MWCC's asm dialect rejects an explicit
 * `symbol@sda21` operand outright, and writing the true base register
 * (r2) directly instead bakes an already-resolved value that mismatches
 * dtk's reconstructed retail .o (which represents an unlinked SDA21
 * relocation with a literal `r0` placeholder, patched to r2 only at
 * link time) - `r0` is required here to byte-match the .o dtk produces,
 * even though the real linked DOL byte (confirmed directly at
 * 0x8012CDCC) is r2 on both sides once actually linked.
 */
asm void BuildOrthoMtx44(register Mtx44 m, register f32 t, register f32 b,
                     register f32 l, register f32 r, register f32 n,
                     register f32 f) {
    // clang-format off
    nofralloc
    stwu    r1, -0x70(r1)
    mflr    r0
    stw     r0, 0x74(r1)
    stfd    f31, 0x60(r1)
    psq_st  f31, 0x68(r1), 0, 0
    stfd    f30, 0x50(r1)
    psq_st  f30, 0x58(r1), 0, 0
    stfd    f29, 0x40(r1)
    psq_st  f29, 0x48(r1), 0, 0
    stfd    f28, 0x30(r1)
    psq_st  f28, 0x38(r1), 0, 0
    stfd    f27, 0x20(r1)
    psq_st  f27, 0x28(r1), 0, 0
    stfd    f26, 0x10(r1)
    psq_st  f26, 0x18(r1), 0, 0
    stw     r31, 0xc(r1)
    fmr     f30, f5
    mr      r31, r3
    fmr     f31, f6
    li      r4, 0
    fmr     f26, f1
    li      r5, 0x40
    fmr     f27, f2
    fmr     f28, f3
    fmr     f29, f4
    bl      memset
    fsubs   f2, f29, f28
    lfs     f5, lbl_8029FD80(r0)
    fsubs   f1, f26, f27
    lfs     f4, lbl_8029FD84(r0)
    fsubs   f0, f30, f31
    fdivs   f7, f5, f2
    fdivs   f8, f5, f1
    fdivs   f6, f5, f0
    fadds   f1, f29, f28
    fmuls   f2, f4, f7
    fadds   f0, f26, f27
    fneg    f3, f1
    stfs    f2, 0x0(r31)
    fmuls   f2, f4, f8
    fneg    f1, f0
    fmuls   f3, f7, f3
    fmuls   f0, f6, f31
    fmuls   f1, f8, f1
    stfs    f3, 0xc(r31)
    stfs    f2, 0x14(r31)
    stfs    f1, 0x1c(r31)
    stfs    f6, 0x28(r31)
    stfs    f0, 0x2c(r31)
    stfs    f5, 0x3c(r31)
    psq_l   f31, 0x68(r1), 0, 0
    lfd     f31, 0x60(r1)
    psq_l   f30, 0x58(r1), 0, 0
    lfd     f30, 0x50(r1)
    psq_l   f29, 0x48(r1), 0, 0
    lfd     f29, 0x40(r1)
    psq_l   f28, 0x38(r1), 0, 0
    lfd     f28, 0x30(r1)
    psq_l   f27, 0x28(r1), 0, 0
    lfd     f27, 0x20(r1)
    psq_l   f26, 0x18(r1), 0, 0
    lfd     f26, 0x10(r1)
    lwz     r0, 0x74(r1)
    lwz     r31, 0xc(r1)
    mtlr    r0
    addi    r1, r1, 0x70
    blr
    // clang-format on
}
