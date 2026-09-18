#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/BuildNodeLocalToWorldMtx.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8012C5C4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Resolves a spatial-tree node's own local-space AABB (`node+0x20/+0x24/
 * +0x28` = max x/y/z, `node+0x2c/+0x30/+0x34` = min x/y/z - same layout
 * game/MergeAabbTreeRecursive.c's own comment documents) into world space and folds
 * it into a running min/max accumulator: builds a rotation/transform
 * matrix from `node` via the still-undecompiled BuildNodeLocalToWorldMtx(mtx, node),
 * builds the node AABB's own 8 corners directly into a local scratch
 * buffer (same combinatoric shape as game/BuildAabbCorners.c, but written
 * inline here rather than calling it - confirmed instruction-for-
 * instruction against the real disasm, not a guess), transforms all 8
 * corners in place via game/TransformPoints.c, then reduces all 8
 * transformed corners' min into `*outMin` and max into `*outMax` (each
 * pre-seeded with the caller's own running accumulator, so this can be
 * called repeatedly across a whole node chain - see game/MergeAabbTreeRecursive.c's
 * own caller loop) via the standard Gekko paired-single `ps_sub`+`ps_sel`
 * min/max idiom, processing the 24 corner floats as 12 overlapping
 * paired reads (odd 3-float-per-corner stride against a 2-wide SIMD
 * width - harmless since min/max reduction is idempotent on a value
 * visited twice). Real Gekko paired-single SIMD (m2c can't decode any of
 * it), hand-transcribed directly from disasm matching this project's
 * existing asm-block idiom.
 *
 * Confirmed 3-arg (node, outMin, outMax) signature and real per-corner
 * math via ground-truth disasm cross-check at every nesting level. Not
 * independently called from any already-landed file - its 3 real callers
 * (game/FindNearestSteppableNodeY.c, game/QueryCollisionTreeRange.c, game/TestCollisionNodeAabbOverlap.c) and its
 * own sibling game/MergeAabbTreeRecursive.c all live in the not-yet-decompiled 3D
 * collision/octree cluster (0x800B2928-0x800B7B4C) this pass doesn't
 * touch - kept under its original `fn_` name here specifically so none
 * of those files need editing (they already declare/call it as
 * `fn_8012C5C4`). Real name/field names beyond the confirmed offsets are
 * unconfirmed.
 *
 * TRUE 100% (2026-09-10, rawdiff-confirmed IDENTICAL): `pCorners`/
 * `loopCount` were register locals initialized at function top, forcing
 * MWCC to keep them live (and callee-saved) across both the
 * BuildNodeLocalToWorldMtx and TransformPoints calls - 5 saved registers
 * (stmw/lmw) instead of retail's 3 (r29/r30/r31, individual stw/lwz).
 * Assigning them at their real first-use point, immediately before the
 * ASM block, matches retail's own lazy `li r0,0x2`/`addi r3,r1,0x50`
 * right before `mtctr` and lets MWCC allocate them as transient
 * registers instead. 45/114 -> 0/111 instruction mismatches, 456 -> 444
 * bytes.
 */
void fn_8012C5C4(void *node, void *outMin, void *outMax) {

    Mtx44 mtx __attribute__((aligned(16)));
    f32 corners[24];
    u8 *n = (u8 *) node;
    register void *pMin = outMin;
    register void *pMax = outMax;
    register void *pCorners;
    register s32 loopCount;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

    BuildNodeLocalToWorldMtx(mtx, node);

    corners[0] = *(f32 *) (n + 0x20);
    corners[1] = *(f32 *) (n + 0x30);
    corners[2] = *(f32 *) (n + 0x34);
    corners[3] = *(f32 *) (n + 0x2c);
    corners[4] = *(f32 *) (n + 0x30);
    corners[5] = *(f32 *) (n + 0x34);
    corners[6] = *(f32 *) (n + 0x2c);
    corners[7] = *(f32 *) (n + 0x30);
    corners[8] = *(f32 *) (n + 0x28);
    corners[9] = *(f32 *) (n + 0x20);
    corners[10] = *(f32 *) (n + 0x30);
    corners[11] = *(f32 *) (n + 0x28);
    corners[12] = *(f32 *) (n + 0x20);
    corners[13] = *(f32 *) (n + 0x24);
    corners[14] = *(f32 *) (n + 0x34);
    corners[15] = *(f32 *) (n + 0x2c);
    corners[16] = *(f32 *) (n + 0x24);
    corners[17] = *(f32 *) (n + 0x34);
    corners[18] = *(f32 *) (n + 0x2c);
    corners[19] = *(f32 *) (n + 0x24);
    corners[20] = *(f32 *) (n + 0x28);
    corners[21] = *(f32 *) (n + 0x20);
    corners[22] = *(f32 *) (n + 0x24);
    corners[23] = *(f32 *) (n + 0x28);

    TransformPoints(mtx, corners, corners, 8);

    pCorners = corners;
    loopCount = 2;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(pMin), 0, 0
        psq_l     ps_1, 8(pMin), 1, 0
        psq_l     ps_2, 0(pMax), 0, 0
        psq_l     ps_3, 8(pMax), 1, 0
        mtctr     loopCount
    loop:
        psq_l     ps_4, 0(pCorners), 0, 0
        psq_l     ps_5, 8(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0xc(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x14(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x18(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x20(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x24(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x2c(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        addi      pCorners, pCorners, 0x30
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sub    ps_6, ps_2, ps_4
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        ps_sel    ps_3, ps_7, ps_3, ps_5
        bdnz      loop
        psq_st    ps_0, 0(pMin), 0, 0
        psq_st    ps_1, 8(pMin), 1, 0
        psq_st    ps_2, 0(pMax), 0, 0
        psq_st    ps_3, 8(pMax), 1, 0
    }
#endif // clang-format on
}
