#ifndef GAME_SHAPEJITTERSTATE_H
#define GAME_SHAPEJITTERSTATE_H

#include <dolphin/types.h>

/* The extra data of the node DrawJitteredShapePrimitive draws for; only the
 * wave clock is modeled. */
typedef struct ShapeJitterState {
    u8 pad00[0x3C];
    f32 time; /* 0x3C: the clock the texture coordinate jitter follows */
} ShapeJitterState;

#endif
