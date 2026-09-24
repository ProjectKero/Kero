#include <dolphin/types.h>
#include <dolphin/mtx.h>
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

/*
 * Real axis-selection + vertex-address setup for the SECOND array's
 * point-in-QUAD test (TestPointInQuad below) - same dominant-axis-drop +
 * `lbl_8029BDE0` winding-sign-flip logic as TestPointInTriangle's own
 * inline preamble, but factored into its own function here (unlike
 * TestPointInTriangle) since TestPointInQuad's own body is already large
 * enough that folding this preamble directly into it pushes the combined
 * function's own out-of-line size past MWCC's `-inline auto` size
 * threshold (confirmed empirically: the combined single-function form and
 * a fully-manual in-place copy directly in fn_800C99F0's 2nd loop body
 * BOTH left a real `bl` or blew the frame/register budget - see
 * fn_800C99F0's own doc comment for the full account of shapes tried).
 * This split (small single-call-site preamble + small single-call-site
 * edge-test function, output params instead of a shared local scope) is
 * the one that reliably gets BOTH pieces fully inlined into fn_800C99F0
 * with zero `bl` instructions, closest of everything tried to retail's
 * real fully-inlined, no-out-of-line-call shape.
 */
static void SetupQuadAxisAndVerts(GroundProbePlaneRecord *r, u8 *self, s32 *axisAOut, s32 *axisBOut, f32 **v0Out, f32 **v1Out, f32 **v2Out, f32 **v3Out) {
    u8 *vertexTable;
    s32 axis;
    s32 axisA, axisB;
    f32 nx = r->normal.x, ny = r->normal.y, nz = r->normal.z;
    f32 anx = PsAbs(nx), any = PsAbs(ny), anz = PsAbs(nz);

    /* Vertex-address computation ordered BEFORE axis-selection here
     * (unlike TestPointInTriangle's own axis-first order) - matches
     * retail's real disasm instruction order at 0x800C9CE0 (the 4
     * mulli/add vertex-address computations are scheduled before the
     * first axis fcmpo) and measurably closes more of the real byte gap. */
    vertexTable = *(u8 **) (self + 0x2d4);
    *v0Out = GetVertexPos(vertexTable, r->vtxIndex[0]);
    *v1Out = GetVertexPos(vertexTable, r->vtxIndex[1]);
    *v2Out = GetVertexPos(vertexTable, r->vtxIndex[2]);
    *v3Out = GetVertexPos(vertexTable, r->vtxIndex[3]);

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
    *axisAOut = axisA;
    *axisBOut = axisB;
}

/*
 * Real "is the query point's projection inside this record's QUAD" test -
 * the second array's own analog of TestPointInTriangle above, confirmed
 * via full ground-truth disasm cross-check at 0x800C9CE0-0x800C9EC0. Same
 * dominant-axis-drop + `lbl_8029BDE0` winding-sign-flip setup as
 * TestPointInTriangle (see SetupQuadAxisAndVerts above), but tests 4 edges
 * (v3->v0, v0->v1, v1->v2, v2->v3) across all 4 of the record's
 * `vtxIndex` entries instead of 3.
 *
 * Retail's own compiled shape for this whole test (setup + 4 edges) is a
 * real runtime `mtctr r8,2`/`bdnz` counted loop (2 edges unrolled per
 * physical iteration), not this fully-unrolled form - a genuine remaining
 * shape gap (not yet closed): a literal `for (k = 0; k < 2; k++)` 2-edges-
 * per-iteration version was tried and compiles correctly, but MWCC fully
 * unrolls a 2-iteration loop at `-O4` regardless (no `mtctr`/`bdnz`
 * emitted, matching this same fully-unrolled shape one instruction
 * ordering worse) - the register-tiebreak playbook's "literal count gets
 * mtctr" rule holds for larger trip counts, not confirmed at count=2.
 */
static s32 TestPointInQuad(f32 *proj, s32 axisA, s32 axisB, f32 *v0, f32 *v1, f32 *v2, f32 *v3) {
    /* edge v3->v0 vs (proj - v3) */
    if ((v0[axisA] - v3[axisA]) * (proj[axisB] - v3[axisB]) -
        (v0[axisB] - v3[axisB]) * (proj[axisA] - v3[axisA]) <= lbl_8029F130) {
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
    /* edge v2->v3 vs (proj - v2) */
    if ((v3[axisA] - v2[axisA]) * (proj[axisB] - v2[axisB]) -
        (v3[axisB] - v2[axisB]) * (proj[axisA] - v2[axisA]) <= lbl_8029F130) {
        return 0;
    }
    return 1;
}

/**
 * @note Address: 0x800C99F0
 * @note Size: 0x544
 * @note Match: 46.04% (fuzzy)
 *
 * Searches `ctx`'s own 2 GroundProbePlaneRecord arrays (see this file's
 * own header) for the plane/triangle-or-quad whose signed distance to
 * `point` has the smallest magnitude AND whose projection onto that plane
 * actually lands inside the shape - a real nearest-plane-with-point-
 * inside-shape search, not just nearest-plane. The FIRST array
 * (`self+0x4c`, count `self+0x48`) is tested as a triangle
 * (TestPointInTriangle, 3 edges, `vtxIndex[0..2]`); the SECOND array
 * (`self+0x50`, count `self+0x4a`) is tested as a QUAD (SetupQuadAxisAndVerts
 * + TestPointInQuad, 4 edges, `vtxIndex[0..3]`) - confirmed this session
 * via fresh ground-truth disasm at 0x800C9CE0-0x800C9EC0 (see below).
 * `*outDist` is both the initial threshold to beat (read once, the
 * caller's own running best) and the output (overwritten on a new best).
 * Returns the winning record, or NULL if nothing beat the initial
 * threshold.
 *
 * NonMatching (46.04% fuzzy). Real logic/field offsets/struct shape
 * confirmed via full ground-truth disasm cross-check (see
 * game/GroundProbeAsm.h's own GROUND_PROBE_PLANE_DISTANCE comment for the
 * plane-distance dot product, hand-transcribed as inline asm since that
 * exact paired-single shape wasn't reliably reproduced from portable C -
 * both real call sites' own literal scratch registers are reproduced,
 * f29/f13/f28/f12/f11 for the first array's search, f9/f3/f4/f2/f0 for the
 * second's).
 *
 * REAL 2ND-ARRAY QUAD ALGORITHM (this session, previously only a
 * disasm-evidenced hypothesis - now independently re-derived and confirmed
 * from a fresh read of 0x800C9CE0-0x800C9EC0): retail reads a 4TH
 * vtxIndex byte (record+0x3, now `GroundProbePlaneRecord::vtxIndex[3]` -
 * was the unconfirmed `unk03`), computes its vertex address exactly like
 * `vtxIndex[0..2]` (identical `idx*0x24 + vertexTable` shape), and tests 4
 * edges total: v3->v0, v0->v1, v1->v2, v2->v3 - i.e. a real 4-vertex
 * point-in-QUAD test, not a 3-edge triangle test. Axis-selection/winding-
 * sign-flip setup is byte-identical in shape to TestPointInTriangle's own
 * (same `lbl_8029BDE0`/`lbl_8029F120` dominant-axis-drop logic). Confirmed
 * this is a genuinely different test from the first array's (not a
 * shared/reused triangle test that happens to ignore a 4th field) - the
 * first array's own real disasm (0x800C99F0's own earlier session) is a
 * pure 3-edge test with no such 4th byte read.
 *
 * Retail's own compiled shape for the whole 2nd-array test (axis-select +
 * vertex-address setup + 4 edges) is a real runtime `mtctr r8,2`/`bdnz`
 * counted loop, 2 edges unrolled per physical iteration - NOT reproduced
 * here (this port's TestPointInQuad is fully unrolled, 4 explicit edge
 * checks). 3 different C shapes were tried for this before landing on the
 * current one:
 * (1) A single `static` helper doing setup+4-edges-via-a-literal-
 * `for(k=0;k<2;k++)` loop (attempting the exact mtctr/bdnz shape): MWCC
 * fully unrolls a 2-iteration loop at `-O4` regardless (no mtctr/bdnz
 * emitted) - the "literal trip count gets mtctr/bdnz" rule from the
 * register-tiebreak playbook holds for larger counts, NOT confirmed at
 * count=2. This form also failed to inline at its own single call site
 * (real `bl`, fn_800C99F0 collapsed to 944 bytes / 0% match) - its
 * ~470-byte out-of-line size crossed MWCC's `-inline auto` size threshold
 * (empirically somewhere between 396 and 440 bytes for THIS function's
 * context, based on side-by-side measurements of same-shape candidates).
 * (2) The same setup+4-edges logic copied directly in-place into
 * fn_800C99F0's own 2nd while-loop body (no helper function at all): also
 * regressed to 0% match - the ~10 simultaneously-live locals (axis/
 * axisA/axisB, 4 vertex addresses, vertexTable, nx/ny/nz/anx/any/anz) blew
 * fn_800C99F0's own frame from 0xf0 to 0x120 bytes, since MWCC can't
 * reuse registers across a block-scoped local added to an already
 * register-starved function (see below).
 * (3) The CURRENT, working shape: axis-selection+vertex-address setup
 * factored into its own small `static` helper (SetupQuadAxisAndVerts,
 * output params) with a single call site, and the 4-edge test kept in its
 * own small `static` helper (TestPointInQuad, taking already-resolved
 * axes/vertices) with a single call site - both small enough individually
 * to clear the inline-size threshold, so BOTH inline fully into
 * fn_800C99F0 with zero `bl` instructions (confirmed via `python
 * tools/elfutil.py symbols` + a raw disasm scan for `bl`). Reached 46.04%,
 * fn_800C99F0's own compiled size 1336 of retail's real 1348 bytes.
 * SetupQuadAxisAndVerts also needed its vertex-address computation ordered
 * BEFORE axis-selection (opposite of TestPointInTriangle's own axis-first
 * order) to match retail's real disasm instruction order at 0x800C9CE0 -
 * measurably closed more of the gap (43.50% -> 46.04%).
 *
 * This is a REAL (small) regression from a prior session's 47.42% fuzzy
 * baseline, which used TestPointInTriangle (the WRONG, 3-edge test) for
 * BOTH arrays - that version silently discarded the real 4th vertex byte
 * entirely for the second array. The higher byte-match was a coincidental
 * structural-similarity artifact of the wrong algorithm, not evidence it
 * was more correct; this session's real logic fix is intentionally kept
 * despite costing ~1.4 fuzzy points, consistent with fixing a genuine
 * SHAPE/logic bug over protecting a percentage from a known-wrong
 * baseline.
 *
 * Both loops' remaining gap is dominated by ONE known, pre-existing,
 * shared cause: retail's real 0xb0 stack frame (f26-f31-only callee-save)
 * vs. this port's 0xf0 frame (f20-f31) - consistent with
 * kero_asm_block_register_reservation_leak: the 2 `asm{}` blocks in this
 * function's own 2 while-loops name 10 total FPRs (f29/f13/f28/f12/f11 +
 * f9/f3/f4/f2/f0), and MWCC reserves ALL named asm-block registers across
 * the WHOLE function (not just within each block), forcing absBest/found
 * and both inlined shape-test locals into extra callee-saved registers
 * retail's real (non-asm-block) code doesn't need. This shifts nearly
 * every stack-relative instruction by a few bytes even where the
 * underlying logic is byte-for-byte identical, which is why the raw diff
 * count looks large (most words differ positionally) despite the real
 * logic being confirmed correct. May be an inherent cost of the current
 * asm-block porting technique for this function, not something further
 * C-level reordering alone fixes.
 *
 * Permuter previously found INVALID for this function (decomp-permuter's
 * own pycparser-AST-regeneration step causes the inlined static helpers to
 * compile as real out-of-line `bl` calls, a systematically worse phantom
 * baseline that doesn't transfer back to the real source) - not re-tried
 * this session given the same structural cause (multiple small `static`
 * single-call-site helpers) is still present.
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
            s32 axisA, axisB;
            f32 *v0, *v1, *v2, *v3;

            proj[0] = point->x - dist * r->normal.x;
            proj[1] = point->y - dist * r->normal.y;
            proj[2] = point->z - dist * r->normal.z;

            SetupQuadAxisAndVerts(r, self, &axisA, &axisB, &v0, &v1, &v2, &v3);

            if (TestPointInQuad(proj, axisA, axisB, v0, v1, v2, v3)) {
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
