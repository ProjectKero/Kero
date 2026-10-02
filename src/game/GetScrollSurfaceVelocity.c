#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetScrollSurfaceVelocity.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/fabsf.h"

extern const f32 lbl_8029D01C;
extern const f32 lbl_8029D028;
extern const f32 lbl_8029D058;

/* One quad of a model's face stream: four corners, each a vertex index and a
 * texture coordinate row index. */
typedef struct ScrollQuad {
    u16 vertex0;
    u16 uv0;
    u16 vertex1;
    u16 uv1;
    u16 vertex2;
    u16 uv2;
    u16 vertex3;
    u16 uv3;
} ScrollQuad;

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)

/* The row of texture coordinates `uv` as a float (1024 = 1.0). */
static inline f32 UvU(s16 *uv) {
    return PS_PAIR_FIRST(PsLoadS16PairGQR6(&uv[0], 10));
}

static inline f32 UvV(s16 *uv) {
    return PS_PAIR_FIRST(PsLoadS16PairGQR6(&uv[1], 10));
}

/* The barycentric coordinates of `p` in the triangle (o, a, b) on the ground
 * plane, `wa` for a and `wb` for b (the one for o is the rest); FALSE when the
 * triangle is degenerate or faces the other way, or `p` is outside it. */
static inline BOOL InsideTriangleXZ(Vec *o, Vec *a, Vec *b, Vec *p, f32 *wa, f32 *wb, f32 *wo) {
    f32 ax = a->x - o->x;
    f32 az = a->z - o->z;
    f32 bx = b->x - o->x;
    f32 bz = b->z - o->z;
    f32 det = az * bx - ax * bz;
    f32 inv;
    f32 px;
    f32 pz;

    if (det < lbl_8029D058) {
        return FALSE;
    }
    inv = lbl_8029D01C / det;
    px = p->x - o->x;
    pz = p->z - o->z;
    *wb = inv * (az * px - ax * pz);
    *wa = inv * (pz * bx - px * bz);
    *wo = lbl_8029D01C - (*wa + *wb);
    if (*wa < lbl_8029D028 || *wa > lbl_8029D01C || *wb < lbl_8029D028 || *wb > lbl_8029D01C || *wo < lbl_8029D028
        || *wo > lbl_8029D01C) {
        return FALSE;
    }
    return TRUE;
}

/* How the position of the corner (pi, ti) changes with the texture coordinate
 * along its two edges to the corners (pj, tj) and (pk, tk): the sum of each
 * edge's position difference over its coordinate difference (an edge whose
 * coordinate does not change adds nothing). */
static inline void CornerTangent(Vec *tangent, Vec *pi, f32 ti, Vec *pj, f32 tj, Vec *pk, f32 tk) {
    Vec edge;
    f32 dt = tj - ti;

    if (fabsf(dt) > lbl_8029D058) {
        f32 inv = lbl_8029D01C / dt;

        SubVec(&edge, pj, pi);
        ScaleVec(tangent, &edge, inv);
    } else {
        tangent->x = lbl_8029D028;
        tangent->y = lbl_8029D028;
        tangent->z = lbl_8029D028;
    }
    dt = tk - ti;
    if (fabsf(dt) > lbl_8029D058) {
        f32 inv = lbl_8029D01C / dt;

        SubVec(&edge, pk, pi);
        ScaleVec(&edge, &edge, inv);
        AddVecInPlace(tangent, &edge);
    }
}

/* The velocity of the surface at a point with weights w0, w1, w2 over the
 * triangle whose corners are (p0, uv0), (p1, uv1) and (p2, uv2): the u
 * tangent there times link->scrollU plus the v tangent times link->scrollV. */
static inline void TriangleScrollVelocity(Vec *out, ActorPairEffectExtraData *link, Vec *p0, s16 *uv0, f32 w0,
                                          Vec *p1, s16 *uv1, f32 w1, Vec *p2, s16 *uv2, f32 w2) {
    Vec uTan0;
    Vec vTan0;
    Vec uTan1;
    Vec vTan1;
    Vec uTan2;
    Vec vTan2;
    Vec sum;

    CornerTangent(&uTan0, p0, UvU(uv0), p1, UvU(uv1), p2, UvU(uv2));
    CornerTangent(&vTan0, p0, UvV(uv0), p1, UvV(uv1), p2, UvV(uv2));
    CornerTangent(&uTan1, p1, UvU(uv1), p0, UvU(uv0), p2, UvU(uv2));
    CornerTangent(&vTan1, p1, UvV(uv1), p0, UvV(uv0), p2, UvV(uv2));
    CornerTangent(&uTan2, p2, UvU(uv2), p0, UvU(uv0), p1, UvU(uv1));
    CornerTangent(&vTan2, p2, UvV(uv2), p0, UvV(uv0), p1, UvV(uv1));
    ScaleVec(out, &uTan0, w0);
    ScaleVec(&sum, &vTan0, w0);
    ScaleAddVec(&sum, &vTan1, w1, &sum);
    ScaleAddVec(out, &uTan1, w1, out);
    ScaleAddVec(out, &uTan2, w2, out);
    ScaleAddVec(&sum, &vTan2, w2, &sum);
    ScaleVec(out, out, link->scrollU);
    ScaleAddVec(out, &sum, link->scrollV, out);
}

#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

/**
 * @note Address: 0x80030A40
 * @note Size: 0xF40
 * @note Match: 61.69% (fuzzy)
 *
 * How fast a texture-scrolling surface carries a point: `link` is the pair
 * link (ACTOR_CODE_18) of a node whose model has a scrolling texture, `quadIndex`
 * the quad of the model's face stream under the point. The model is the
 * render slot `node`'s own plus `link->slotOffset`; its first quad is
 * split into the triangles (0, 1, 3) and (2, 3, 1) and the one `pos` is over
 * (its x and z) picked. At each of that triangle's corners the way position
 * changes with the texture coordinate u and with v is worked out from the
 * two edges there, and weighted by the barycentric coordinates of `pos` these
 * give the surface's tangent for u and for v at `pos`; `out` is the u one
 * times `link->scrollU` plus the v one times `link->scrollV`.
 *
 * NonMatching: written with the PsVec helpers, so the paired-single sequence
 * and the register use differ from retail's (which keeps the six corner
 * tangents on the stack and unrolls the edges).
 */
s32 GetScrollSurfaceVelocity(Actor *node, ActorPairEffectExtraData *link, Vec *pos, s32 quadIndex, Vec *out) {
    Actor *model = g_actorTable[node->renderSlot + link->slotOffset - 1];
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u8 *vertices;
    s16 (*uvs)[2];
    u16 *stream;
    ScrollQuad *quad;
    Vec *p0;
    Vec *p1;
    Vec *p2;
    Vec *p3;
    s16 *uv0;
    s16 *uv1;
    s16 *uv2;
    s16 *uv3;
    f32 w0;
    f32 w1;
    f32 w2;

    if (model == NULL) {
        return 0;
    }
    shape = g_scene->shapeTable->entries[model->shapeIndex].shape;
    prim = &shape->firstPrimitive;
    SetGQR6(PSVEC_GQR_S16(10));
    vertices = (u8 *) prim->vertices;
    uvs = (s16(*)[2]) (vertices + prim->vertexCount * 0x14);
    stream = (u16 *) ((u8 *) uvs + prim->uvCount * 4);
    if (quadIndex >= stream[1]) {
        return 0;
    }
    quad = (ScrollQuad *) ((u8 *) stream + 4 + stream[0] * 0x18 + quadIndex * 0x10);
    p0 = (Vec *) (vertices + quad->vertex0 * 0x14);
    p1 = (Vec *) (vertices + quad->vertex1 * 0x14);
    p2 = (Vec *) (vertices + quad->vertex2 * 0x14);
    p3 = (Vec *) (vertices + quad->vertex3 * 0x14);
    uv0 = uvs[quad->uv0];
    uv1 = uvs[quad->uv1];
    uv2 = uvs[quad->uv2];
    uv3 = uvs[quad->uv3];

    if (InsideTriangleXZ(p0, p1, p3, pos, &w1, &w2, &w0)) {
        TriangleScrollVelocity(out, link, p0, uv0, w0, p1, uv1, w1, p3, uv3, w2);
    } else if (InsideTriangleXZ(p2, p3, p1, pos, &w1, &w2, &w0)) {
        TriangleScrollVelocity(out, link, p2, uv2, w0, p3, uv3, w1, p1, uv1, w2);
    } else {
        return 0;
    }
    return 1;
}
