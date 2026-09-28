#ifndef GAME_ANIMSKELETON_H
#define GAME_ANIMSKELETON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One keyframe of a bone's animation track: a position (1024 = 1.0), the
 * frame it applies from, and a rotation quaternion (16384 = 1.0). */
typedef struct AnimKeyframe {
    s16 pos[3]; /* 0x0 */
    u16 time;   /* 0x6 */
    s16 rot[4]; /* 0x8 */
} AnimKeyframe; /* size 0x10 */

/* One animation of a skeleton; GetAnimChannelDuration reads its length. */
typedef struct AnimChannelDesc {
    u8 unk0[4];
    s32 duration; /* 0x04: compared against the running frame timer */
    u8 unk8[0x18];
} AnimChannelDesc; /* size 0x20 */

/* One bone's track for one animation. */
typedef struct AnimBoneTrack {
    Mtx44 mtx;            /* 0x00: the track's base matrix, axis-swapped */
    s32 keyCount;         /* 0x40 */
    AnimKeyframe *keys;   /* 0x44: into the skeleton data, NULL without keys */
    u8 unk48[8];
} AnimBoneTrack; /* size 0x50 */

typedef struct AnimBone {
    s16 childCount;             /* 0x00 */
    s16 trackCount;             /* 0x02: the skeleton's animCount */
    struct AnimBone *parent;    /* 0x04: NULL for a root */
    struct AnimBone **children; /* 0x08: into the skeleton data */
    u8 unkC[4];
    Mtx44 mtx;                  /* 0x10 */
    AnimBoneTrack *tracks;      /* 0x50: one per animation */
    u8 unk54[0xC];
} AnimBone; /* size 0x60 */

/* The animated bone hierarchy built from a model's skeleton data (the
 * "channelSet" EvaluateAnimChannel and friends take). */
typedef struct AnimSkeleton {
    s16 rootCount;          /* 0x00: bones without a valid parent */
    s16 animCount;          /* 0x02 */
    AnimBone *root;         /* 0x04: the last root bone */
    u16 unk8;               /* 0x08: set to 1 when built */
    u16 boneCount;          /* 0x0A */
    AnimBone *bones;        /* 0x0C: heap-owned */
    AnimChannelDesc *anims; /* 0x10: into the skeleton data */
    AnimBoneTrack *tracks;  /* 0x14: heap-owned, boneCount * animCount */
    s32 cachedAnim;         /* 0x18: the (anim, time) EvaluateAnimChannel last */
    u32 cachedTime;         /* 0x1C: evaluated; -1 forces a re-evaluation */
} AnimSkeleton; /* size 0x20 */

/* The raw skeleton data a skeleton is built from. After `anims` come
 * `boneCount` AnimBoneDescs, each followed by `animCount` AnimTrackDescs. */
typedef struct AnimSkeletonData {
    u8 unk0[4];
    s32 boneCount;             /* 0x04 */
    s32 animCount;             /* 0x08 */
    u8 unkC[4];
    AnimChannelDesc anims[1];  /* 0x10: really `animCount` */
} AnimSkeletonData;

/* A bone's entry in the skeleton data, padded to a multiple of 0x10 bytes. */
typedef struct AnimBoneDesc {
    s32 parentIndex;    /* 0x0: -1 (or out of range) for a root */
    s32 childCount;     /* 0x4 */
    AnimBone *children[1]; /* 0x8: really `childCount` bone indices, turned
                            * into AnimBone pointers in place */
} AnimBoneDesc;

/* A bone's track for one animation in the skeleton data, followed by its
 * `keyCount` AnimKeyframes. */
typedef struct AnimTrackDesc {
    s32 keyCount; /* 0x00 */
    u8 unk4[0xC];
    Mtx44 mtx;    /* 0x10 */
} AnimTrackDesc; /* size 0x50 */

void *BuildAnimSkeleton(AnimSkeleton *skeleton, AnimSkeletonData *data);
void FreeAnimSkeleton(AnimSkeleton *skeleton);

#endif
