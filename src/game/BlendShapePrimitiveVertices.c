#include <dolphin/types.h>
#include "game/BlendShapePrimitiveVertices.h"
#include "game/ShapeRecord.h"
#include "game/SharedConstants.h"

/* {-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX}: the empty-bounds seed. In .sdata
 * so the asm's `la` is retail's `li rN, sym@sda21`. */
#ifdef __MWERKS__
__declspec(section ".sdata")
#endif
extern f32 lbl_8029C004[4];

/* A primitive vertex without its optional color: position, then a normal
 * quantized to 1/16384 (GQR6). */
typedef struct BlendVertex {
    Vec pos;
    S16Vec normal;
} BlendVertex;

/**
 * @note Address: 0x8002F2F0
 * @note Size: 0x1B4
 *
 * Returns the vertices of `from` blended toward `to` by `t`: `from`'s or
 * `to`'s own vertices at the ends of the range, otherwise `dst` filled
 * with the lerped positions and normals (colors copied from `from`), in
 * which case `from`'s bounds are refitted to the blended positions.
 *
 * Hand-written paired-single code: it keeps the bounds in paired-single
 * registers across the loop and folds them with ps_sel, which MWCC for
 * GameCube has no C spelling for. The C below is the portable equivalent.
 */
#ifdef __MWERKS__
asm void *BlendShapePrimitiveVertices(register void *dst, register ShapePrimitive *from,
                                      register ShapePrimitive *to, register f32 t) {
    // clang-format off
    nofralloc
    fmr        f8, f1
    lfs        f0, lbl_8029D010(r0)
    fcmpo      cr0, f8, f0
    cror       eq, lt, eq
    bne        notLow
    addi       r3, r4, 0x30
    blr
notLow:
    lfs        f0, lbl_8029D014(r0)
    fcmpo      cr0, f8, f0
    cror       eq, gt, eq
    bne        blend
    addi       r3, r5, 0x30
    blr
blend:
    la         r6, lbl_8029C004(r0)
    lhz        r0, 0xc(r4)
    psq_l      f2, 0x0(r6), 0, 0
    psq_l      f0, 0x8(r6), 0, 0
    rlwinm.    r0, r0, 0, 30, 30
    ps_mr      f3, f2
    ps_mr      f1, f0
    bne        withColor
    mr         r6, r3
    addi       r7, r4, 0x30
    addi       r8, r5, 0x30
    li         r5, 0
    b          plainTest
plainLoop:
    psq_l      f4, 0x0(r7), 0, 0
    psq_l      f6, 0x0(r8), 0, 0
    psq_l      f5, 0x8(r7), 1, 0
    psq_l      f7, 0x8(r8), 1, 0
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    ps_sub     f4, f0, f6
    psq_st     f6, 0x0(r6), 0, 0
    ps_sub     f5, f1, f7
    psq_st     f7, 0x8(r6), 1, 0
    ps_sel     f0, f4, f6, f0
    ps_sub     f4, f2, f6
    ps_sel     f1, f5, f7, f1
    ps_sub     f5, f3, f7
    ps_sel     f2, f4, f2, f6
    ps_sel     f3, f5, f3, f7
    psq_l      f4, 0xc(r7), 0, 6
    psq_l      f5, 0x10(r7), 1, 6
    psq_l      f6, 0xc(r8), 0, 6
    psq_l      f7, 0x10(r8), 1, 6
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    psq_st     f6, 0xc(r6), 0, 6
    psq_st     f7, 0x10(r6), 1, 6
    addi       r6, r6, 0x14
    addi       r7, r7, 0x14
    addi       r8, r8, 0x14
    addi       r5, r5, 1
plainTest:
    lhz        r0, 0x1c(r4)
    cmpw       r5, r0
    blt        plainLoop
    b          storeBounds
withColor:
    mr         r6, r3
    addi       r7, r4, 0x30
    addi       r8, r5, 0x30
    li         r5, 0
    b          colorTest
colorLoop:
    psq_l      f4, 0x0(r7), 0, 0
    psq_l      f6, 0x0(r8), 0, 0
    psq_l      f5, 0x8(r7), 1, 0
    psq_l      f7, 0x8(r8), 1, 0
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    ps_sub     f4, f0, f6
    psq_st     f6, 0x0(r6), 0, 0
    ps_sub     f5, f1, f7
    psq_st     f7, 0x8(r6), 1, 0
    ps_sel     f0, f4, f6, f0
    ps_sub     f4, f2, f6
    ps_sel     f1, f5, f7, f1
    ps_sub     f5, f3, f7
    ps_sel     f2, f4, f2, f6
    ps_sel     f3, f5, f3, f7
    psq_l      f4, 0xc(r7), 0, 6
    psq_l      f5, 0x10(r7), 1, 6
    psq_l      f6, 0xc(r8), 0, 6
    psq_l      f7, 0x10(r8), 1, 6
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    psq_st     f6, 0xc(r6), 0, 6
    psq_st     f7, 0x10(r6), 1, 6
    addi       r8, r8, 0x18
    addi       r5, r5, 1
    lwz        r0, 0x14(r7)
    addi       r7, r7, 0x18
    stw        r0, 0x14(r6)
    addi       r6, r6, 0x18
colorTest:
    lhz        r0, 0x1c(r4)
    cmpw       r5, r0
    blt        colorLoop
storeBounds:
    psq_st     f0, 0x0(r4), 0, 0
    psq_st     f1, 0x8(r4), 1, 0
    psq_st     f2, 0x10(r4), 0, 0
    psq_st     f3, 0x18(r4), 1, 0
    blr
    // clang-format on
}
#else
void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t) {
    u8 *out;
    u8 *srcA;
    u8 *srcB;
    s32 stride;
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;
    s32 i;

    if (t <= 0.0f) {
        return from->vertices;
    }
    if (t >= 1.0f) {
        return to->vertices;
    }

    out = dst;
    srcA = (u8 *) from->vertices;
    srcB = (u8 *) to->vertices;
    stride = (from->flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;
    minX = lbl_8029C004[2];
    minY = lbl_8029C004[3];
    minZ = lbl_8029C004[2];
    maxX = lbl_8029C004[0];
    maxY = lbl_8029C004[1];
    maxZ = lbl_8029C004[0];

    for (i = 0; i < from->vertexCount; i++) {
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

    from->min.x = minX;
    from->min.y = minY;
    from->min.z = minZ;
    from->max.x = maxX;
    from->max.y = maxY;
    from->max.z = maxZ;
    return dst;
}
#endif
