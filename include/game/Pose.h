#ifndef GAME_POSE_H
#define GAME_POSE_H

#include <dolphin/types.h>
#include <dolphin/vec.h>

/* A 3x3 rotation matrix followed by a separate 3-float translation - NOT
 * a standard Dolphin row-major Mtx (which interleaves a 4th translation
 * column into each row instead). Confirmed via game/fn_8011B0EC.c's own
 * point-transform math: out = rot * point + pos. First confirmed
 * embedding: fn_801190AC's own listener struct has one at +0x50
 * (still-undecompiled, see kero_undecompiled_leads memory) - expect more
 * consumers as more of the codebase lands. */
typedef struct Pose {
    f32 rot[3][3];
    Vec pos;
} Pose;

#endif
