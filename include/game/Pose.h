#ifndef GAME_POSE_H
#define GAME_POSE_H

#include <dolphin/types.h>
#include <dolphin/vec.h>

/* A 3x3 rotation matrix followed by a separate 3-float translation - NOT
 * a standard Dolphin row-major Mtx (which interleaves a 4th translation
 * column into each row instead). Confirmed via game/salApplyMatrix.c's own
 * point-transform math: out = rot * point + pos. */
typedef struct Pose {
    f32 rot[3][3];
    Vec pos;
} Pose;

#endif
