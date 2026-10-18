/* The paired-single trigonometry: sin, cos, both at once, tan, atan, atan2
 * and asin, each a minimax polynomial evaluated two lanes at a time.
 *
 * Sin, cos and tan share one range reduction: the angle times 2/pi (4/pi
 * for tan) is rounded by a paired-single store and reload through GQR 3,
 * which quantizes to an integer; the rounded count gives the quadrant and
 * the remainder is reduced into [-pi/4, pi/4]. The sign of the input is
 * read back from its float bits.
 *
 * The functions are C with asm bodies, so they are deferred and emitted in
 * reverse definition order; the tables, defined first, sit in .sdata2 in
 * definition order. */
#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/MathConstants.h"
#include "game/fabsf.h"

/* Range reduction: {pi/2, 2/pi} for sine and cosine, {pi/4, 4/pi} for tangent. */
__declspec(section ".sdata2") const f32 g_sinCosRangeReduction[2] = {PI_F / 2.0f, 2.0f / PI_F};
__declspec(section ".sdata2") const f32 kTanRangeReduction[2] = {PI_F / 4.0f, 4.0f / PI_F};
/* sin(x)/x and cos(x), x^10 down to x^2, then 1.0. */
__declspec(section ".sdata2") const f32 g_sinPolyCoeffs[6] = {-2.39000002e-08f, 2.75260004e-06f, -0.000198409005f, 0.00833333191f, -0.166666672f, 1.0f};
__declspec(section ".sdata2") const f32 g_cosPolyCoeffs[6] = {-2.60500002e-07f, 2.47609005e-05f, -0.00138883968f, 0.0416666418f, -0.5f, 1.0f};
/* The two polynomials interleaved (sin, cos) for SinCosPoly, then the
 * (sin, cos) signs for quadrants 0-3; quadrant 0 reuses the {1, 1} row. */
__declspec(section ".sdata2") const f32 g_sinCosPolyTable[9][2] = {
    {-2.39000002e-08f, -2.60500002e-07f},
    {2.75260004e-06f, 2.47609005e-05f},
    {-0.000198409005f, -0.00138883968f},
    {0.00833333191f, 0.0416666418f},
    {-0.166666672f, -0.5f},
    {1.0f, 1.0f},
    {1.0f, -1.0f},
    {-1.0f, -1.0f},
    {-1.0f, 1.0f},
};
/* tan(r) - r over r^3, on [-pi/4, pi/4]. */
__declspec(section ".sdata2") const f32 g_tanPolyCoeffs[6] = {0.00951680914f, 0.002900525f, 0.0245650895f, 0.0533740595f, 0.133392394f, 0.333331406f};
/* atan(r) - r over r^3, on [0, 1]. */
__declspec(section ".sdata2") const f32 g_arcTanPolyCoeffs[8] = {
    0.0028662257827818394f, -0.016165737062692642f, 0.042909614741802216f, -0.07528963685035706f,
    0.10656263679265976f, -0.14208899438381195f, 0.19993551075458527f, -0.33333146572113037f
};;
/* asin(x) = pi/2 - sqrt(1 - x) * Q(x) on [0, 1]: Q's coefficients, then
 * Q's constant term (pi/2 one ulp low) and 1.0 for the paired-single lanes. */
__declspec(section ".sdata2") const f32 g_arcSinPolyCoeffs[9] = {
    -0.0012624911032617092f, 0.006670089904218912f, -0.01708812639117241f, 0.03089188039302826f,
    -0.050174303352832794f, 0.08897899091243744f, -0.21459880471229553f, 1.570796251296997f, 1.0f
};
__declspec(section ".sdata2") const f32 kArcSinDomainEdge = 1.0f;
__declspec(section ".sdata2") const f32 kArcSinZero = 0.0f;

/**
 * @note Address: 0x80140A30
 * @note Size: 0x98
 * @note Match: 100%
 *
 * sin(a); the result takes a's sign.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 3, which only psq_l/psq_st can do.
 */
f32 SinPoly(register f32 angle) {
    register f32 ps0, ps2, ps3, ps4;
    register s32 quadrant;
    register const f32 *table;
    f32 slot;
    register f32 *pSlot = &slot;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmr        ps3, angle
    }
#endif // clang-format on
    table = g_sinCosRangeReduction;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l      ps0, 0x0(table), 0, 0
        ps_abs     angle, ps3
        ps_muls1   ps2, angle, ps0
        psq_st     ps2, 0(pSlot), 1, 3
        psq_l      ps2, 0(pSlot), 1, 3
        lha        quadrant, 0(pSlot)
        fnmsubs    ps2, ps2, ps0, angle
        andi.      table, quadrant, 1
        stfs       ps3, 0(pSlot)
        beq        reduced
        fsubs      ps2, ps0, ps2
    reduced:
        fmuls      ps0, ps2, ps2
        lwz        table, 0(pSlot)
        srwi       table, table, 30
        ps_mul     angle, ps0, ps2
        andi.      table, table, 2
        ps_mul     ps0, ps0, ps0
        xor        quadrant, quadrant, table
    }
#endif // clang-format on
    table = g_sinPolyCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_merge00 angle, angle, ps2
        psq_l      ps2, 0x0(table), 0, 0
        psq_l      ps3, 0x8(table), 0, 0
        andi.      quadrant, quadrant, 2
        psq_l      ps4, 0x10(table), 0, 0
        ps_mul     ps2, ps2, angle
        ps_mul     ps3, ps3, angle
        ps_mul     ps4, ps4, angle
        ps_mul     ps2, ps2, ps0
        ps_madd    ps3, ps3, ps0, ps4
        ps_madd    ps2, ps2, ps0, ps3
        ps_sum0    angle, ps2, ps2, ps2
        beq        done
        ps_neg     angle, angle
    done:
    }
#endif // clang-format on
    return angle;
}

/**
 * @note Address: 0x801409B0
 * @note Size: 0x80
 * @note Match: 100%
 *
 * cos(a).
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 3, which only psq_l/psq_st can do.
 */
f32 CosPoly(register f32 angle) {
    register f32 ps0, ps2, ps3, ps4;
    register s32 quadrant;
    register const f32 *table;
    f32 slot;
    register f32 *pSlot = &slot;

    table = g_sinCosRangeReduction;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs     angle, angle
        psq_l      ps0, 0x0(table), 0, 0
        ps_muls1   ps2, angle, ps0
        psq_st     ps2, 0(pSlot), 1, 3
        psq_l      ps2, 0(pSlot), 1, 3
        lha        quadrant, 0(pSlot)
        fnmsubs    ps2, ps2, ps0, angle
        andi.      table, quadrant, 1
        beq        reduced
        fsubs      ps2, ps0, ps2
    reduced:
        add        quadrant, quadrant, table
    }
#endif // clang-format on
    table = g_cosPolyCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmuls      ps0, ps2, ps2
        psq_l      ps4, 0x10(table), 0, 0
        psq_l      ps2, 0x0(table), 0, 0
        andi.      quadrant, quadrant, 2
        psq_l      ps3, 0x8(table), 0, 0
        ps_merge01 angle, ps0, ps4
        ps_mul     ps0, ps0, ps0
        ps_mul     ps2, ps2, angle
        ps_mul     ps3, ps3, angle
        ps_mul     ps4, ps4, angle
        ps_mul     ps2, ps2, ps0
        ps_madd    ps3, ps3, ps0, ps4
        ps_madd    ps2, ps2, ps0, ps3
        ps_sum0    angle, ps2, ps2, ps2
        beq        done
        ps_neg     angle, angle
    done:
    }
#endif // clang-format on
    return angle;
}

/**
 * @note Address: 0x801408F4
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * sin(angle) to *outSin and cos(angle) to *outCos, from one paired-single
 * evaluation of both polynomials. The quadrant (the rounded count, XORed
 * with the sign of `angle`) picks the sign pair from g_sinCosPolyTable.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 3, which only psq_l/psq_st can do.
 */
void SinCosPoly(register f32 *outSin, register f32 *outCos, register f32 angle) {
    register f32 ps0, ps1, ps2, ps3, ps4, ps5, ps6, ps7;
    register s32 signBits, quadrant;
    register const f32 *table = g_sinCosRangeReduction;
    f32 slot;
    register const f32 *pSlot = &slot;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmr        ps4, angle
        psq_l      ps0, 0(table), 0, 0
        ps_abs     ps2, ps4
        ps_muls1   ps3, ps2, ps0
        psq_st     ps3, 0(pSlot), 1, 3
        psq_l      ps3, 0(pSlot), 1, 3
        lha        quadrant, 0(pSlot)
        fnmsubs    ps3, ps3, ps0, ps2
        andi.      table, quadrant, 1
        stfs       ps4, 0(pSlot)
        beq        reduced
        fsubs      ps3, ps0, ps3
    reduced:
    }
#endif // clang-format on
    table = g_sinCosPolyTable[0];
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        lwz        signBits, 0(pSlot)
        psq_l      ps2, 0(table), 0, 0
        srawi      signBits, signBits, 31
        fmuls      ps0, ps3, ps3
        psq_l      ps4, 0x20(table), 0, 0
        xor        quadrant, quadrant, signBits
        psq_l      ps7, 0x28(table), 0, 0
        andi.      quadrant, quadrant, 3
        fmuls      ps1, ps0, ps0
        psq_l      ps5, 0x10(table), 0, 0
        ps_madd    ps4, ps4, ps0, ps7
        psq_l      ps6, 0x18(table), 0, 0
        ps_mul     ps2, ps2, ps0
        ps_mul     ps5, ps5, ps0
        ps_madd    ps6, ps6, ps1, ps4
        psq_l      ps4, 0x8(table), 0, 0
        addi       quadrant, quadrant, 5
        ps_mul     ps2, ps2, ps1
        ps_mul     ps4, ps4, ps1
        ps_madd    ps5, ps5, ps1, ps6
        ps_merge00 ps0, ps3, ps7
        slwi       quadrant, quadrant, 3
        psq_lx     ps7, quadrant, table, 0, 0
        ps_madd    ps4, ps4, ps1, ps5
        ps_madd    ps2, ps2, ps1, ps4
        ps_mul     ps2, ps2, ps0
        ps_mul     ps1, ps2, ps7
        psq_st     ps1, 0(outSin), 1, 0
        ps_merge10 ps1, ps1, ps1
        psq_st     ps1, 0(outCos), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x8014083C
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * tan(a) = r + r^3 * Q(r^2) on the reduced angle r. In the odd pi/4
 * slices it returns -1 / that (tan(x + pi/2) = -1 / tan(x)), and it takes
 * the sign of a.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 3, which only psq_l/psq_st can do.
 */
f32 TanPoly(register f32 angle) {
    register f32 ps0, ps2, ps3, ps4, ps5, ps6;
    register s32 slice;
    register s32 quadrant;
    register const f32 *table;
    f32 slot;
    register f32 *pSlot = &slot;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmr        ps3, angle
    }
#endif // clang-format on
    table = kTanRangeReduction;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l      ps0, 0x0(table), 0, 0
        ps_abs     ps2, ps3
        stfs       ps3, 0(pSlot)
        lwz        table, 0(pSlot)
        ps_muls1   ps3, ps2, ps0
        psq_st     ps3, 0(pSlot), 1, 3
        srwi       table, table, 30
        psq_l      ps3, 0(pSlot), 1, 3
        andi.      table, table, 2
        lha        quadrant, 0(pSlot)
        fnmsubs    ps3, ps3, ps0, ps2
        andi.      slice, quadrant, 1
        beq        reduced
        fsubs      ps3, ps0, ps3
    reduced:
        fmuls      ps0, ps3, ps3
        addi       slice, quadrant, 1
        xor        quadrant, quadrant, table
    }
#endif // clang-format on
    table = g_tanPolyCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        andi.      slice, slice, 3
        psq_l      ps4, 0x0(table), 0, 0
        fmuls      angle, ps0, ps3
        psq_l      ps5, 0x8(table), 0, 0
        psq_l      ps6, 0x10(table), 0, 0
        cmpwi      slice, 2
        fmuls      ps2, angle, ps0
        fmuls      ps0, ps0, ps0
        ps_merge00 angle, ps2, angle
        ps_mul     ps4, ps4, angle
        ps_mul     ps5, ps5, angle
        ps_mul     ps6, ps6, angle
        ps_mul     ps4, ps4, ps0
        ps_madd    ps5, ps5, ps0, ps6
        ps_madd    ps4, ps4, ps0, ps5
        ps_sum0    angle, ps4, ps4, ps4
        fadds      angle, angle, ps3
        blt        no_reciprocal
        lfs        ps4, kFloatOne(r0)
        fdivs      angle, ps4, angle
    no_reciprocal:
        andi.      quadrant, quadrant, 2
        beq        done
        ps_neg     angle, angle
    done:
    }
#endif // clang-format on
    return angle;
}

/**
 * @note Address: 0x80140790
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * atan(x) = r + r^3 * Q(r^2) with r = |x|, or pi/2 minus that on 1/|x|
 * when |x| > 1; the result takes x's sign.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
f32 ArcTanPoly(register f32 x) {
    register f32 ps0, ps2, ps3, ps4, ps5, ps6, ps7;
    register s32 flags;
    register const f32 *table;
    f32 slot;
    register f32 *pSlot = &slot;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmr        ps3, x
        lfs        x, kFloatOne(r0)
        ps_abs     ps2, ps3
        stfs       ps3, 0(pSlot)
        lwz        flags, 0(pSlot)
        ps_mr      ps3, ps2
        ps_cmpu0   cr0, ps2, x
        srwi       flags, flags, 31
        ble        reduced
        ps_div     ps3, x, ps2
        ori        flags, flags, 2
    reduced:
        fmuls      ps0, ps3, ps3
    }
#endif // clang-format on
    table = g_arcTanPolyCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l      ps4, 0x0(table), 0, 0
        psq_l      ps5, 0x8(table), 0, 0
        ps_mul     x, ps0, ps3
        psq_l      ps6, 0x10(table), 0, 0
        psq_l      ps7, 0x18(table), 0, 0
        andi.      table, flags, 2
        ps_mul     ps2, x, ps0
        ps_mul     ps0, ps0, ps0
        ps_merge00 x, ps2, x
        ps_mul     ps4, ps4, x
        ps_mul     ps5, ps5, x
        ps_mul     ps6, ps6, x
        ps_mul     ps7, ps7, x
        ps_mul     ps4, ps4, ps0
        ps_mul     ps5, ps5, ps0
        ps_madd    ps6, ps6, ps0, ps7
        ps_mul     ps4, ps4, ps0
        ps_madd    ps5, ps5, ps0, ps6
        ps_madd    ps4, ps4, ps0, ps5
        ps_sum0    x, ps4, ps4, ps4
        fadds      x, x, ps3
        beq        no_recip_fixup
        lfs        ps2, kHalfPi(r0)
        fsubs      x, ps2, x
    no_recip_fixup:
        andi.      table, flags, 1
        beq        done
        ps_neg     x, x
    done:
    }
#endif // clang-format on
    return x;
}

/* The octant switch table goes to .sdata. */
#pragma section data_type ".sdata" ".sbss"

/**
 * @note Address: 0x80140690
 * @note Size: 0x100
 * @note Match: 100%
 *
 * atan2(y, x): ArcTanPoly of the smaller of |y| and |x| over the larger,
 * then the fixup for the octant given by the two signs and the swap.
 *
 * The octant is always 0-7, so every path returns from inside the switch;
 * retail has no return after it.
 */
f32 Atan2Poly(f32 y, f32 x) {
    f32 absY = fabsf(y);
    f32 absX = fabsf(x);
    u32 octant = (*(u32 *) &y >> 31) | ((*(u32 *) &x >> 30) & 2);
    f32 angle;

    if (absY <= absX) {
        angle = ArcTanPoly(fabsf(y / x));
    } else {
        f32 ratio = x / y;

        octant |= 4;
        angle = ArcTanPoly(fabsf(ratio));
    }

    switch (octant) {
    case 0:
        return angle;
    case 1:
        return -angle;
    case 2:
        return kFloatPi - angle;
    case 3:
        return angle - kFloatPi;
    case 4:
        return kHalfPi - angle;
    case 5:
        return angle - kHalfPi;
    case 6:
        return kHalfPi + angle;
    case 7:
        return -kHalfPi - angle;
    }
}

/**
 * @note Address: 0x801405CC
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * asin(x): +-pi/2 when |x| >= 1, otherwise pi/2 - sqrt(1 - |x|) * Q(|x|)
 * with x's sign, the square root from ps_rsqrte and one Newton-Raphson
 * step. coeffs3 is the fourth coefficient pair, kept apart from the
 * constants reusing its register.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
f32 ArcSinPoly(register f32 x) {
    register f32 coeffs3, ps0, ps2, ps3, ps4, ps5, ps6, ps7, ps8, ps9;
    register const f32 *table;
    f32 slot;
    register f32 *pSlot = &slot;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmr        ps9, x
        lfs        ps0, kArcSinDomainEdge(r0)
        ps_abs     ps2, ps9
        fcmpo      cr0, ps2, ps0
        cror       2, 1, 2
        bne        poly_path
        lfs        ps0, kArcSinZero(r0)
        fcmpo      cr0, ps9, ps0
        bge        positive_domain
        lfs        ps0, kHalfPi(r0)
        fneg       x, ps0
        b          done
    positive_domain:
        lfs        x, kHalfPi(r0)
        b          done
    poly_path:
    }
#endif // clang-format on
    table = g_arcSinPolyCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        fmuls      ps3, ps2, ps2
        psq_l      ps4, 0x20(table), 1, 0
        psq_l      ps6, 0(table), 0, 0
        ps_merge00 x, ps2, ps4
        psq_l      ps7, 8(table), 0, 0
        fsubs      ps4, ps4, ps2
        psq_l      ps8, 0x10(table), 0, 0
        psq_l      coeffs3, 0x18(table), 0, 0
        ps_mul     ps6, ps6, ps3
        ps_rsqrte  ps5, ps4
    }
#endif // clang-format on
    table = kRsqrtNRCoeffs;
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_mul     ps7, ps7, ps3
        psq_l      ps2, 0(table), 0, 0
        ps_madd    ps8, ps8, ps3, coeffs3
        stfs       ps9, 0(pSlot)
        fmuls      ps0, ps5, ps4
        lwz        table, 0(pSlot)
        ps_mul     ps6, ps6, ps3
        ps_madd    ps7, ps7, ps3, ps8
        cmpwi      table, 0
        ps_muls1   ps9, ps5, ps2
        fnmsubs    ps0, ps0, ps5, ps2
        ps_madd    ps6, ps6, ps3, ps7
        fmuls      ps5, ps9, ps0
        lfs        ps0, kHalfPi(r0)
        ps_mul     ps6, ps6, x
        fmuls      ps4, ps4, ps5
        ps_sum0    x, ps6, ps6, ps6
        fnmsubs    x, ps4, x, ps0
        bge        done
        ps_neg     x, x
    done:
    }
#endif // clang-format on
    return x;
}
