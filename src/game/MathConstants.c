/* The shared math constants. Retail keeps every one in small data so the
 * math code can address it @sda21. */
#include <dolphin/types.h>
#include "game/MathConstants.h"

/* Retail reserves 8 bytes for these three. */
__declspec(section ".sdata") u8 kQuatNextAxis[8] = {1, 2, 0};
__declspec(section ".sdata") f32 kFloatOne = 1.0f;
__declspec(section ".sdata") f32 kMathTwo = 2.0f;
__declspec(section ".sdata") const f32 kHalf = 0.5f;
__declspec(section ".sdata") const f32 kQuarter = 0.25f;
__declspec(section ".sdata") const f32 kFloatPi = PI_F;
__declspec(section ".sdata") const f32 kHalfPi = PI_F / 2.0f;
__declspec(section ".sdata") f32 kFloatEpsilon = 1e-7f;
__declspec(section ".sdata") const f32 kRsqrtNRCoeffs[2] = {3.0f, 0.5f};
__declspec(section ".sdata") const f32 g_colorQuantizeScale255[2] = {255.0f, 255.0f};
__declspec(section ".sdata") f32 g_colorByteScale[2] = {1.0f / 255.0f, 1.0f / 255.0f};
__declspec(section ".sdata") f32 g_emptyBoundsSeed[4] = {-3.4028235e38f, -3.4028235e38f, 3.4028235e38f, 3.4028235e38f};

