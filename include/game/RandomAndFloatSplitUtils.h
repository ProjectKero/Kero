#ifndef GAME_RANDOMANDFLOATSPLITUTILS_H
#define GAME_RANDOMANDFLOATSPLITUTILS_H

#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/FloatSplitUtil.h"
#include "game/MTRandom.h"

void ScaleVec4(f32 *dest, f32 *src, f32 scale);
f32 MTRandomFloat(void);

/* Same generator, masked to [0, 0x7FFF] (was fn_8014126C, ~71 call sites
 * project-wide) - matches the classic RAND_MAX=0x7FFF convention. Shares
 * state with MTRandom: calling either one advances the same sequence. */
s32 MTRandomSmall(void);

/* Standard Mersenne Twister (MT19937), bundled directly into the game's
 * own code - confirmed via disasm, and confirmed NOT to be MSL's real
 * `rand()`/`srand()` (checked against the reference decomps' actual
 * MSL_C/MSL_Common/rand.c, a trivial LCG). See src/game/MTRandom.c for the
 * full implementation and citation. */
/* Real 32-bit output (was fn_80141454, ~97 call sites project-wide). */
u32 MTRandom(void);

/* Real explicit seed-setter (was fn_80141634) - called exactly once, from
 * MainLoop.c, with a hardcoded literal seed. Not time-randomized by
 * itself; see SeedNewGameRandomOrder (game/NewGameSetup.c) for the
 * real "spin forward using OSGetTime" entropy technique used elsewhere. */
void MTSeed(u32 seed);

f32 SplitFloatToInt(s32 *intPart, f32 x);
f32 SplitFloatToFloat(f32 *intPart, f32 x);
f32 Fmodf(f32 x, f32 y);

#endif
