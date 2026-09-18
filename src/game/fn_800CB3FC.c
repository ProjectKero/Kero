#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/fn_800CB3FC.h"
#include "game/OctreeNode.h"
#include "game/fn_800C99F0.h"
#include "game/ComputeTriangleNormal.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029F120; /* 0.0f - see game/fn_800C99F0.c's own extern comment */
extern const f32 lbl_8029F130; /* 1e-7f epsilon - see game/fn_800C99F0.c's own extern comment */

/* Real vertex-position lookup - identical idiom to game/fn_800C99F0.c's
 * own file-local (static) GetVertexPos; a fresh file-local copy here per
 * that file's own established convention for this project. */
static f32 *GetVertexPos(u8 *vertexTable, u8 idx) {
    return (f32 *) (vertexTable + (u32) idx * 0x24);
}

/* Real fixed-XZ 2D edge cross-product test shared by both loops below -
 * `(pt-a) x (b-a)` in the XZ plane. Confirmed via ground-truth disasm
 * (0x800CB460-0x800CB508 / 0x800CB58C-0x800CB668): every one of this
 * function's 7 total edge tests (3 triangle + 4 quad) is this exact same
 * expression shape, just with different vertex pairs. Kept as a single
 * expression macro (not a boolean-returning helper function) - an
 * earlier attempt using `static s32 TestPointInTriangleXZ(...)`/
 * `TestPointInQuadXZ(...)` helper functions compiled correctly but each
 * inlined call materialized its boolean result into a GPR and branched
 * on THAT instead of branching directly off the underlying `fcmpo`,
 * unlike retail's own flat `bgt <next-record>` per edge - inlining
 * these checks directly as `if (...) continue;` per edge, matching
 * retail's own flattened control flow one-for-one, is what closes that
 * gap. This is genuinely DIFFERENT from game/fn_800C99F0.c's own
 * TestPointInTriangle/TestPointInQuad, despite walking the exact same
 * GroundProbePlaneRecord array shape: it does NOT drop the dominant
 * normal-component axis or apply fn_800C99F0.h's `lbl_8029BDE0`
 * winding-sign-flip table. Every record reaching this test has already
 * been gated to `normal.y > 0` by the caller (a near-upward-facing
 * plane), so the projection is always the fixed X/Z plane - a simpler,
 * purpose-specific test for this vertical leaf-height probe, not the
 * general arbitrary-normal search fn_800C99F0 performs. The prior
 * investigation's hypothesis that this function reuses fn_800C99F0's
 * own TestPointInTriangle/TestPointInQuad helpers verbatim did NOT hold
 * - confirmed via this disasm, not assumed. */
#define XZ_EDGE_OUTSIDE(pt, a, b) \
    (((pt)[0] - (a)[0]) * ((b)[2] - (a)[2]) - ((pt)[2] - (a)[2]) * ((b)[0] - (a)[0]) > lbl_8029F130)

/*
 * Real "plane height at pt's XZ" for the FIRST (triangle) array's own
 * winning record: solves the record's plane equation (normal/d) for Y
 * at (pt.x, pt.z) - `height = pt.y - (d + dot(normal, pt)) / normal.y`.
 * Confirmed via ground-truth disasm (0x800CB51C-0x800CB54C): the dot
 * product itself is the exact same Gekko paired-single idiom as
 * game/GroundProbeAsm.h's own GROUND_PROBE_PLANE_DISTANCE macro, but
 * that shared macro can't be reused verbatim at THIS call site: retail
 * computes `&rec->normal` once (needed anyway for `out->found` below)
 * and reuses that same register as the dot product's own base (offsets
 * 0x0/0x8 from it) instead of literal 0x10/0x18 off `rec` itself, while
 * the `d` field (0x1c) is still read directly off `rec` - a real
 * register-reuse CSE retail performs that the shared macro's
 * single-base-pointer parameterization can't express. Hand-transcribed
 * directly per this project's ps_math_asm_blocks technique (see
 * game/ComputeTriangleNormal.c/game/fn_800C99F0.c for the same
 * convention).
 */
#define GROUND_PROBE_TRI_HEIGHT(normalPtr, rec, point, result) \
    psq_l f4, 0x0(normalPtr), 0, 0 ; \
    psq_l f0, 0x0(point), 0, 0 ; \
    psq_l f3, 0x8(normalPtr), 1, 0 ; \
    ps_mul f4, f4, f0 ; \
    psq_l f2, 0x8(point), 1, 0 ; \
    lfs f1, 0x1c(rec) ; \
    lfs f0, 0x14(rec) ; \
    ps_madd f3, f3, f2, f4 ; \
    lfs f2, 0x4(point) ; \
    ps_sum0 f4, f3, f4, f4 ; \
    fadds f1, f1, f4 ; \
    fdivs f0, f1, f0 ; \
    fsubs result, f2, f0

/*
 * Real "planar height at pt's XZ using an explicit ad-hoc triangle
 * normal" - used only by the SECOND (quad) array's own winning record:
 * since a quad's 4 vertices aren't generally coplanar, retail re-derives
 * the TRUE flat sub-triangle normal via game/ComputeTriangleNormal.c
 * (into local `buf`) rather than trusting the quad record's own stored
 * (averaged) `normal` field, then solves for height the same way as
 * GROUND_PROBE_TRI_HEIGHT above but using `dot(buf, pt - v1)` in place
 * of `d + dot(normal, pt)` - no separate `d` field is available for an
 * ad-hoc triangle, but `v1` itself (the diagonal's shared vertex) IS a
 * point on the plane, which serves the same purpose. Confirmed via
 * ground-truth disasm (0x800CB6A0-0x800CB6F4): the two dot products
 * (`dot(buf,v1)` and `dot(buf,pt)`) are computed SEPARATELY and then
 * subtracted, rather than pre-forming `pt - v1` and dotting once -
 * matching retail's own real register program exactly, including the
 * spurious `1.0*1.0` ps1-lane term shared with GROUND_PROBE_PLANE_DISTANCE's
 * own w=1 paired-load trick (it cancels on subtraction, same as there).
 */
#define GROUND_PROBE_QUAD_HEIGHT(buf, v1, point, result) \
    psq_l f3, 0x0(buf), 0, 0 ; \
    psq_l f0, 0x0(v1), 0, 0 ; \
    psq_l f1, 0x8(buf), 1, 0 ; \
    ps_mul f3, f3, f0 ; \
    psq_l f0, 0x8(v1), 1, 0 ; \
    psq_l f5, 0x0(buf), 0, 0 ; \
    psq_l f2, 0x0(point), 0, 0 ; \
    ps_madd f1, f1, f0, f3 ; \
    psq_l f4, 0x8(buf), 1, 0 ; \
    ps_mul f5, f5, f2 ; \
    psq_l f2, 0x8(point), 1, 0 ; \
    lfs f0, 0x4(buf) ; \
    ps_sum0 f3, f1, f3, f3 ; \
    ps_madd f4, f4, f2, f5 ; \
    lfs f2, 0x4(point) ; \
    fneg f1, f3 ; \
    ps_sum0 f5, f4, f5, f5 ; \
    fadds f1, f1, f5 ; \
    fdivs f0, f1, f0 ; \
    fsubs result, f2, f0

/**
 * @note Address: 0x800CB3FC
 * @note Size: 0x354
 * @note Match: 80.29% (fuzzy)
 *
 * Real leaf point-vs-node test that game/FindNearestOctreeNode.c tail-
 * defers to whenever its own octree walk reaches a leaf `OctreeNode`
 * (`node` here). Walks the SAME 2 `GroundProbePlaneRecord` arrays as
 * game/fn_800C99F0.c (`node+0x4c`/count `node+0x48` as triangles,
 * `node+0x50`/count `node+0x4a` as quads, vertex table at `node+0x2d4`,
 * 0x20-byte record stride - see game/fn_800C99F0.h) - confirmed via
 * disasm to be the literal same struct/offsets, though this is a
 * DIFFERENT, simpler algorithm than fn_800C99F0's own general
 * nearest-arbitrary-plane search:
 *
 * - Each record is first gated on `normal.y > 0.0f` (`lbl_8029F120`) -
 *   only near-upward-facing planes are considered at all, unlike
 *   fn_800C99F0 which handles any orientation via dominant-axis
 *   selection.
 * - The point-in-shape test (XZ_EDGE_OUTSIDE above, inlined per-edge)
 *   always projects onto the FIXED X/Z plane - no dominant-axis
 *   drop, no `lbl_8029BDE0` winding-sign-flip table (both real, load-
 *   bearing parts of fn_800C99F0's own tests) - a deliberately simpler
 *   test since every candidate record is already known to be roughly
 *   horizontal.
 * - On a match, `out->kind` is set from a real `u16` record field at
 *   `+0x4` (now `GroundProbePlaneRecord::kind`, confirmed via this
 *   disasm and added to the shared header), `out->found` is set to
 *   `&rec->normal` (a `Vec*`, NOT the record's own base address -
 *   confirmed via disasm, not assumed), and `out->dist` is set to the
 *   real GROUND HEIGHT at `pt`'s XZ location (not a plane distance
 *   magnitude like fn_800C99F0's own `outDist` - a genuinely different
 *   quantity), computed by solving the plane equation for Y.
 * - The QUAD array's height uses a real ad-hoc re-triangulation
 *   (game/ComputeTriangleNormal.c, `0x80140B4C`) rather than the quad
 *   record's own stored (averaged, non-planar-safe) `normal` field - see
 *   GROUND_PROBE_QUAD_HEIGHT's own comment above. The quad is split
 *   along its `v1`-`v3` diagonal into `(v0,v1,v3)` or `(v1,v2,v3)`,
 *   chosen by a real XZ cross-product sign test
 *   (`(pt-v1) x (v3-v1)` vs 0.0f) - confirmed via disasm at
 *   0x800CB67C-0x800CB694.
 *
 * `0x80140B4C`'s real signature (game/ComputeTriangleNormal.c,
 * `void ComputeTriangleNormal(void *outNormal, void *p0, void *p1, void
 * *p2)`) is confirmed at THIS call site too, not just assumed from its
 * own file: m2c's own per-call-site guess sees only 3 live GPR args
 * (r3=outNormal, r4/r5=2 of the 3 points, set via `mr` right before the
 * `bl`) because the 3rd point (`v3`, always r6) was already sitting in
 * the right register from earlier address computation and never gets a
 * fresh `mr` at this call site - the exact "arg dropped because the
 * register was last written by unrelated-looking earlier code" class of
 * m2c bug this project has hit before.
 *
 * NonMatching, 80.29% fuzzy match (objdiff-cli) - real logic/struct
 * fields/callee confirmed correct via full ground-truth disasm
 * cross-check (0x800CB3FC-0x800CB74C). An earlier attempt using
 * `static s32` boolean-returning helper functions for the point-in-
 * shape tests compiled correctly but scored far worse (~15% raw-byte
 * match): each inlined call materialized its boolean result into a GPR
 * and branched on THAT instead of branching directly off the underlying
 * `fcmpo`, unlike retail's own flat `bgt <next-record>` per edge -
 * switching to the current `XZ_EDGE_OUTSIDE`-macro-based direct
 * `if (...) continue;` per edge (see that macro's own comment) closed
 * almost all of that gap by matching retail's flattened control flow
 * one-for-one. Remaining gap is now purely register/stack-slot
 * numbering, not logic: the 2 GROUND_PROBE_*_HEIGHT asm blocks each
 * hardcode several scratch FPRs (f0-f4, f5 for the quad one) to
 * reproduce retail's exact paired-single register program; per
 * kero_asm_block_register_reservation_leak, MWCC reserves every
 * asm-block-named register across the WHOLE function, not just within
 * each block, which pushes the portable-C point-in-triangle/quad tests'
 * own many live locals (v0-v3, cross-product terms) into different
 * registers than retail's non-asm-block compile would pick - the same
 * known, pre-existing structural cause fn_800C99F0.c's own doc comment
 * already documents for its own 2 `asm{}` blocks. Concretely, this
 * function needs a real callee-saved FPR range of f23-f31 (9 registers)
 * vs retail's own f29-f31 (3), which shifts nearly every stack-relative
 * instruction by a few bytes even where the underlying logic is
 * byte-for-byte identical (raw diff count looks large for the same
 * reason). A permuter run (genetic, ~18 workers) confirmed the same
 * structural cause: decomp-permuter's own pycparser-AST-regeneration of
 * the 2nd (quad) loop's `for` head doesn't preserve the exact combined
 * `i++, rec = ...` update-clause shape, so its own "base score" already
 * reflects a subtly different loop-codegen choice than this file's real
 * compile (a real, reproducible decomp-permuter/MWCC interaction, not a
 * regression here) - not chased further given the size/effort already
 * spent; a future session could still try further register-tiebreak
 * techniques from kero-register-tiebreak on top of this base.
 */
s32 fn_800CB3FC(void *node, void *point, FoundNodeResult *out) {
    u8 *self = (u8 *) node;
    f32 *pt = (f32 *) point;
    u8 *vertexTable;
    GroundProbePlaneRecord *rec;
    s32 i, count;

    count = *(u16 *) (self + 0x48);
    rec = *(GroundProbePlaneRecord **) (self + 0x4c);
    for (i = 0; i < count; i++, rec = (GroundProbePlaneRecord *) ((u8 *) rec + 0x20)) {
        f32 *v0, *v1, *v2;

        if (rec->normal.y <= lbl_8029F120) {
            continue;
        }

        vertexTable = *(u8 **) (self + 0x2d4);
        v0 = GetVertexPos(vertexTable, rec->vtxIndex[0]);
        v1 = GetVertexPos(vertexTable, rec->vtxIndex[1]);
        v2 = GetVertexPos(vertexTable, rec->vtxIndex[2]);

        if (XZ_EDGE_OUTSIDE(pt, v0, v1)) continue;
        if (XZ_EDGE_OUTSIDE(pt, v1, v2)) continue;
        if (XZ_EDGE_OUTSIDE(pt, v2, v0)) continue;

        {
            register void *pNormal = (void *) &rec->normal;
            register void *pRec = (void *) rec;
            register void *pPoint = (void *) pt;
            register f32 height;

            out->kind = rec->kind;
            ASM {
                GROUND_PROBE_TRI_HEIGHT(pNormal, pRec, pPoint, height)
            }
            out->dist = height;
            out->found = (void *) &rec->normal;
            return 1;
        }
    }

    count = *(u16 *) (self + 0x4a);
    rec = *(GroundProbePlaneRecord **) (self + 0x50);
    for (i = 0; i < count; i++, rec = (GroundProbePlaneRecord *) ((u8 *) rec + 0x20)) {
        f32 *v0, *v1, *v2, *v3;

        if (rec->normal.y <= lbl_8029F120) {
            continue;
        }

        vertexTable = *(u8 **) (self + 0x2d4);
        v0 = GetVertexPos(vertexTable, rec->vtxIndex[0]);
        v1 = GetVertexPos(vertexTable, rec->vtxIndex[1]);
        v2 = GetVertexPos(vertexTable, rec->vtxIndex[2]);
        v3 = GetVertexPos(vertexTable, rec->vtxIndex[3]);

        if (XZ_EDGE_OUTSIDE(pt, v0, v1)) continue;
        if (XZ_EDGE_OUTSIDE(pt, v1, v2)) continue;
        if (XZ_EDGE_OUTSIDE(pt, v2, v3)) continue;
        if (XZ_EDGE_OUTSIDE(pt, v3, v0)) continue;

        {
            Vec buf;
            register void *pBuf = (void *) &buf;
            register void *pV1 = (void *) v1;
            register void *pPoint = (void *) pt;
            register f32 height;
            f32 diag;

            diag = (pt[0] - v1[0]) * (v3[2] - v1[2]) - (pt[2] - v1[2]) * (v3[0] - v1[0]);
            if (diag < lbl_8029F120) {
                ComputeTriangleNormal(&buf, v0, v1, v3);
            } else {
                ComputeTriangleNormal(&buf, v1, v2, v3);
            }

            ASM {
                GROUND_PROBE_QUAD_HEIGHT(pBuf, pV1, pPoint, height)
            }
            out->dist = height;
            out->kind = rec->kind;
            out->found = (void *) &rec->normal;
            return 1;
        }
    }

    return 0;
}
