#ifndef GAME_SHAPEEFFECTEXTRADATA_H
#define GAME_SHAPEEFFECTEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

/* Actor.extraData of a shape effect (0xBC bytes), made by SpawnShapeEffect. Only the
 * fields it sets are named. */
/* The part of the extra data from +0x1C, which the code also reaches through a
 * pointer of its own. */
typedef struct ShapeEffectBody {
    u8 kind;            /* 0x1C: 0, 1 or 2, the kind SpawnShapeEffect was given */
    u8 pad01[3];
    f32 fade;           /* 0x20: kind 2: the timer over 0.2, the strip's alpha as 0-1 */
    f32 lifeTimer;      /* 0x24: seconds left before the actor is released (1.2, 2.5 or 0.2 by kind) */
    f32 scale;          /* 0x28: the scale the actor was made with */
    f32 gap;            /* 0x2C: kind 2: how far the actor is above the ground below it */
    u16 texture[3];     /* 0x30: kind 2: the scene texture ids it shows */
    u8 pad16[2];
    u8 pick;            /* 0x38: kind 2: which of the three textures, 0-2 */
    u8 pad1D[3];
    f32 curve[16];      /* 0x3C: kind 2: a random walk, one step per entry */
    f32 curveRate[16];  /* 0x7C: kind 2: starts at 0 */
} ShapeEffectBody;

typedef struct ShapeEffectExtraData {
    AnimBlendState anim;
    ShapeEffectBody body; /* 0x1C */
} ShapeEffectExtraData;

#endif
