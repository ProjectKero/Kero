#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/RenderSlotExtraData.h"
#include "game/ShapeRecord.h"
#include "game/SkinShapePrimitive.h"

extern f32 lbl_8029C004[2];    /* {-FLT_MAX, -FLT_MAX}, then {FLT_MAX, FLT_MAX} */
extern Mtx44 lbl_802975C0[64]; /* the posed bone matrices */

/**
 * @note Address: 0x8012BAD4
 * @note Size: 0x2EC
 * @note Match: 100.00% (fuzzy)
 *
 * Skins the vertices of `prim` (position, then a normal as s16 with 14
 * fraction bits; 0x14 bytes each) into the render slot's vertex buffer at
 * its cursor, which it advances: each vertex is the sum of its influences,
 * a bone matrix of lbl_802975C0 applied with a weight, read from the
 * stream after the vertices (and after `uvCount` more words when flag 0x1
 * is set) as a count and then (bone, weight) pairs. `bounds` gets the
 * skinned positions' min and max. Returns where the vertices went.
 * `model` is not read (DrawRenderSlotNode passes the slot's model).
 *
 * The paired-single arithmetic has no C spelling; each loop body is one
 * asm block on the loop's register variables.
 */
ShapeSkinVertex *SkinShapePrimitive(ParsedBlobHeader *model, RenderSlotExtraData *slot, ShapePrimitive *prim, Vec *bounds) {
    register u16 *stream;
    register ShapeSkinVertex *src;
    register ShapeSkinVertex *dst;
    register s32 i;
    register ShapeSkinVertex *start;
    register f32 minXY;
    register f32 minZ;
    register f32 maxXY;
    register f32 maxZ;

    src = (ShapeSkinVertex *) prim->vertices;
    start = slot->vertexCursor;
    slot->vertexCursor = start + prim->vertexCount;
    if (prim->flags & 1) {
        stream = (u16 *) ((u8 *) (src + prim->vertexCount) + prim->uvCount * 4);
    } else {
        stream = (u16 *) (src + prim->vertexCount);
    }
    SetShapeNormalGQR();
    {
        register f32 *seed = lbl_8029C004;

        asm {
            psq_l maxXY, 0(seed), 0, 0
            psq_l minXY, 8(seed), 0, 0
            ps_mr maxZ, maxXY
            ps_mr minZ, minXY
        }
    }
    dst = start;
    for (i = 0; i < prim->vertexCount; dst++, src++, i++) {
        register s32 count = *stream++;
        register s32 j;
        register f32 posXY;
        register f32 posZ;
        register f32 nrmXY;
        register f32 nrmZ;

        asm {
            ps_sub posXY, posXY, posXY
            ps_sub posZ, posZ, posZ
            ps_sub nrmXY, nrmXY, nrmXY
            ps_sub nrmZ, nrmZ, nrmZ
        }
        for (j = 0; j < count; j++) {
            register f32 *m = lbl_802975C0[stream[0]][0];
            register f32 v;
            register f32 n;
            register f32 pXY;
            register f32 pZ;
            register f32 nXY;
            register f32 nZ;
            register f32 m10;
            register f32 m12;
            register f32 m20;
            register f32 m22;

            asm {
                psq_l     nXY, 0(m), 0, 0
                psq_l     nZ, 8(m), 0, 0
                psq_l     m10, 0x10(m), 0, 0
                psq_l     m12, 0x18(m), 0, 0
                psq_l     m20, 0x30(m), 0, 0
                psq_l     m22, 0x38(m), 0, 0
                psq_l     v, 0(src), 0, 0
                psq_l     n, 0xc(src), 0, 6
                ps_madds0 pXY, nXY, v, m20
                ps_madds0 pZ, nZ, v, m22
                psq_l     m20, 0x20(m), 0, 0
                ps_muls0  nXY, nXY, n
                psq_l     m22, 0x28(m), 0, 0
                ps_muls0  nZ, nZ, n
                ps_madds1 pXY, m10, v, pXY
                ps_madds1 pZ, m12, v, pZ
                psq_l     v, 8(src), 1, 0
                ps_madds1 nXY, m10, n, nXY
                ps_madds1 nZ, m12, n, nZ
                psq_l     n, 0x10(src), 1, 6
                ps_madds0 pXY, m20, v, pXY
                ps_madds0 pZ, m22, v, pZ
                ps_madds0 nXY, m20, n, nXY
                ps_madds0 nZ, m22, n, nZ
                psq_l     v, 2(stream), 1, 6
                ps_madds0 posXY, pXY, v, posXY
                ps_madds0 posZ, pZ, v, posZ
                ps_madds0 nrmXY, nXY, v, nrmXY
                ps_madds0 nrmZ, nZ, v, nrmZ
            }
            stream += 2;
        }
        {
            register f32 t0;
            register f32 t1;

            asm {
                psq_st posXY, 0(dst), 0, 0
                psq_st posZ, 8(dst), 1, 0
                psq_st nrmXY, 0xc(dst), 0, 6
                psq_st nrmZ, 0x10(dst), 1, 6
                ps_sub t0, minXY, posXY
                ps_sub t1, minZ, posZ
                ps_sel minXY, t0, posXY, minXY
                ps_sel minZ, t1, posZ, minZ
                ps_sub t0, maxXY, posXY
                ps_sub t1, maxZ, posZ
                ps_sel maxXY, t0, maxXY, posXY
                ps_sel maxZ, t1, maxZ, posZ
            }
        }
    }
    {
        register Vec *out = bounds;

        asm {
            psq_st minXY, 0(out), 0, 0
            psq_st minZ, 8(out), 1, 0
            psq_st maxXY, 0xc(out), 0, 0
            psq_st maxZ, 0x14(out), 1, 0
        }
    }
    return start;
}
