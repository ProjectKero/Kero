#ifndef GAME_CAMERAPATHEXTRA_H
#define GAME_CAMERAPATHEXTRA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* The extra data of the actor a path camera (SCENE_VIEW_PATH_FOLLOW) follows
 * along: a looping Catmull-Rom path through `points`, with the time each
 * segment ends at in `keyTimes`. Only the fields the camera reads are named. */
typedef struct CameraPathExtra {
    u8 pad00[0x1C];
    struct Actor *lookAt;    /* +0x1C: what the camera looks at */
    u8 pad20[2];
    u8 count;                /* +0x22: number of points */
    s8 segment;              /* +0x23: segment it is on; negative when it is not on the path yet */
    u8 pad24[8];
    Vec points[12];          /* +0x2C: `count + 1` of them, the first repeated at the end */
    f32 keyTimes[60];        /* +0xBC: when each segment ends; the last is the loop time */
    f32 time;                /* +0x1AC */
} CameraPathExtra;

#endif
