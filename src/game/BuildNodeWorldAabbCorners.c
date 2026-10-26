#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/TransformPoints.h"
#include "game/ModelNodeDraw.h"
#include "game/BuildNodeWorldAabbCorners.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8012C8F4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Produces the 8 world-space corners of `node`'s own local AABB
 * (`extentMin`/`extentMax`) into `out[8]`, always building the node's
 * local-to-world matrix first via BuildNodeLocalToWorldMtx (`scratch`).
 *
 * - If `ACTOR_FLAG_ROTATED` is set: writes the 8 corners out directly (the
 *   same min/max pattern as BuildAabbCorners), then transforms all 8
 *   through `scratch` via TransformPoints.
 * - Otherwise (axis-aligned node): a faster paired-single path that scales
 *   and translates each extent directly (no matrix multiply, since the
 *   basis is identity), giving the same 8 corners the rotated path would.
 *
 * Sole caller: ResolveActorSweepCollision's face branch
 * (`BuildNodeWorldAabbCorners(initOut, self, initScratch)`). `scratch` (the
 * matrix) is otherwise unused by that caller once this returns.
 *
 * Asm: paired-single code.
 */
void BuildNodeWorldAabbCorners(register Vec *out, register Actor *node, void *scratch) {
    BuildNodeLocalToWorldMtx(scratch, node);

    if (node->flags & ACTOR_FLAG_ROTATED) {
        out[0].x = node->extentMin.x;
        out[0].y = node->extentMax.y;
        out[0].z = node->extentMax.z;
        out[1].x = node->extentMax.x;
        out[1].y = node->extentMax.y;
        out[1].z = node->extentMax.z;
        out[2].x = node->extentMax.x;
        out[2].y = node->extentMax.y;
        out[2].z = node->extentMin.z;
        out[3].x = node->extentMin.x;
        out[3].y = node->extentMax.y;
        out[3].z = node->extentMin.z;
        out[4].x = node->extentMin.x;
        out[4].y = node->extentMin.y;
        out[4].z = node->extentMax.z;
        out[5].x = node->extentMax.x;
        out[5].y = node->extentMin.y;
        out[5].z = node->extentMax.z;
        out[6].x = node->extentMax.x;
        out[6].y = node->extentMin.y;
        out[6].z = node->extentMin.z;
        out[7].x = node->extentMin.x;
        out[7].y = node->extentMin.y;
        out[7].z = node->extentMin.z;

        TransformPoints(scratch, out, out, 8);
        return;
    }

    {
        register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;
#ifndef __MWERKS__
        Vec lo;
        Vec hi;
#endif

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_2, 0x20(node), 0, 0
            psq_l    ps_3, 0x28(node), 1, 0
            psq_l    ps_4, 0x2c(node), 0, 0
            psq_l    ps_5, 0x34(node), 1, 0
        }
#else // clang-format on
        lo = node->extentMin;
        hi = node->extentMax;
#endif

        if (node->flags & ACTOR_FLAG_SCALED) {
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_0, 0x68(node), 0, 0
                psq_l    ps_1, 0x70(node), 1, 0
                ps_mul   ps_2, ps_2, ps_0
                ps_mul   ps_3, ps_3, ps_1
                ps_mul   ps_4, ps_4, ps_0
                ps_mul   ps_5, ps_5, ps_1
            }
#else // clang-format on
            lo.x *= node->scale.x;
            lo.y *= node->scale.y;
            lo.z *= node->scale.z;
            hi.x *= node->scale.x;
            hi.y *= node->scale.y;
            hi.z *= node->scale.z;
#endif
        }

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l      ps_0, 0x38(node), 0, 0
            psq_l      ps_1, 0x40(node), 1, 0
            ps_add     ps_4, ps_4, ps_0
            ps_add     ps_2, ps_2, ps_0
            ps_add     ps_5, ps_5, ps_1
            psq_st     ps_4, 0xc(out), 0, 0
            ps_add     ps_3, ps_3, ps_1
            ps_merge01 ps_0, ps_2, ps_4
            psq_st     ps_5, 0x14(out), 1, 0
            psq_st     ps_2, 0x54(out), 0, 0
            psq_st     ps_3, 0x5c(out), 1, 0
            psq_st     ps_2, 0x30(out), 0, 0
            ps_merge01 ps_2, ps_4, ps_2
            psq_st     ps_5, 0x38(out), 1, 0
            psq_st     ps_4, 0x18(out), 0, 0
            psq_st     ps_3, 0x20(out), 1, 0
            psq_st     ps_0, 0x0(out), 0, 0
            psq_st     ps_5, 0x8(out), 1, 0
            psq_st     ps_0, 0x24(out), 0, 0
            psq_st     ps_3, 0x2c(out), 1, 0
            psq_st     ps_2, 0x3c(out), 0, 0
            psq_st     ps_5, 0x44(out), 1, 0
            psq_st     ps_2, 0x48(out), 0, 0
            psq_st     ps_3, 0x50(out), 1, 0
        }
#else // clang-format on
        {
                lo.x += node->pos.x;
            lo.y += node->pos.y;
            lo.z += node->pos.z;
            hi.x += node->pos.x;
            hi.y += node->pos.y;
            hi.z += node->pos.z;

            out[0].x = lo.x;
            out[0].y = hi.y;
            out[0].z = hi.z;
            out[1].x = hi.x;
            out[1].y = hi.y;
            out[1].z = hi.z;
            out[2].x = hi.x;
            out[2].y = hi.y;
            out[2].z = lo.z;
            out[3].x = lo.x;
            out[3].y = hi.y;
            out[3].z = lo.z;
            out[4].x = lo.x;
            out[4].y = lo.y;
            out[4].z = hi.z;
            out[5].x = hi.x;
            out[5].y = lo.y;
            out[5].z = hi.z;
            out[6].x = hi.x;
            out[6].y = lo.y;
            out[6].z = lo.z;
            out[7].x = lo.x;
            out[7].y = lo.y;
            out[7].z = lo.z;
        }
#endif
    }
}
