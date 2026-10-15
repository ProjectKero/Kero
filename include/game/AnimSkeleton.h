#ifndef GAME_ANIMSKELETON_H
#define GAME_ANIMSKELETON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/AlignedQuaternion.h"

/* One keyframe of a bone's animation track: a position (1024 = 1.0), the
 * frame it applies from, and a rotation quaternion (16384 = 1.0). */
typedef struct AnimKeyframe {
    s16 pos[3]; /* 0x0 */
    u16 time;   /* 0x6 */
    s16 rot[4]; /* 0x8 */
} AnimKeyframe; /* size 0x10 */

/* One animation of a skeleton; GetAnimChannelDuration reads its length. */
typedef struct AnimChannelDesc {
    u32 flags;    /* 0x00: bit 0 poses the bones through PoseAnimBoneTree
                   * rather than SampleAnimBoneTree */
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
    Mtx44Ptr adjustMtx;         /* 0x0C: an extra model-space transform
                                 * PoseAnimBoneTree applies to the bone's
                                 * local pose; NULL for none */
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
    u32 cachedAnim;         /* 0x18: the (anim, time) last evaluated or posed; */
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

void EvaluateAnimChannel(AnimSkeleton *skeleton, s32 anim, u32 time);

Vec *CacheAnimChannelOrigin(AnimSkeleton *skeleton, s32 anim);

void PoseAnimSkeleton(AnimSkeleton *skeleton, s32 anim, u32 time);

void FreeAnimSkeleton(AnimSkeleton *skeleton);

s32 GetAnimChannelDuration(AnimSkeleton *skeleton, s32 anim);

void SampleAnimBoneTrack(AnimBone *bone, s32 anim, u32 time, Vec *pos, Quaternion *rot);

void PoseAnimBoneTree(AnimBone *bone, s32 anim, u32 time, u32 duration, Mtx44Ptr parentMtx);

void SampleAnimBoneTree(AnimBone *bone, s32 anim, u32 time, u32 duration);

/* The GQRs keyframes are dequantized through: positions as s16 with 10
 * fraction bits, rotations as s16 with 14. */
#define ANIM_GQR_POS 7

#define ANIM_GQR_ROT 6

/* MWCC's plain `inline` emits a global out-of-line copy where one is
 * needed; other compilers need `static inline` to link. */
#ifdef __MWERKS__

#define ANIM_INLINE inline

#else

#define ANIM_INLINE static inline

#endif

/* Out-of-line copy at 0x8012B5A8.
 * @note Match: 100% */
ANIM_INLINE s32 GetAnimBoneChildCount(AnimBone *bone) {
    return bone->childCount;
}

/* Out-of-line copy at 0x8012B5B0.
 * @note Match: 100% */
ANIM_INLINE AnimBone *GetAnimBoneChild(AnimBone *bone, s32 index) {
    return bone->children[index];
}

/* The last keyframe of `track` at or before `time`, else the first.
 * Out-of-line copy at 0x8012B5C0.
 * @note Match: 100% */
ANIM_INLINE AnimKeyframe *FindAnimKeyframe(AnimBoneTrack *track, u32 time) {
    s32 i;

    for (i = track->keyCount - 1; i >= 0; i--) {
        AnimKeyframe *key = &track->keys[i];

        if (time >= key->time) {
            return key;
        }
    }
    return track->keys;
}

/* dst = a.pos + (b.pos - a.pos) * t
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR ANIM_GQR_POS, which only psq_l/psq_st can do. */
PSVEC_INLINE void LerpAnimKeyPos(register Vec *dst, register AnimKeyframe *a, register AnimKeyframe *b,
                                 register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l     axy, 0(a), 0, ANIM_GQR_POS
        psq_l     az, 4(a), 1, ANIM_GQR_POS
        psq_l     bxy, 0(b), 0, ANIM_GQR_POS
        psq_l     bz, 4(b), 1, ANIM_GQR_POS
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 0(dst), 0, 0
        psq_st    bz, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = (a->pos[0] + (b->pos[0] - a->pos[0]) * t) / 1024.0f;
    dst->y = (a->pos[1] + (b->pos[1] - a->pos[1]) * t) / 1024.0f;
    dst->z = (a->pos[2] + (b->pos[2] - a->pos[2]) * t) / 1024.0f;
#endif
}

/* dst = key.pos
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR ANIM_GQR_POS, which only psq_l/psq_st can do. */
PSVEC_INLINE void GetAnimKeyPos(register Vec *dst, register AnimKeyframe *key) {
#ifdef __MWERKS__ // clang-format off
    register f32 z;
    register f32 xy;

    asm {
        psq_l  xy, 0(key), 0, ANIM_GQR_POS
        psq_l  z, 4(key), 1, ANIM_GQR_POS
        psq_st xy, 0(dst), 0, 0
        psq_st z, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = key->pos[0] / 1024.0f;
    dst->y = key->pos[1] / 1024.0f;
    dst->z = key->pos[2] / 1024.0f;
#endif
}

/* dst = key.rot
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR ANIM_GQR_ROT, which only psq_l/psq_st can do. */
PSVEC_INLINE void GetAnimKeyRot(register Quaternion *dst, register AnimKeyframe *key) {
#ifdef __MWERKS__ // clang-format off
    register f32 zw;
    register f32 xy;

    asm {
        psq_l  xy, 8(key), 0, ANIM_GQR_ROT
        psq_l  zw, 12(key), 0, ANIM_GQR_ROT
        psq_st xy, 0(dst), 0, 0
        psq_st zw, 8(dst), 0, 0
    }
#else // clang-format on
    dst->x = key->rot[0] / 16384.0f;
    dst->y = key->rot[1] / 16384.0f;
    dst->z = key->rot[2] / 16384.0f;
    dst->w = key->rot[3] / 16384.0f;
#endif
}

#endif
