#ifndef GAME_PATHACTOREXTRADATA_H
#define GAME_PATHACTOREXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData of an actor that follows the points of a shape (see
 * FindNearestShapePoint). Only the field that function reads is named. */
typedef struct PathActorExtraData {
    u8 pad00[0x28];
    f32 scale;   /* 0x28: scales the shape's points, and the reach of the nearest-point search */
} PathActorExtraData;

#endif
