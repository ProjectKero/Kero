#ifndef GAME_RANDOMANDFLOATSPLITUTILS_H
#define GAME_RANDOMANDFLOATSPLITUTILS_H

#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/FloatSplitUtil.h"
#include "game/MTRandom.h"

void ScaleVec4(f32 *dest, f32 *src, f32 scale);
f32 MTRandomFloat(void);

/* Same generator, masked to [0, 0x7FFF] (the classic RAND_MAX=0x7FFF
 * range). Shares state with MTRandom: calling either one advances the same
 * sequence. */
s32 MTRandomSmall(void);

/* The generator is a standard Mersenne Twister (MT19937) built into the
 * game's own code, not MSL's `rand()`/`srand()` (a trivial LCG). See
 * MTRandom for the full implementation and citation. */
/* Seeds the generator - called exactly once, from MainLoop, with a
 * hardcoded literal seed. Not time-randomized by itself; see
 * SeedNewGameRandomOrder (NewGameSetup) for the "spin forward using
 * OSGetTime" entropy technique used elsewhere. */
void MTSeed(u32 seed);

f32 SplitFloatToInt(s32 *intPart, f32 x);
f32 SplitFloatToFloat(f32 *intPart, f32 x);
f32 Fmodf(f32 x, f32 y);

#endif
