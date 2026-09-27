#ifndef GAME_JITTEREDWAVES_H
#define GAME_JITTEREDWAVES_H

#include <dolphin/types.h>

f32 SampleJitteredSmoothWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter);
f32 SampleJitteredTriangleWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter);
f32 SampleJitteredSquareWave(f32 x, f32 skew, f32 edgeJitter, f32 levelJitter);

#endif
