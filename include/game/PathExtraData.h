#ifndef GAME_PATHEXTRADATA_H
#define GAME_PATHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One stretch of a PathExtraData: its centre, and the point halfway to the
 * next one and its distance. */
typedef struct PathStretch {
    Vec center;    /* 0x00 */
    Vec midpoint;  /* 0x0C: halfway to the next stretch's centre */
    f32 length;    /* 0x18: distance to the next stretch's centre */
} PathStretch;

/* PathExtraData.flags */
#define PATH_FLAG_RIDER_ON 1  /* a rider is on the path */

/* Actor.extraData built by BuildShapePathExtraData (InitCtxSubtypeAndAllocExtraData code
 * 0x36 allocates the block it replaces): the stretches of a shape's path. */
typedef struct PathExtraData {
    u8 pad00[0x14];
    u32 flags;             /* 0x14: PATH_FLAG_* */
    u8 pad18[4];
    f32 radius;            /* 0x1C: how near a stretch the player has to be to grab it */
    f32 speed;             /* 0x20: how fast the rider is carried along */
    f32 pull;              /* 0x24: how hard the rider is pulled back onto the path */
    f32 cooldown;          /* 0x28: seconds until the path can be grabbed again */
    Vec position;          /* 0x2C: the rider's place on the path, moved each step */
    Vec previous;          /* 0x38: where the player was a step ago */
    Vec current;           /* 0x44: where the player is */
    s32 index;             /* 0x50: the stretch the rider is on, -1 for none */
    s32 count;             /* 0x54: stretches */
    u32 sfx;               /* 0x58: the sliding sound's voice, 0 for none */
    PathStretch stretches[1]; /* 0x5C: really `count` */
} PathExtraData;

#endif
