#ifndef _GAME_GROUNDPLANE
#define _GAME_GROUNDPLANE

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A ground plane: normal . p + d = 0. FindNearestNodeAndCacheResult returns one
 * (as a void *) for the ground under a point. */
typedef struct GroundPlane {
    Vec normal; /* 0x00 */
    f32 d;      /* 0x0C */
} GroundPlane;

#endif
