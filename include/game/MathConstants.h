#ifndef GAME_MATHCONSTANTS_H
#define GAME_MATHCONSTANTS_H

/* pi as the game's float constant, and whole degrees to radians. */
#define PI_F 3.1415927f
#define DEG_TO_RAD(degrees) ((degrees) * PI_F / 180.0f)

#include <dolphin/types.h>

/* The shared constants (game/MathConstants.c), all in small data. The
 * section on the larger ones lets MWCC address them @sda21. */
extern u8 kQuatNextAxis[8]; /* {1, 2, 0}: the axis after each, for matrix-to-quaternion */
extern f32 kFloatOne;
extern f32 kMathTwo;
extern const f32 kHalf;
extern f32 kQuarter;
extern const f32 kFloatPi;
extern const f32 kHalfPi;
extern f32 kFloatEpsilon; /* 1e-7: below this a float delta, duration or length counts as zero */
extern const f32 kRsqrtNRCoeffs[2]; /* {3.0f, 0.5f}: one Newton-Raphson rsqrt step */
extern f32 g_colorQuantizeScale255[2]; /* {255.0f, 255.0f} */
extern f32 g_colorByteScale[2]; /* {1/255, 1/255} */
/* The empty box the skinning and particle code fold points into:
 * {-FLT_MAX, -FLT_MAX} seeds the running maximum, {FLT_MAX, FLT_MAX} the minimum. */
#ifdef __MWERKS__
__declspec(section ".sdata")
#endif
extern f32 g_emptyBoundsSeed[4];

/* Cody-Waite range reduction: {pi/2, 2/pi} for sine and cosine, {pi/4, 4/pi} for tangent. */
__declspec(section ".sdata2") extern const f32 g_sinCosRangeReduction[2];
__declspec(section ".sdata2") extern const f32 kTanRangeReduction[2];
/* Minimax coefficients, x^10 down to x^2 then 1.0: sin(x)/x and cos(x). */
__declspec(section ".sdata2") extern const f32 g_sinPolyCoeffs[6];
__declspec(section ".sdata2") extern const f32 g_cosPolyCoeffs[6];
/* The two polynomials interleaved for paired-single evaluation, then the
 * quadrant signs. */
__declspec(section ".sdata2") extern const f32 g_sinCosPolyTable[9][2];
/* Minimax coefficients of tan(r) - r on [-pi/4, pi/4]. */
__declspec(section ".sdata2") extern const f32 g_tanPolyCoeffs[6];

#endif
