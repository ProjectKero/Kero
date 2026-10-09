/* The shared math constants and the sine, cosine and tangent polynomial
 * tables. Retail keeps every one in small data so the math code can
 * address it @sda21 or with a single `la`. */
#include <dolphin/types.h>
#include "game/MathConstants.h"

/* Retail reserves 8 bytes for these three. */
__declspec(section ".sdata") u8 kQuatNextAxis[8] = {1, 2, 0};
__declspec(section ".sdata") f32 kFloatOne = 1.0f;
__declspec(section ".sdata") f32 kMathTwo = 2.0f;
__declspec(section ".sdata") const f32 kHalf = 0.5f;
__declspec(section ".sdata") f32 kQuarter = 0.25f;
__declspec(section ".sdata") const f32 kFloatPi = PI_F;
__declspec(section ".sdata") const f32 kHalfPi = PI_F / 2.0f;
__declspec(section ".sdata") f32 kFloatEpsilon = 1e-7f;
__declspec(section ".sdata") const f32 kRsqrtNRCoeffs[2] = {3.0f, 0.5f};
__declspec(section ".sdata") f32 g_colorQuantizeScale255[2] = {255.0f, 255.0f};
__declspec(section ".sdata") f32 g_colorByteScale[2] = {1.0f / 255.0f, 1.0f / 255.0f};
__declspec(section ".sdata") f32 g_emptyBoundsSeed[4] = {-3.4028235e38f, -3.4028235e38f, 3.4028235e38f, 3.4028235e38f};

__declspec(section ".sdata2") const f32 g_sinCosRangeReduction[2] = {PI_F / 2.0f, 2.0f / PI_F};
__declspec(section ".sdata2") const f32 kTanRangeReduction[2] = {PI_F / 4.0f, 4.0f / PI_F};
__declspec(section ".sdata2") const f32 g_sinPolyCoeffs[6] = {-2.39000002e-08f, 2.75260004e-06f, -0.000198409005f, 0.00833333191f, -0.166666672f, 1.0f};
__declspec(section ".sdata2") const f32 g_cosPolyCoeffs[6] = {-2.60500002e-07f, 2.47609005e-05f, -0.00138883968f, 0.0416666418f, -0.5f, 1.0f};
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
__declspec(section ".sdata2") const f32 g_tanPolyCoeffs[6] = {0.00951680914f, 0.002900525f, 0.0245650895f, 0.0533740595f, 0.133392394f, 0.333331406f};
