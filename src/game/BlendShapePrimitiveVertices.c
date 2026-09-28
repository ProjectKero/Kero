#include <dolphin/types.h>
#include "game/BlendShapePrimitiveVertices.h"
#include "game/ShapeRecord.h"

extern f32 lbl_8029C004[4]; /* {-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX}: the empty-bounds seed */

/* A primitive vertex without its optional color: position, then a normal
 * quantized to 1/16384 (GQR6). */
typedef struct BlendVertex {
    Vec pos;
    S16Vec normal;
} BlendVertex;

/**
 * @note Address: 0x8002F2F0
 * @note Size: 0x1B4
 * @note Match: 0.00% (fuzzy)
 *
 * Returns the vertices of `from` blended toward `to` by `t`: `from`'s or
 * `to`'s own vertices at the ends of the range, otherwise `dst` filled
 * with the lerped positions and normals (colors copied from `from`), in
 * which case `from`'s bounds are refitted to the blended positions.
 *
 * NonMatching: retail blends two components at a time in paired singles
 * and keeps the bounds in paired-single registers across the loop (ps_sel
 * folds); this is the plain C equivalent.
 */
void *BlendShapePrimitiveVertices(void *dst, void *from, void *to, f32 t) {
    ShapePrimitive *a = from;
    ShapePrimitive *b = to;
    u8 *out;
    u8 *srcA;
    u8 *srcB;
    s32 stride;
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;
    s32 i;

    if (t <= 0.0f) {
        return a->vertices;
    }
    if (t >= 1.0f) {
        return b->vertices;
    }

    out = dst;
    srcA = (u8 *) a->vertices;
    srcB = (u8 *) b->vertices;
    stride = (a->flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;
    minX = lbl_8029C004[2];
    minY = lbl_8029C004[3];
    minZ = lbl_8029C004[2];
    maxX = lbl_8029C004[0];
    maxY = lbl_8029C004[1];
    maxZ = lbl_8029C004[0];

    for (i = 0; i < a->vertexCount; i++) {
        BlendVertex *va = (BlendVertex *) srcA;
        BlendVertex *vb = (BlendVertex *) srcB;
        BlendVertex *vo = (BlendVertex *) out;
        Vec pos;

        pos.x = va->pos.x + t * (vb->pos.x - va->pos.x);
        pos.y = va->pos.y + t * (vb->pos.y - va->pos.y);
        pos.z = va->pos.z + t * (vb->pos.z - va->pos.z);
        vo->pos = pos;
        vo->normal.x = (s16) (va->normal.x + t * (vb->normal.x - va->normal.x));
        vo->normal.y = (s16) (va->normal.y + t * (vb->normal.y - va->normal.y));
        vo->normal.z = (s16) (va->normal.z + t * (vb->normal.z - va->normal.z));
        if (stride == 0x18) {
            *(u32 *) (out + 0x14) = *(u32 *) (srcA + 0x14);
        }

        if (pos.x <= minX) {
            minX = pos.x;
        }
        if (pos.y <= minY) {
            minY = pos.y;
        }
        if (pos.z <= minZ) {
            minZ = pos.z;
        }
        if (pos.x >= maxX) {
            maxX = pos.x;
        }
        if (pos.y >= maxY) {
            maxY = pos.y;
        }
        if (pos.z >= maxZ) {
            maxZ = pos.z;
        }

        out += stride;
        srcA += stride;
        srcB += stride;
    }

    a->min.x = minX;
    a->min.y = minY;
    a->min.z = minZ;
    a->max.x = maxX;
    a->max.y = maxY;
    a->max.z = maxZ;
    return dst;
}
