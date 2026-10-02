#ifndef GAME_APPROACHVALUE_H
#define GAME_APPROACHVALUE_H

#include <dolphin/types.h>

/* A value that eases toward a target (TickApproachIntegratorWidget): each
 * tick it closes `rate` of the remaining distance, and snaps to the target
 * once it is within `threshold`. */
typedef struct ApproachValue {
    f32 current;   /* 0x00: where it is now */
    f32 target;    /* 0x04 */
    f32 rate;      /* 0x08: the fraction of the distance closed each tick */
    f32 threshold; /* 0x0C */
} ApproachValue;

#endif
