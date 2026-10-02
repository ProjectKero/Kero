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

/* Actor.extraData built by BuildShapePathExtraData (InitCtxSubtypeAndAllocExtraData code
 * 0x36 allocates the block it replaces): the stretches of a shape's path. */
typedef struct PathExtraData {
    u8 pad00[0x1C];
    f32 unk1C;             /* 0x1C */
    u8 pad20[0x30];
    s32 unk50;             /* 0x50: -1 */
    s32 count;             /* 0x54: stretches */
    u8 pad58[4];
    PathStretch stretches[1]; /* 0x5C: really `count` */
} PathExtraData;

#endif
