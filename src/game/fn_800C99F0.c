#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/fn_800C99F0.h"
#include "game/GroundProbeAsm.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029F120; /* 0.0f - dominant-normal-component sign threshold, see game/ClipPolygonAgainstPlane.c's own use of the same constant */
extern const f32 lbl_8029F130; /* small epsilon - edge cross-product sign threshold below */
extern const u8 lbl_8029BDE0[8]; /* per-dominant-axis "other 2 axes" index pairs (2 bytes/axis, indexed by axis*2) */

/* Same in-place ps_abs idiom as game/fn_800C98EC.c's own PsAbs (see that
 * file's own comment) - file-local copy since that one is static. */
static f32 PsAbs(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs x, x
    }
#endif // clang-format on
    return x;
}

/* Real vertex-position lookup: `idx` indexes `vertexTable`'s own
 * 0x24-byte-stride entries; only each entry's leading 3 floats (a
 * position) are read here - the rest of that 0x24-byte entry is
 * unconfirmed/unused by this function. */
static f32 *GetVertexPos(u8 *vertexTable, u8 idx) {
    return (f32 *) (vertexTable + (u32) idx * 0x24);
}

/*
 * Real "is the query point's projection inside this record's triangle"
 * test, confirmed via full ground-truth disasm cross-check: drops the
 * dominant normal axis (largest |component|, ties toward higher index)
 * and does a classic 3-edge 2D cross-product sign test in the other 2
 * axes against `proj` (the query point projected onto the record's own
 * plane, `point - dist*normal`). A sign flip (`lbl_8029BDE0`'s swapped
 * vs. direct axis-pair order, gated on the dominant component's own
 * sign vs. `lbl_8029F120`=0.0f) keeps the cross-product sign convention
 * consistent regardless of the triangle's winding relative to the
 * dropped axis.
 */
static s32 TestPointInTriangle(GroundProbePlaneRecord *r, f32 *proj, u8 *self) {
    u8 *vertexTable;
    f32 nx = r->normal.x, ny = r->normal.y, nz = r->normal.z;
    f32 anx = PsAbs(nx), any = PsAbs(ny), anz = PsAbs(nz);
    s32 axis;
    s32 axisA, axisB;
    f32 *v0, *v1, *v2;

    if (anx > any) {
        axis = (anx <= anz) ? 2 : 0;
    } else {
        axis = (any <= anz) ? 2 : 1;
    }

    if (((f32 *) &r->normal)[axis] > lbl_8029F120) {
        axisA = lbl_8029BDE0[axis * 2 + 0];
        axisB = lbl_8029BDE0[axis * 2 + 1];
    } else {
        axisA = lbl_8029BDE0[axis * 2 + 1];
        axisB = lbl_8029BDE0[axis * 2 + 0];
    }

    vertexTable = *(u8 **) (self + 0x2d4);
    v0 = GetVertexPos(vertexTable, r->vtxIndex[0]);
    v1 = GetVertexPos(vertexTable, r->vtxIndex[1]);
    v2 = GetVertexPos(vertexTable, r->vtxIndex[2]);

    /* edge v2->v0 vs (proj - v2) */
    if ((v0[axisA] - v2[axisA]) * (proj[axisB] - v2[axisB]) -
        (v0[axisB] - v2[axisB]) * (proj[axisA] - v2[axisA]) <= lbl_8029F130) {
        return 0;
    }
    /* edge v0->v1 vs (proj - v0) */
    if ((v1[axisA] - v0[axisA]) * (proj[axisB] - v0[axisB]) -
        (v1[axisB] - v0[axisB]) * (proj[axisA] - v0[axisA]) <= lbl_8029F130) {
        return 0;
    }
    /* edge v1->v2 vs (proj - v1) */
    if ((v2[axisA] - v1[axisA]) * (proj[axisB] - v1[axisB]) -
        (v2[axisB] - v1[axisB]) * (proj[axisA] - v1[axisA]) <= lbl_8029F130) {
        return 0;
    }
    return 1;
}

/**
 * @note Address: 0x800C99F0
 * @note Size: 0x544
 * @note Match: 47.42%
 *
 * Searches `ctx`'s own 2 GroundProbePlaneRecord arrays (see this file's
 * own header) for the plane/triangle whose signed distance to `point` has
 * the smallest magnitude AND whose projection onto that plane actually
 * lands inside the triangle (TestPointInTriangle above) - a real
 * nearest-plane-with-point-in-triangle search, not just nearest-plane.
 * `*outDist` is both the initial threshold to beat (read once, the
 * caller's own running best) and the output (overwritten on a new best).
 * Returns the winning record, or NULL if nothing beat the initial
 * threshold.
 *
 * NonMatching (47.42% fuzzy, up from 44.13% this session) - real
 * logic/field offsets/struct shape confirmed via full ground-truth disasm
 * cross-check (see game/GroundProbeAsm.h's own GROUND_PROBE_PLANE_DISTANCE
 * comment for the plane-distance dot product, hand-transcribed as inline
 * asm since that exact paired-single shape wasn't reliably reproduced from
 * portable C - both real call sites' own literal scratch registers are
 * reproduced, f29/f13/f28/f12/f11 for the first array's search,
 * f9/f3/f4/f2/f0 for the second's). The 2 arrays' search loops ARE written
 * out as 2 literal copies (an earlier attempt sharing them via a `static`
 * helper called from both compiled to a real out-of-line function - not
 * inlined even under `-inline auto`, shrinking this function to a
 * near-empty 2-call wrapper - reverted).
 *
 * CORRECTED FINDING (this session): `PsAbs`/`GetVertexPos`/
 * `TestPointInTriangle` do NOT remain real out-of-line calls in the actual
 * project build - a prior doc-comment claim to that effect was stale/wrong.
 * Verified directly: `python tools/elfutil.py symbols
 * build/GKREB2/src/game/fn_800C99F0.o` still lists them as separate
 * symbols (MWCC keeps the dead out-of-line copy per
 * kero_mwcc_retains_dead_inlined_statics), but a raw disasm of
 * fn_800C99F0's own compiled bytes contains ZERO `bl` instructions -
 * `-inline auto` already fully inlines all 3 helpers at both call sites.
 * Hand-duplicating their C text into the 2 loop bodies is therefore a
 * no-op lever, not the real next step.
 *
 * REAL FIXES LANDED this session (confirmed via retail disasm at
 * 0x800C9A2C-0x800C9A40 and the loop-bottom compare/branch-back blocks):
 * (1) retail computes `|*outDist|` ONCE before the first loop and keeps it
 * live in one register across BOTH loops, only recomputing on a new best -
 * this port now does the same (`absBest` hoisted, recomputed only in the
 * match branch) instead of recomputing `PsAbs(best)` every iteration.
 * (2) retail's loops are bottom-tested (`b`-to-condition, do-while shape,
 * no up-front zero-guard) and RE-READ both the array count
 * (`self+0x48`/`self+0x4a`) and (inside TestPointInTriangle) the vertex
 * table pointer (`self+0x2d4`) fresh from memory every iteration/call
 * rather than hoisting them into locals - this port now mirrors both.
 * Together these moved 44.13% -> 47.42% (raw size 1252 -> 1272 bytes vs
 * retail's real 1348).
 *
 * STILL OPEN / next real lever (NOT a register-tiebreak - a genuine SHAPE
 * difference, not yet implemented): the SECOND array's (`self+0x50`,
 * count `self+0x4a`) real point-in-triangle test is NOT the same 3-edge
 * unrolled shape as the first array's. Ground-truth disasm at
 * 0x800C9CE0-0x800C9EC0 shows it reads a 4TH index byte (record+0x3,
 * currently `unk03` in GroundProbePlaneRecord's header comment) as an
 * additional vertex index, computes a 4th vertex address alongside
 * vtxIndex[0..2], stores all 4 addresses to a local array, then runs a
 * real runtime loop (`mtctr r8,2` / `bdnz`, 2 edges unrolled per physical
 * iteration) testing FOUR edges total before setting the pass/fail result
 * - i.e. the second array's records look like they're tested as
 * QUADRILATERALS, not triangles, while the first array's are a real
 * fully-unrolled 3-edge triangle test (matching this file's existing
 * TestPointInTriangle almost exactly already). This would mean `unk03` is
 * really `vtxIndex[3]`, and the second loop's call site needs its own
 * distinct N=4 point-in-quad inline implementation instead of sharing
 * TestPointInTriangle - not yet implemented, evidenced but unconfirmed by
 * a written C reproduction.
 *
 * Separately, part of the remaining gap (retail's smaller 0xb0 stack frame
 * / f26-f31-only callee-save set vs. this port's 0xf0 frame / f20-f31) is
 * consistent with kero_asm_block_register_reservation_leak: the 2
 * `asm{}` blocks above name 10 total FPRs (f29/f13/f28/f12/f11 +
 * f9/f3/f4/f2/f0), and MWCC reserves ALL named asm-block registers across
 * the WHOLE function (not just within each block), which can force
 * absBest/found and the inlined triangle-test locals into extra
 * callee-saved registers retail's real (non-asm-block) code doesn't need.
 * This may be an inherent cost of the current asm-block porting technique
 * for this function, not something further C-level reordering alone
 * fixes.
 *
 * Permuter attempted this session and found to be currently INVALID for
 * this function, not just unproductive: `tools/permuter_new.py`'s scaffold
 * compiles cleanly, but even the UNMUTATED base candidate (`--debug`,
 * seed 0) diverges from this port's real project build - decomp-permuter's
 * own pycparser-AST-regeneration step (needed for its mutation pipeline)
 * causes `TestPointInTriangle`/`PsAbs` to compile as real out-of-line `bl`
 * calls (base score ~28700, dominated by insertion/deletion penalties from
 * those extra calls), whereas a direct, isolated recompile of the exact
 * same logical source (PERM_IGNORE stripped back to plain asm, same
 * compile.sh flags) reproduces this port's real fully-inlined 1272-byte
 * shape exactly. The regeneration step itself - not the compiler flags,
 * not PERM_IGNORE's mechanics - is the cause; scores from a permuter run
 * here would be measured against a systematically worse phantom baseline
 * and would not transfer back to the real source. Not pursued further;
 * scaffold not left behind (gitignored `tools/permuter_work/` anyway).
 */
void *fn_800C99F0(void *ctx, Vec *point, f32 *outDist) {
    u8 *self = (u8 *) ctx;
    f32 absBest = PsAbs(*outDist);
    void *found = NULL;
    u8 *recA = *(u8 **) (self + 0x4c);
    u8 *recB;
    s32 i;

    i = 0;
    while (i < *(u16 *) (self + 0x48)) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recA;
        f32 dist;
        f32 absDist;

        {
            register void *pRecord = (void *) r;
            register void *pPoint = (void *) point;
            register f32 psDist;
            ASM {
                GROUND_PROBE_PLANE_DISTANCE(pRecord, pPoint, psDist, f29, f13, f28, f12, f11)
            }
            dist = psDist;
        }

        absDist = PsAbs(dist);
        if (absBest > absDist) {
            f32 proj[3];

            proj[0] = point->x - dist * r->normal.x;
            proj[1] = point->y - dist * r->normal.y;
            proj[2] = point->z - dist * r->normal.z;

            if (TestPointInTriangle(r, proj, self)) {
                absBest = PsAbs(dist);
                *outDist = dist;
                found = (void *) r;
            }
        }

        i++;
        recA += 0x20;
    }

    i = 0;
    recB = *(u8 **) (self + 0x50);
    while (i < *(u16 *) (self + 0x4a)) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recB;
        f32 dist;
        f32 absDist;

        {
            register void *pRecord = (void *) r;
            register void *pPoint = (void *) point;
            register f32 psDist;
            ASM {
                GROUND_PROBE_PLANE_DISTANCE(pRecord, pPoint, psDist, f9, f3, f4, f2, f0)
            }
            dist = psDist;
        }

        absDist = PsAbs(dist);
        if (absBest > absDist) {
            f32 proj[3];

            proj[0] = point->x - dist * r->normal.x;
            proj[1] = point->y - dist * r->normal.y;
            proj[2] = point->z - dist * r->normal.z;

            if (TestPointInTriangle(r, proj, self)) {
                absBest = PsAbs(dist);
                *outDist = dist;
                found = (void *) r;
            }
        }

        i++;
        recB += 0x20;
    }

    return found;
}
