#ifndef GAME_DRAWTIMEDSHAPENODE_H
#define GAME_DRAWTIMEDSHAPENODE_H

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Actor.h"

/* The texture animation of a timed shape node (its Actor
 * extraData). Index 0 is the u axis, 1 the v axis. */
typedef struct ShapeTexAnim {
    /* +0x00 */ f32 waveFreq[2];  /* the scale wave's rate */
    /* +0x08 */ f32 wavePhase[2];
    /* +0x10 */ f32 waveAmp[2];   /* the scale swings between 1 - 2 * amp and 1; 0: no wave */
    /* +0x18 */ f32 scrollRate[2]; /* texture repeats per unit of time; 0: no scroll */
    /* +0x20 */ f32 noiseFreq[2];
    /* +0x28 */ f32 noiseAmp[2];  /* 0, 0: texture coordinates are not jittered */
    /* +0x30 */ s32 texGenMask;   /* bit n: texgen n uses the animated texture matrix */
    /* +0x34 */ s16 *noisyUVs;    /* the jittered texture coordinates, allocated on first draw */
} ShapeTexAnim;

void DrawTimedShapePrimitive(Actor *node, ShapePrimitive *prim, f32 time);
s32 DrawTimedShapeNode(SceneView *view, Actor *node, ShapeTable *table, f32 time);

#endif
