#ifndef _GAME_TRIGPOLY
#define _GAME_TRIGPOLY

#include <dolphin/types.h>

/* Range reduction: {pi/2, 2/pi} for sine and cosine, {pi/4, 4/pi} for tangent. */
__declspec(section ".sdata2") extern const f32 g_sinCosRangeReduction[2];
__declspec(section ".sdata2") extern const f32 kTanRangeReduction[2];
/* sin(x)/x and cos(x), x^10 down to x^2, then 1.0. */
__declspec(section ".sdata2") extern const f32 g_sinPolyCoeffs[6];
__declspec(section ".sdata2") extern const f32 g_cosPolyCoeffs[6];
/* The two polynomials interleaved for SinCosPoly, then the quadrant signs. */
__declspec(section ".sdata2") extern const f32 g_sinCosPolyTable[9][2];
__declspec(section ".sdata2") extern const f32 g_tanPolyCoeffs[6];
__declspec(section ".sdata2") extern const f32 g_arcTanPolyCoeffs[8];
__declspec(section ".sdata2") extern const f32 g_arcSinPolyCoeffs[9];
__declspec(section ".sdata2") extern const f32 kArcSinDomainEdge;
__declspec(section ".sdata2") extern const f32 kArcSinZero;

f32 SinPoly(f32 angle);
f32 CosPoly(f32 angle);
void SinCosPoly(f32 *outSin, f32 *outCos, f32 angle);
f32 TanPoly(f32 angle);
f32 ArcTanPoly(f32 x);
f32 Atan2Poly(f32 y, f32 x);
f32 ArcSinPoly(f32 x);

#endif
