#include <dolphin/types.h>
#include "game/ClipGeometry.h"

extern f32 lbl_8029F120; /* 0.0f, confirmed via direct DOL byte read @ 0x8029F120 */

/**
 * @note Address: 0x800C9674
 * @note Size: 0x154
 * @note Match: 30.2% (fuzzy)
 *
 * Sutherland-Hodgman polygon clip against a single plane: walks the
 * `count`-vertex input polygon `in` (wrapping from the last vertex back to
 * the first), classifying each vertex by the sign of
 * `dot(vertex.xyz, plane->{nx,ny,nz}) + plane->d` against 0.0f
 * (`lbl_8029F120`). Emits the previous vertex verbatim into `out` whenever
 * it's on the accept side, and emits a lerped intersection vertex
 * (`prev + (cur-prev)*t`, `t = distPrev / (distPrev - distCur)`, applied
 * to all 5 fields) whenever consecutive vertices straddle the plane.
 * Returns the number of vertices written to `out`.
 *
 * Confirmed real caller shape (game/fn_800C91EC.c, still undecompiled at
 * doc-comment-writing time): repeatedly clips a triangle/quad mesh face
 * against a plane list, ping-ponging 2 scratch `ClipVertex` buffers
 * between successive calls - the classic multi-plane Sutherland-Hodgman
 * clip loop, feeding a decal/marker vertex-record output list via
 * AppendIndexedElementArray. This whole unclaimed cluster
 * (0x800C6F68-0x800C97C8, right before game/ClassifyBoxVsPlanes.c) is a
 * box/mesh-vs-planes clip+draw subsystem, NOT related to the neighboring
 * sound-test menu cluster it happens to sit next to in address space -
 * see game/ComputePointPlaneOutcode.c's own doc comment, which already
 * (independently) identified this cluster's top-level orchestrator as
 * fn_800C7AFC, "a large recursive octree walk mixing box test with
 * per-node geometry clipping/rendering".
 *
 * m2c can't decode the paired-single dot-product/lerp math (ps_mul/
 * ps_madd/ps_sum0/ps_madds0) - hand-derived from disasm
 * (build/GKREB2/asm/auto_01_800C6F68_text.s) instead. NonMatching -
 * control flow and every field/global confirmed correct via disasm;
 * exact paired-single register/instruction shape not reproduced (see
 * kero_ps_math_asm_blocks memory class), not chased further.
 */
s32 ClipPolygonAgainstPlane(s32 count, ClipVertex *in, Plane *plane, ClipVertex *out) {
    ClipVertex *prev = &in[count - 1];
    ClipVertex *cur = in;
    f32 distPrev = prev->x * plane->nx + prev->y * plane->ny + prev->z * plane->nz;
    s32 sidePrev = (distPrev + plane->d) >= lbl_8029F120;
    s32 outCount = 0;
    s32 i;

    for (i = 0; i < count; i++, cur++) {
        f32 distCur = cur->x * plane->nx + cur->y * plane->ny + cur->z * plane->nz;
        s32 sideCur = (distCur + plane->d) >= lbl_8029F120;

        if (sidePrev) {
            out[outCount++] = *prev;
        }

        if (sidePrev != sideCur) {
            f32 t = (distPrev + plane->d) / (distPrev - distCur);
            out[outCount].x = prev->x + (cur->x - prev->x) * t;
            out[outCount].y = prev->y + (cur->y - prev->y) * t;
            out[outCount].z = prev->z + (cur->z - prev->z) * t;
            out[outCount].u = prev->u + (cur->u - prev->u) * t;
            out[outCount].v = prev->v + (cur->v - prev->v) * t;
            outCount++;
        }

        distPrev = distCur;
        sidePrev = sideCur;
        prev = cur;
    }

    return outCount;
}
