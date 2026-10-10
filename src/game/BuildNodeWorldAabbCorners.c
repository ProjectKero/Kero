#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TransformPoints.h"
#include "game/BuildNodeLocalToWorldMtx.h"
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
 * @note Match: 100% (fuzzy)
 *
 * Produces the 8 world-space corners of a `Actor`'s own local
 * AABB (`extentMin`/`extentMax`) into a 0x60-byte output buffer (8 *
 * vec3), always building the node's local-to-world matrix first via
 * BuildNodeLocalToWorldMtx (`scratch`).
 *
 * - If `ACTOR_FLAG_ROTATED` is set: generates the 8 corners as
 *   plain scalar assignments (the same min/max permutation pattern as
 *   the already-landed game/BuildAabbCorners.c, but NOT a call to it -
 *   ground-truth disasm confirms retail inlines this copy directly, no
 *   `bl`), then transforms all 8 through `scratch` via TransformPoints.
 * - Otherwise (axis-aligned node): takes a faster real Gekko paired-
 *   single path that scales+translates each extent directly (no matrix
 *   multiply needed since the basis is identity) - hand-transcribed
 *   directly from disasm (m2c can't decode the `ps_merge01` shuffles).
 *   Produces the IDENTICAL 8 corners as the rotated path would if the
 *   node's basis were the identity matrix.
 *
 * Sole confirmed caller: game/ResolveActorSweepCollision.c's face branch
 * (`BuildNodeWorldAabbCorners(initOut, self, initScratch)`) - that file's own doc
 * comment previously flagged this call's output/purpose as "unclear";
 * now confirmed to be this AABB-corners buffer. `scratch` (the matrix)
 * is otherwise unused by that particular caller once this returns - an
 * apparent dead/vestigial parameter in retail's own code at that call
 * site, not a decompile gap here.
 *
 * NonMatching first pass: both branches' control flow and every field
 * offset confirmed via full instruction cross-check against ground-truth
 * disasm; not yet chased to byte parity.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void BuildNodeWorldAabbCorners(register void *out, register void *node, register void *scratch) {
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

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_2, 0x20(node), 0, 0
            psq_l    ps_3, 0x28(node), 1, 0
            psq_l    ps_4, 0x2c(node), 0, 0
            psq_l    ps_5, 0x34(node), 1, 0
        }
#endif // clang-format on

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
#endif // clang-format on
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
#endif // clang-format on
    }
}
