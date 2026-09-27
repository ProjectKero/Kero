#include <dolphin/types.h>
#include "game/PsVec.h"
#include <dolphin/mtx.h>
#include "game/FindLeafGroundHeight.h"
#include "game/OctreeNode.h"
#include "game/fn_800C99F0.h"
#include "game/ComputeTriangleNormal.h"
#include "game/SharedConstants.h"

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
    (((pt)[2] - (a)[2]) * ((b)[0] - (a)[0]) - ((pt)[0] - (a)[0]) * ((b)[2] - (a)[2]) > lbl_8029F130)

/**
 * @note Address: 0x800CB3FC
 * @note Size: 0x354
 * @note Match: 94.13% (fuzzy)
 *
 * Ground height under `point` within a leaf octree `node`: finds the first
 * upward-facing triangle (then quad) of the node whose XZ projection
 * contains the point, and stores its kind, its normal and the height of
 * its plane at the point in `out`. Returns 1 if one was found. A quad's
 * height uses the flat sub-triangle on the point's side of its v1-v3
 * diagonal (ComputeTriangleNormal), not the quad's averaged normal.
 *
 * NonMatching: retail keeps the edge threshold out of a register and
 * reloads it per record; this build hoists it, renumbering the FPRs.
 */
s32 FindLeafGroundHeight(void *node, void *point, FoundNodeResult *out) {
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

        out->kind = rec->kind;
        out->dist = pt[1] - (rec->d + DotVec(&rec->normal, (Vec *) pt)) / rec->normal.y;
        out->found = (void *) &rec->normal;
        return 1;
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
            f32 diag;

            diag = (pt[0] - v1[0]) * (v3[2] - v1[2]) - (pt[2] - v1[2]) * (v3[0] - v1[0]);
            if (diag < lbl_8029F120) {
                ComputeTriangleNormal(&buf, v0, v1, v3);
            } else {
                ComputeTriangleNormal(&buf, v1, v2, v3);
            }

            out->dist = pt[1] - (-DotVec(&buf, (Vec *) v1) + DotVec(&buf, (Vec *) pt)) / buf.y;
            out->kind = rec->kind;
            out->found = (void *) &rec->normal;
            return 1;
        }
    }

    return 0;
}
