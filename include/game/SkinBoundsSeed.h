#ifndef GAME_SKINBOUNDSSEED_H
#define GAME_SKINBOUNDSSEED_H

#include <dolphin/types.h>

/* The empty box the skinning code folds vertices into: {-FLT_MAX, -FLT_MAX}
 * seeds the running maximum and {FLT_MAX, FLT_MAX} the minimum. It lives in
 * .sdata; declaring the section lets MWCC address the 16-byte array as
 * small data (`li rN, lbl_8029C004@sda21`), as retail does. */
#ifdef __MWERKS__
__declspec(section ".sdata")
#endif
extern f32 lbl_8029C004[4];

#endif
