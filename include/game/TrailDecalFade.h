#ifndef GAME_TRAILDECALFADE_H
#define GAME_TRAILDECALFADE_H

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"

/* The extra data of a trail decal node, from +0x10: a material color that
 * blends between two neighbouring keyframe colors. `kind` is also read
 * through the node's extra data directly (+0x52). */
typedef struct TrailDecalFade {
    u8 pad00[4];
    f32 blend;              /* 0x04: 0 at keyframe `keyIndex`, 1 at the next */
    u8 pad08[0x1C];
    GXColor keys[7];        /* 0x24: the keyframe colors */
    u8 keyIndex;            /* 0x40 */
    u8 pad41;
    u16 kind;               /* 0x42: the texture id of the primitive that gets the blend */
    u16 frames;             /* 0x44: draws so far */
    u8 pad46[2];
    Actor *target;          /* 0x48: its extra data names the texture to bind */
} TrailDecalFade;

typedef struct TrailDecalExtraData {
    u8 pad00[0x10];
    TrailDecalFade fade;    /* 0x10 */
} TrailDecalExtraData;

/* The extra data of the two actors the hook reaches the decal through. */
typedef struct TrailDecalHolderExtraData {
    u8 pad00[0x18];
    Actor *holder;          /* 0x18 */
} TrailDecalHolderExtraData;

typedef struct TrailDecalOwnerExtraData {
    u8 pad00[0xD0];
    Actor *decal;           /* 0xD0 */
} TrailDecalOwnerExtraData;

/* The extra data of the fade's target. */
typedef struct TrailDecalTargetExtraData {
    u8 pad00[0x32];
    s16 texture;            /* 0x32: texture cache index */
} TrailDecalTargetExtraData;

#endif
