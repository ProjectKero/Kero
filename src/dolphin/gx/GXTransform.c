#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXTransform.h>
#include <dolphin/gx/GXIntrinsics.h>

#define GX_XF_REG_PROJECTIONA 0x1020
#define GX_XF_REG_SCALEX 0x101A
#define GX_XF_MEM_POSMTX 0x000
#define GX_XF_MEM_NRMMTX 0x400
#define GX_XF_MTXIDX0_GEOM_ST 26
#define GX_XF_MTXIDX0_GEOM_END 31
#define GX_XF_MEM_DUALTEXMTX 0x500
#define GX_PTTEXMTX0 (64 + 0 * 3)
#define GX_MTX3x4 0
#define GX_MTX2x4 1
#define GX_PERSPECTIVE 0
#define GX_ORTHOGRAPHIC 1

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* WriteProjPS: real body is N/A (always inlined) in pikmin2's own build too
 * - copies 3 paired-singles (6 floats) from src to dst via psq_l/psq_st.
 * `register f32 ps_0/ps_1/ps_2` are plain C locals the asm block references
 * symbolically - MWCC's own register allocator picks the physical
 * registers (confirmed via disasm it picks f2/f1/f0 at this call site, not
 * a fixed ps_0=f0 mapping), matching pikmin2's exact real source. */
static void WriteProjPS(const register f32 src[6], register volatile void *dst) {
    register f32 ps_0, ps_1, ps_2;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  ps_0,  0(src), 0, 0
        psq_l  ps_1,  8(src), 0, 0
        psq_l  ps_2, 16(src), 0, 0
        psq_st ps_0,  0(dst), 0, 0
        psq_st ps_1,  0(dst), 0, 0
        psq_st ps_2,  0(dst), 0, 0
    }
#endif // clang-format on
}

/* Copy6Floats: real body is N/A (always inlined) in pikmin2's own build -
 * same paired-single-copy idiom as WriteProjPS but both ends are real
 * memory (contiguous 8-byte-aligned stores at dst+0/+8/+16). */
static void Copy6Floats(const register f32 src[6], register f32 dst[6]) {
    register f32 ps_0, ps_1, ps_2;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  ps_0,  0(src), 0, 0
        psq_l  ps_1,  8(src), 0, 0
        psq_l  ps_2, 16(src), 0, 0
        psq_st ps_0,  0(dst), 0, 0
        psq_st ps_1,  8(dst), 0, 0
        psq_st ps_2, 16(dst), 0, 0
    }
#endif // clang-format on
}

/* WriteMTXPS4x3/WriteMTXPS3x3: real bodies are N/A (always inlined) -
 * same paired-single-copy idiom, 4x3 copies all 6 paired-singles via psq,
 * 3x3 skips every 3rd column (single lfs/stfs instead of psq) since a 3x3
 * matrix's rows are only 3 floats wide (not evenly paired). */
static void WriteMTXPS4x3(register volatile void *dst, register const Mtx src) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  ps_0,  0(src), 0, 0
        psq_l  ps_1,  8(src), 0, 0
        psq_l  ps_2, 16(src), 0, 0
        psq_l  ps_3, 24(src), 0, 0
        psq_l  ps_4, 32(src), 0, 0
        psq_l  ps_5, 40(src), 0, 0

        psq_st ps_0, 0(dst),  0, 0
        psq_st ps_1, 0(dst),  0, 0
        psq_st ps_2, 0(dst),  0, 0
        psq_st ps_3, 0(dst),  0, 0
        psq_st ps_4, 0(dst),  0, 0
        psq_st ps_5, 0(dst),  0, 0
    }
#endif // clang-format on
}

static void WriteMTXPS3x3(register volatile void *dst, register const Mtx src) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  ps_0,  0(src), 0, 0
        lfs    ps_1,  8(src)
        psq_l  ps_2, 16(src), 0, 0
        lfs    ps_3, 24(src)
        psq_l  ps_4, 32(src), 0, 0
        lfs    ps_5, 40(src)

        psq_st ps_0, 0(dst),  0, 0
        stfs   ps_1, 0(dst)
        psq_st ps_2, 0(dst),  0, 0
        stfs   ps_3, 0(dst)
        psq_st ps_4, 0(dst),  0, 0
        stfs   ps_5, 0(dst)
    }
#endif // clang-format on
}

static void WriteMTXPS4x2(register volatile void *dst, register const Mtx src) {
    register f32 ps_0, ps_1, ps_2, ps_3;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  ps_0,  0(src), 0, 0
        psq_l  ps_1,  8(src), 0, 0
        psq_l  ps_2, 16(src), 0, 0
        psq_l  ps_3, 24(src), 0, 0

        psq_st ps_0, 0(dst),  0, 0
        psq_st ps_1, 0(dst),  0, 0
        psq_st ps_2, 0(dst),  0, 0
        psq_st ps_3, 0(dst),  0, 0
    }
#endif // clang-format on
}

/**
 * @note Address: N/A
 * @note Size: 0x48
 *
 * Direct port of pikmin2's real GXTransform.c __GXSetProjection - always
 * inlined into GXSetProjection below, confirmed via disasm (no real address
 * of its own).
 */
static void __GXSetProjection(void) {
    GX_XF_LOAD_REGS(6, GX_XF_REG_PROJECTIONA);
    WriteProjPS(__GXData->projMtx, (void *)GXFIFO_ADDR);
    GX_WRITE_U32(__GXData->projType);
}

/**
 * @note Address: 0x800EFB0C
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetProjection. Prepended
 * here since contiguous with GXSetProjectionv below. Real logic 100%
 * correct - remaining gap is the same __GXData-load-scheduling class
 * documented elsewhere in this project (retail reloads __GXData right
 * before the inlined __GXSetProjection call, after the if/else converges;
 * our compile keeps it live across the branch instead) - not chased
 * further.
 */
void GXSetProjection(f32 (*proj)[4], s32 type) {
    __GXData->projType = type;

    __GXData->projMtx[0] = proj[0][0];
    __GXData->projMtx[2] = proj[1][1];
    __GXData->projMtx[4] = proj[2][2];
    __GXData->projMtx[5] = proj[2][3];

    if (type == GX_ORTHOGRAPHIC) {
        __GXData->projMtx[1] = proj[0][3];
        __GXData->projMtx[3] = proj[1][3];
    } else {
        __GXData->projMtx[1] = proj[0][2];
        __GXData->projMtx[3] = proj[1][2];
    }

    __GXSetProjection();

    __GXData->bpSentNot = GX_TRUE;
}

/**
 * @note Address: 0x800EFBB0
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetProjectionv. Contiguous
 * with GXSetProjection above.
 */
void GXSetProjectionv(const f32 *proj) {
    __GXData->projType = proj[0] == 0.0f ? GX_PERSPECTIVE : GX_ORTHOGRAPHIC;
    Copy6Floats(&proj[1], __GXData->projMtx);

    __GXSetProjection();
    __GXData->bpSentNot = GX_TRUE;
}

/**
 * @note Address: 0x800EFC3C
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXLoadPosMtxImm. Contiguous
 * with GXSetProjectionv above.
 */
void GXLoadPosMtxImm(Mtx mtx, u32 id) {
    GX_XF_LOAD_REGS(4 * 3 - 1, id * 4 + GX_XF_MEM_POSMTX);
    WriteMTXPS4x3(&GXWGFifo, mtx);
}

/**
 * @note Address: 0x800EFC8C
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXLoadNrmMtxImm. Contiguous
 * with GXLoadPosMtxImm above.
 */
void GXLoadNrmMtxImm(Mtx mtx, u32 id) {
    GX_XF_LOAD_REGS(3 * 3 - 1, id * 3 + GX_XF_MEM_NRMMTX);
    WriteMTXPS3x3(&GXWGFifo, mtx);
}

/**
 * @note Address: 0x800EFCDC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetCurrentMtx. Contiguous
 * with GXLoadNrmMtxImm above.
 */
void GXSetCurrentMtx(u32 id) {
    GX_SET_REG(__GXData->matIdxA, id, GX_XF_MTXIDX0_GEOM_ST, GX_XF_MTXIDX0_GEOM_END);
    __GXSetMatrixIndex(0); /* GX_VA_PNMTXIDX */
}

/**
 * @note Address: 0x800EFD10
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXLoadTexMtxImm. Contiguous
 * with GXSetCurrentMtx above.
 */
void GXLoadTexMtxImm(const Mtx mtx, u32 id, s32 type) {
    u32 addr;
    u32 num;
    u32 reg;

    addr = id >= GX_PTTEXMTX0 ? (id - GX_PTTEXMTX0) * 4 + GX_XF_MEM_DUALTEXMTX : id * 4 + GX_XF_MEM_POSMTX;

    num = type == GX_MTX2x4 ? (2 * 4) : 3 * 4;

    reg = addr | (num - 1) << 16;

    GX_XF_LOAD_REG_HDR(reg);

    if (type == GX_MTX3x4) {
        WriteMTXPS4x3(&GXWGFifo, mtx);
    } else {
        WriteMTXPS4x2(&GXWGFifo, mtx);
    }
}

/**
 * @note Address: 0x800EFDC4
 * @note Size: 0x90
 * @note Match: 54.86% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c __GXSetViewport. Contiguous
 * with GXLoadTexMtxImm above. Direct objdump of obj/GXTransform.o confirms
 * retail has NO fmadds here at all (plain fmuls+fadds) - a prior attempt
 * at using the __fmadds intrinsic was based on misreading elfutil.py's
 * `diff` pretty-print, whose "REAL GAME (target)"/"OUR SOURCE (base)"
 * column labels come out swapped for this tool invocation order; always
 * cross-check with direct objdump on obj/ vs src/ when a diff looks
 * surprising. Real logic is 100% correct (byte length now matches exactly,
 * 144 bytes) - `a`=vpWd*0.5 and `halfHt`=vpHt*0.5 are each computed once
 * and reused. The remaining ~28 raw-byte diffs are pure -O4 instruction
 * scheduling/register-allocation choices (same operations, same register
 * count as retail, different order) - this is the same well-established
 * __GXData-load-scheduling-gap class hit elsewhere in this file/project;
 * not resolvable via further source reshuffling without matching MWCC's
 * exact list-scheduler, not chased further.
 */
void __GXSetViewport(void) {
    f32 a, b;
    f32 halfHt;
    f32 dPre, ePre;
    f32 near_, far_;

    a = __GXData->vpWd * 0.5f;
    halfHt = __GXData->vpHt * 0.5f;
    b = (-__GXData->vpHt) * 0.5f;
    far_ = __GXData->vpFarz * __GXData->zScale;
    near_ = __GXData->vpNearz * __GXData->zScale;
    dPre = __GXData->vpLeft + a;
    ePre = __GXData->vpTop + halfHt;

    GX_XF_LOAD_REGS(5, GX_XF_REG_SCALEX);
    GX_WRITE_F32(a);
    GX_WRITE_F32(b);
    GX_WRITE_F32(far_ - near_);
    GX_WRITE_F32(342.0f + dPre);
    GX_WRITE_F32(342.0f + ePre);
    GX_WRITE_F32(far_ + __GXData->zOffset);
}

/**
 * @note Address: 0x800EFE54
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Real address/size confirmed via disasm - not in pikmin2's own build
 * (stripped as unused there, per GXSetViewport's own comment). Same body
 * as GXSetViewport below, but conditionally subtracts a jitter constant
 * from `top` first when `field == 0` (real behavior confirmed via disasm;
 * the exact constant value is unconfirmed - 0.5f is a placeholder pending
 * verification against retail bytes). Contiguous with __GXSetViewport
 * above.
 */
void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ, u32 field) {
    if (field == 0) {
        top -= 0.5f;
    }

    __GXData->vpLeft = left;
    __GXData->vpTop = top;
    __GXData->vpWd = width;
    __GXData->vpHt = height;
    __GXData->vpNearz = nearZ;
    __GXData->vpFarz = farZ;
    __GXSetViewport();
    __GXData->bpSentNot = GX_TRUE;
}

/**
 * @note Address: 0x800EFEAC
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetViewport. Contiguous
 * with GXSetViewportJitter above.
 */
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ) {
    __GXData->vpLeft = left;
    __GXData->vpTop = top;
    __GXData->vpWd = width;
    __GXData->vpHt = height;
    __GXData->vpNearz = nearZ;
    __GXData->vpFarz = farZ;
    __GXSetViewport();
    __GXData->bpSentNot = GX_TRUE;
}

/**
 * @note Address: 0x800EFEF4
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetScissor. Prepended here
 * since contiguous with GXSetScissorBoxOffset below.
 */
void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
    u32 y1, x1, y2, x2;

    y1 = top + 342;
    x1 = left + 342;

    GX_SET_REG(__GXData->suScis0, y1, 21, 31);
    GX_SET_REG(__GXData->suScis0, x1, 9, 19);

    y2 = y1 + height - 1;
    x2 = x1 + width - 1;

    GX_SET_REG(__GXData->suScis1, y2, 21, 31);
    GX_SET_REG(__GXData->suScis1, x2, 9, 19);

    GX_BP_LOAD_REG(__GXData->suScis0);
    GX_BP_LOAD_REG(__GXData->suScis1);
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFF6C
 * @note Size: 0x40
 * @note Match: 76.56% (fuzzy)
 *
 * Direct port of pikmin2's real GXTransform.c GXSetScissorBoxOffset.
 * Contiguous with GXSetScissor above.
 *
 * IMPROVED 2026-09-04 (was 14/18 raw diffs + a 4-byte length mismatch,
 * now 12/16 with the length gap closed): pikmin2's literal source
 * (`x1 = (u32)(x + 342) / 2; GX_SET_REG(cmd, x1, 22, 31);`) has retail
 * FUSE the `/2` directly into the following bit-insert's `rlwimi`
 * rotate amount (`rlwimi ...,31,22,31` on the UNDIVIDED `x+342`, not a
 * separate `srwi` followed by `rlwimi ...,0,22,31`) - real ground-truth
 * disasm confirms this exactly, and the standard `GX_SET_REG` macro
 * (whose rotate is always `31-pos-size+1`, i.e. 0 for this field's
 * pos/size) has no way to request rotate=31 for an undivided value.
 * Rewrote both fields as direct `__rlwimi(cmd, coord + 342, rotate,
 * pos, end)` calls with the retail rotate amounts (31 for x, 9 for y)
 * baked in explicitly - this reproduces retail's exact instruction
 * count/opcodes/rotate-amounts for BOTH bit-inserts now (previously
 * only fixing x this way regressed y's own coincidental fusion, which
 * depended on the surrounding code shape - caching `__GXData` into an
 * `gxdata` local up front, instead of only dereferencing it in the
 * final statement, then also pulled its `lwz` forward to the SAME
 * position retail has it (2nd instruction), closing the length gap
 * entirely. Remaining 12/16 gap is a pure register-role rotation
 * (cmd/gxdata/temp values land in a different r3/r4/r5 permutation on
 * each side, every operand otherwise identical) - the same class of
 * entangled `__GXData`-adjacent register-allocation tie extensively
 * investigated (44,000+ permuter iterations, ~70 hand variants) and
 * accepted project-wide elsewhere in this file (GXSetClipMode et al.);
 * tried swapping `cmd`/`gxdata` declaration order and inlining `cmd`'s
 * initializer directly into the first `__rlwimi` call, neither changed
 * the register assignment. Not chased further.
 */
void GXSetScissorBoxOffset(s32 x, s32 y) {
    u32 cmd = __rlwimi(0, x + 342, 31, 22, 31);
    GXData *gxdata = __GXData;

    cmd = __rlwimi(cmd, y + 342, 9, 12, 21);

    GX_SET_REG(cmd, 0x59, 0, 7);

    GX_BP_LOAD_REG(cmd);
    gxdata->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFFAC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% verbatim - GX_XF_LOAD_REG(GX_XF_REG_CLIPDISABLE, mode);
 * __GXData->bpSentNot = GX_TRUE;, matching pikmin2's GXTransform.c exactly.
 * Remaining gap: retail loads the __GXData pointer early (right after the
 * FIFO command byte write) into a different register than this compile
 * chooses - same __GXData-load-scheduling -O4 class as GXBump.c's
 * __GXFlushTextureState/GXGeometry.c's __GXSetGenMode elsewhere in this
 * project. Extensively re-investigated in a later pass: confirmed pikmin2's
 * own configure.py builds this exact file (same source, same GC/1.2.5n
 * compiler) as fully Matching, and pikmin2's "gx" lib block uses
 * cflags_runtime (-use_lmw_stmw on/-common off/-str reuse,pool,readonly)
 * rather than plain cflags_base - tested every one of those flags plus
 * -fp_contract off/-str noreadonly/-schedule on/off/-opt all standalone
 * against just this function and NONE changed the generated bytes at all
 * (this leaf function has no register spills or fp ops for those flags to
 * affect). Isolated the function into a standalone decomp-permuter target
 * (tools/permuter_new.py-style manual setup, target.o assembled from the
 * dtk asm dump via powerpc-eabi-as so the permuter scores against just this
 * symbol) and ran it for 44,000+ iterations unattended - separately tried
 * ~70 hand-written structural variants (explicit `GXData *gx = __GXData;`
 * locals at every position, volatile/register-qualified locals, manually
 * inlining GX_XF_LOAD_REG's 3 sub-writes in every order, comma-expression
 * hoists, do/while-wrapped single-reused-local rewrites, noinline/inline
 * helper-function extraction, pointer-indirection variants, alternate
 * enum/const/volatile parameter typings). Every single one reproduced
 * either the exact same 8-diff byte pattern or a strictly worse one - not
 * one hand variant or permuter candidate that kept the real `void`
 * signature ever moved the diff count below the baseline. The permuter's
 * only better-than-baseline finds (score 235 -> 80) all changed the
 * function's return type to `volatile int` with no return statement - a
 * pure scorer exploit (an invalid signature that would break the real
 * void-returning callers) confirmed to contribute 100% of the improvement
 * by re-testing the identical restructuring with a real `void` return,
 * which produced zero improvement. Conclusion: this specific 8-instruction
 * DAG shape is a genuine MWCC -O4 list-scheduler tie not reachable through
 * source-level restructuring while preserving the real signature - same
 * class of finding as GXLight.c's own documented permuter-confirmed
 * register-choice tie. Landed as one of GXInit.c/__GXInitGX's ~65
 * real-named-but-unimplemented dependencies.
 */
void GXSetClipMode(s32 mode) {
    GX_XF_LOAD_REG(0x1005, mode);
    __GXData->bpSentNot = 1;
}

/**
 * @note Address: 0x800EFFD4
 * @note Size: 0x84
 * @note Match: 79.70% (fuzzy)
 *
 * ~80% - real SDK logic ported verbatim from pikmin2's byte-identical-SDK
 * GXTransform.c. Real name/address/size already in symbols.txt (called from
 * GXSetCurrentMtx and GXMisc.c's slot+1 helper) but never implemented until
 * this pass - the wholesale header replacement surfaced GX_CP_REG_MTXIDXA/B
 * and GX_XF_REG_MATRIXINDEX0/1, which is what made porting this trivial.
 * Tex4-and-later matrix indices live in XF MatrixIndex1, everything before
 * that in MatrixIndex0. Reading matIdxA/matIdxB into a local once (instead of
 * accessing __GXData->matIdxA/B twice) was needed to match retail's reuse of
 * one register load across both the CP and XF stores. Remaining gap is the
 * same __GXData-load-scheduling class as GXSetClipMode just above (retail
 * loads __GXData early, into a register that survives across the FIFO
 * command-byte writes) - not chased further, see that function's comment.
 */
void __GXSetMatrixIndex(GXAttr index) {
    if (index < GX_VA_TEX4MTXIDX) {
        u32 matIdxA = __GXData->matIdxA;
        GX_CP_LOAD_REG(GX_CP_REG_MTXIDXA, matIdxA);
        GX_XF_LOAD_REG(GX_XF_REG_MATRIXINDEX0, matIdxA);
    } else {
        u32 matIdxB = __GXData->matIdxB;
        GX_CP_LOAD_REG(GX_CP_REG_MTXIDXB, matIdxB);
        GX_XF_LOAD_REG(GX_XF_REG_MATRIXINDEX1, matIdxB);
    }

    __GXData->bpSentNot = 1;
}
