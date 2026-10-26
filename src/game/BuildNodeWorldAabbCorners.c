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
 * Produces the 8 world-space corners of a `Actor`'s own local
 * AABB (`extentMin`/`extentMax`) into a 0x60-byte output buffer (8 *
 * vec3), always building the node's local-to-world matrix first via
 * BuildNodeLocalToWorldMtx (`scratch`).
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
void BuildNodeWorldAabbCorners(register void *out, register void *node, void *scratch) {
    Actor *n = (Actor *) node;

    BuildNodeLocalToWorldMtx(scratch, node);

    if (n->flags & ACTOR_FLAG_ROTATED) {
        f32 *dst = (f32 *) out;

        dst[0] = n->extentMin.x;
        dst[1] = n->extentMax.y;
        dst[2] = n->extentMax.z;
        dst[3] = n->extentMax.x;
        dst[4] = n->extentMax.y;
        dst[5] = n->extentMax.z;
        dst[6] = n->extentMax.x;
        dst[7] = n->extentMax.y;
        dst[8] = n->extentMin.z;
        dst[9] = n->extentMin.x;
        dst[10] = n->extentMax.y;
        dst[11] = n->extentMin.z;
        dst[12] = n->extentMin.x;
        dst[13] = n->extentMin.y;
        dst[14] = n->extentMax.z;
        dst[15] = n->extentMax.x;
        dst[16] = n->extentMin.y;
        dst[17] = n->extentMax.z;
        dst[18] = n->extentMax.x;
        dst[19] = n->extentMin.y;
        dst[20] = n->extentMin.z;
        dst[21] = n->extentMin.x;
        dst[22] = n->extentMin.y;
        dst[23] = n->extentMin.z;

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
        lo = n->extentMin;
        hi = n->extentMax;
#endif

        if (n->flags & ACTOR_FLAG_SCALED) {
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
            lo.x *= n->scale.x;
            lo.y *= n->scale.y;
            lo.z *= n->scale.z;
            hi.x *= n->scale.x;
            hi.y *= n->scale.y;
            hi.z *= n->scale.z;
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
            f32 *dst = (f32 *) out;

            lo.x += n->pos.x;
            lo.y += n->pos.y;
            lo.z += n->pos.z;
            hi.x += n->pos.x;
            hi.y += n->pos.y;
            hi.z += n->pos.z;

            dst[0] = lo.x;
            dst[1] = hi.y;
            dst[2] = hi.z;
            dst[3] = hi.x;
            dst[4] = hi.y;
            dst[5] = hi.z;
            dst[6] = hi.x;
            dst[7] = hi.y;
            dst[8] = lo.z;
            dst[9] = lo.x;
            dst[10] = hi.y;
            dst[11] = lo.z;
            dst[12] = lo.x;
            dst[13] = lo.y;
            dst[14] = hi.z;
            dst[15] = hi.x;
            dst[16] = lo.y;
            dst[17] = hi.z;
            dst[18] = hi.x;
            dst[19] = lo.y;
            dst[20] = lo.z;
            dst[21] = lo.x;
            dst[22] = lo.y;
            dst[23] = lo.z;
        }
#endif
    }
}
