#ifndef GAME_SKINBOUNDSSEED_H
#define GAME_SKINBOUNDSSEED_H

#include <dolphin/types.h>

/* The empty box the skinning code folds vertices into: {-FLT_MAX, -FLT_MAX}
 * seeds the running maximum and {FLT_MAX, FLT_MAX} the minimum. It lives in
 * .sdata; declaring the section lets MWCC address the 16-byte array as
 * small data (`li rN, g_skinBoundsSeed@sda21`), as retail does. */
#ifdef __MWERKS__
__declspec(section ".sdata")
#endif
extern f32 g_skinBoundsSeed[4];

#endif
