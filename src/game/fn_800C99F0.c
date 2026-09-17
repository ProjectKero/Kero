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
static s32 TestPointInTriangle(GroundProbePlaneRecord *r, f32 *proj, u8 *vertexTable) {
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
 * @note Match: 44.13%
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
 * NonMatching (44.13% fuzzy) - real logic/field offsets/struct shape
 * confirmed via full ground-truth disasm cross-check (see
 * game/GroundProbeAsm.h's own GROUND_PROBE_PLANE_DISTANCE comment for the
 * plane-distance dot product, hand-transcribed as inline asm since that
 * exact paired-single shape wasn't reliably reproduced from portable C -
 * both real call sites' own literal scratch registers are reproduced,
 * f29/f13/f28/f12/f11 for the first array's search, f9/f3/f4/f2/f0 for
 * the second's). The 2 arrays' search loops ARE written out as 2 literal
 * copies (an earlier attempt sharing them via a `static` helper called
 * from both compiled to a real out-of-line function - not inlined even
 * under `-inline auto`, shrinking this function to a near-empty 2-call
 * wrapper - reverted). `PsAbs`/`GetVertexPos`/`TestPointInTriangle`
 * remain real out-of-line calls retail doesn't have (retail inlines and
 * physically duplicates this same per-record test at both array-search
 * sites, plus several interleaved stack-roundtrip register reloads this
 * port doesn't reproduce); the point-in-triangle math itself
 * (dominant-axis selection, winding-sign flip via lbl_8029BDE0, all 3
 * edge cross-products and their v0/v1/v2 pairing order) is independently
 * re-derived from full instruction-level disasm cross-check, not
 * guessed. A good next target for byte-tuning: fully inline
 * TestPointInTriangle/PsAbs/GetVertexPos back into each of the 2 loop
 * bodies (matching retail's own physical duplication) before reaching
 * for the permuter.
 */
void *fn_800C99F0(void *ctx, Vec *point, f32 *outDist) {
    u8 *self = (u8 *) ctx;
    f32 best = *outDist;
    void *found = NULL;
    u8 *vertexTable = *(u8 **) (self + 0x2d4);
    u8 *recA = *(u8 **) (self + 0x4c);
    u16 countA = *(u16 *) (self + 0x48);
    u8 *recB = *(u8 **) (self + 0x50);
    u16 countB = *(u16 *) (self + 0x4a);
    s32 i;

    for (i = 0; i < countA; i++, recA += 0x20) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recA;
        f32 dist;

        {
            register void *pRecord = (void *) r;
            register void *pPoint = (void *) point;
            register f32 psDist;
            ASM {
                GROUND_PROBE_PLANE_DISTANCE(pRecord, pPoint, psDist, f29, f13, f28, f12, f11)
            }
            dist = psDist;
        }

        if (PsAbs(best) > PsAbs(dist)) {
            f32 proj[3];

            proj[0] = point->x - dist * r->normal.x;
            proj[1] = point->y - dist * r->normal.y;
            proj[2] = point->z - dist * r->normal.z;

            if (TestPointInTriangle(r, proj, vertexTable)) {
                best = dist;
                *outDist = dist;
                found = (void *) r;
            }
        }
    }

    for (i = 0; i < countB; i++, recB += 0x20) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recB;
        f32 dist;

        {
            register void *pRecord = (void *) r;
            register void *pPoint = (void *) point;
            register f32 psDist;
            ASM {
                GROUND_PROBE_PLANE_DISTANCE(pRecord, pPoint, psDist, f9, f3, f4, f2, f0)
            }
            dist = psDist;
        }

        if (PsAbs(best) > PsAbs(dist)) {
            f32 proj[3];

            proj[0] = point->x - dist * r->normal.x;
            proj[1] = point->y - dist * r->normal.y;
            proj[2] = point->z - dist * r->normal.z;

            if (TestPointInTriangle(r, proj, vertexTable)) {
                best = dist;
                *outDist = dist;
                found = (void *) r;
            }
        }
    }

    return found;
}
