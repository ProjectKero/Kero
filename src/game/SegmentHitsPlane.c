#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PSMathAsm.h"
#include "game/PlaneOutcode.h"
#include "game/SegmentHitsPlane.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/**
 * @note Address: 0x800B5A94
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Whether the segment from `start` by `delta` crosses `plane` from its front:
 * `delta` must head into the plane (its dot with the normal is negative and
 * not within the epsilon of zero) and reach it before its end. The crossing
 * point goes to `hit` when that is not NULL. Retail's asm is one block per
 * constant that is read after a branch, to keep MWCC from hoisting a later
 * constant's address across an earlier branch - keep them separate.
 */
s32 SegmentHitsPlane(register Plane *plane, register Vec *start, register Vec *delta, register Vec *hit) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register s32 result;

    {
        register const f32 *pThresh1 = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_4, 0(delta), 0, 0
            psq_l    ps_3, 0(plane), 0, 0
            psq_l    ps_1, 8(delta), 1, 0
            ps_mul   ps_4, ps_4, ps_3
            psq_l    ps_2, 8(plane), 1, 0
            lfs      ps_0, 0(pThresh1)
            PS_DOT_MADD_SUM0(ps_4, ps_1, ps_4, ps_1, ps_2)
            ps_abs   ps_1, ps_4
            fcmpo    cr0, ps_1, ps_0
            bge      pass_lower_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_lower_bound:
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh2 = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pThresh2)
            fcmpo    cr0, ps_4, ps_1
            ble      pass_upper_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_upper_bound:
            psq_l    ps_6, 0(start), 0, 0
            psq_l    ps_5, 8(start), 1, 0
            ps_mul   ps_6, ps_6, ps_3
            lfs      ps_0, 0xc(plane)
            PS_DOT_MADD_SUM0(ps_6, ps_5, ps_6, ps_5, ps_2)
            fadds    ps_0, ps_0, ps_6
            fneg     ps_0, ps_0
            fdivs    ps_7, ps_0, ps_4
            fcmpo    cr0, ps_7, ps_1
            cror     2, 0, 2
            beq      no_intersection
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh3 = &kSegmentIntersectOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh3)
            fcmpo    cr0, ps_7, ps_0
            cror     2, 1, 2
            bne      have_ratio
        no_intersection:
            li       r3, 0
            mr       result, r3
            b        done
        have_ratio:
            cmplwi   hit, 0
            beq      no_output
            psq_l    ps_3, 0(delta), 0, 0
            psq_l    ps_1, 0(start), 0, 0
            psq_l    ps_2, 8(delta), 1, 0
            psq_l    ps_0, 8(start), 1, 0
            ps_madds0 ps_3, ps_3, ps_7, ps_1
            ps_madds0 ps_2, ps_2, ps_7, ps_0
            psq_st   ps_3, 0(hit), 0, 0
            psq_st   ps_2, 8(hit), 1, 0
        no_output:
            li       r3, 1
            mr       result, r3
        }
#endif // clang-format on
    }

done:
    return result;
}
