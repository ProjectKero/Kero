#ifndef GAME_RINGEFFECTDATA_H
#define GAME_RINGEFFECTDATA_H

#include <dolphin/types.h>
#include "game/CurveKey.h"

/* One ring's animation: `blend` (0 to 1 over the ring's life) mixes between
 * two shapes, and `fade` (1 = invisible) sets its alpha. */
typedef struct RingCurves {
    PackedCurveKey blend[2];
    PackedCurveKey fade[4];
} RingCurves;

/* The four glow rings drawn by DrawGlowRings. Each shape is
 * {top height, outer radius, bottom height, inner radius}; the curves start
 * at +0x40. */
typedef struct RingEffectData {
    f32 shapes[4][4]; /* 0x00: rings 0-2 share shapes[0]/[1]; ring 3 uses [2]/[3] */
    RingCurves rings[4];
} RingEffectData;

extern RingEffectData lbl_8016BC58;

#endif
