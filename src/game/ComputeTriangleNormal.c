#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime - see game/Vec3NormalizeH.c */
extern const f32 kNormalizeEpsilon;

/**
 * @note Address: 0x80140B4C
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Writes the normal of triangle p0,p1,p2 to `outNormal`: the cross product
 * of the consecutive edges p1-p0 and p2-p1, normalized with the same
 * paired-single rsqrte step as NormalizeVec3 (left unnormalized when
 * shorter than kNormalizeEpsilon). The edges go through two stack Vecs.
 * TestSphereVsOrientedBoxNode passes three corners of a quad face.
 */
void ComputeTriangleNormal(register void *outNormal, register void *p0, register void *p1, register void *p2) {
    Vec edgeA;
    Vec edgeB;
    register f32 *pEdgeBxy = &edgeB.x;
    register f32 *pEdgeBz = &edgeB.z;
    register f32 *pEdgeAxy = &edgeA.x;
    register f32 *pEdgeAz = &edgeA.z;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8;

    {
        register const f32 *pNRCoef = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l      ps_1, 8(p1), 1, 0
            psq_l      ps_0, 8(p0), 1, 0
            psq_l      ps_2, 0(p1), 0, 0
            ps_sub     ps_1, ps_1, ps_0
            psq_l      ps_0, 0(p0), 0, 0
            psq_l      ps_4, 8(p2), 1, 0
            ps_sub     ps_2, ps_2, ps_0
            psq_l      ps_3, 8(p1), 1, 0
            psq_st     ps_1, 0(pEdgeAz), 1, 0
            ps_sub     ps_4, ps_4, ps_3
            psq_l      ps_1, 0(p2), 0, 0
            psq_l      ps_0, 0(p1), 0, 0
            lfs        ps_6, 0(pEdgeAz)
            ps_sub     ps_1, ps_1, ps_0
            psq_st     ps_4, 0(pEdgeBz), 1, 0
            psq_l      ps_3, 0(pNRCoef), 0, 0
            lfs        ps_5, 0(pEdgeBz)
            ps_mul     ps_6, ps_1, ps_6
            psq_st     ps_1, 0(pEdgeBxy), 0, 0
            ps_merge10 ps_0, ps_1, ps_1
            ps_muls0   ps_1, ps_1, ps_2
            psq_st     ps_2, 0(pEdgeAxy), 0, 0
            ps_msub    ps_6, ps_2, ps_5, ps_6
            ps_msub    ps_0, ps_2, ps_0, ps_1
            ps_merge11 ps_1, ps_6, ps_6
            ps_merge01 ps_0, ps_6, ps_0
            psq_st     ps_1, 0(outNormal), 1, 0
            ps_neg     ps_0, ps_0
            psq_st     ps_0, 4(outNormal), 0, 0

            psq_l      ps_1, 0(outNormal), 0, 0
            psq_l      ps_0, 8(outNormal), 1, 0
            ps_mul     ps_1, ps_1, ps_1
            ps_madd    ps_0, ps_0, ps_0, ps_1
            ps_sum0.   ps_1, ps_0, ps_1, ps_1
        }
#endif // clang-format on
        {
            register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_0, 0(pZero)
                ps_cmpo0 cr0, ps_0, ps_1
                beq      skip_rsqrt
                ps_rsqrte ps_0, ps_1
                fmuls    ps_7, ps_0, ps_1
                ps_nmsub ps_7, ps_7, ps_0, ps_3
                ps_muls1 ps_0, ps_0, ps_3
                fmuls    ps_0, ps_0, ps_7
                fmuls    ps_1, ps_1, ps_0
            skip_rsqrt:
            }
#endif // clang-format on
        }
    }

    {
        register const f32 *pEpsilon = &kNormalizeEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pEpsilon)
            fcmpo    cr0, ps_1, ps_0
            cror     2, 1, 2
            bne      skip_divide
        }
#endif // clang-format on
    }

    {
        register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pOne)
            psq_l    ps_2, 0(outNormal), 0, 0
            fdivs    ps_8, ps_0, ps_1
            psq_l    ps_0, 8(outNormal), 1, 0
            ps_muls0 ps_2, ps_2, ps_8
            ps_muls0 ps_0, ps_0, ps_8
            psq_st   ps_2, 0(outNormal), 0, 0
            psq_st   ps_0, 8(outNormal), 1, 0
        skip_divide:
        }
#endif // clang-format on
    }
}
