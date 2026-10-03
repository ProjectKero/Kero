#ifndef GAME_EMPTYBOUNDSSEED_H
#define GAME_EMPTYBOUNDSSEED_H

#include <dolphin/types.h>

/* The empty box the skinning and particle code fold points into (ActorAlloc,
 * BlendVertexSkinningWeights, StepParticleTask): {-FLT_MAX, -FLT_MAX}
 * seeds the running maximum and {FLT_MAX, FLT_MAX} the minimum. It lives in
 * .sdata; declaring the section lets MWCC address the 16-byte array as
 * small data (`li rN, g_emptyBoundsSeed@sda21`), as retail does. */
#ifdef __MWERKS__
__declspec(section ".sdata")
#endif
extern f32 g_emptyBoundsSeed[4];

#endif
