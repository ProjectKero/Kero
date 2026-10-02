#ifndef GAME_SHAPESHIMMERSTATE_H
#define GAME_SHAPESHIMMERSTATE_H

#include <dolphin/types.h>

/* The extra data of the node DrawShimmerShapePrimitive draws for; only the
 * wave clock is modeled. */
typedef struct ShapeShimmerState {
    u8 pad00[0x40];
    f32 clock; /* 0x40: the time the shimmer's wave follows */
} ShapeShimmerState;

#endif
