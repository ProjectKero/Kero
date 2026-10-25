#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>

#include "game/AlignedMtx44.h"
#include "game/AnimSkeleton.h"
#include "game/PersistentGameState.h"
#include "game/CameraMatrices.h"
#include "doom/z_zone.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PsVec.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "dolphin/mtx.h"
#include "game/AlignedQuaternion.h"

/* GetAnimKeyPos and GetAnimKeyRot written out as statements for
 * SampleAnimBoneTree. As inline calls they are still calls at the second
 * level MWCC inlines SampleAnimBoneTree into itself; retail has the loads
 * inline there. */
#ifdef __MWERKS__ // clang-format off
#define LOAD_ANIM_KEY_POS(dst, key)                                     \
    do {                                                                \
        register Vec *dst_ = (dst);                                     \
        register AnimKeyframe *key_ = (key);                            \
        register f32 xy;                                                \
        register f32 z;                                                 \
        asm { psq_l xy, 0(key_), 0, ANIM_GQR_POS;                       \
              psq_l z, 4(key_), 1, ANIM_GQR_POS;                        \
              psq_st xy, 0(dst_), 0, 0;                                 \
              psq_st z, 8(dst_), 1, 0 }                                 \
    } while (0)
#define LOAD_ANIM_KEY_ROT(dst, key)                                     \
    do {                                                                \
        register Quaternion *dst_ = (dst);                              \
        register AnimKeyframe *key_ = (key);                            \
        register f32 xy;                                                \
        register f32 zw;                                                \
        asm { psq_l xy, 8(key_), 0, ANIM_GQR_ROT;                       \
              psq_l zw, 12(key_), 0, ANIM_GQR_ROT;                      \
              psq_st xy, 0(dst_), 0, 0;                                 \
              psq_st zw, 8(dst_), 0, 0 }                                \
    } while (0)
#else // clang-format on
#define LOAD_ANIM_KEY_POS(dst, key) GetAnimKeyPos(dst, key)
#define LOAD_ANIM_KEY_ROT(dst, key) GetAnimKeyRot(dst, key)
#endif

/* Allocates `count` zeroed bones with identity matrices (NULL if the heap is
 * full). */
static inline AnimBone *AllocAnimBones(s32 count) {
    AnimBone *bone;
    AnimBone *bones = Z_Malloc(count * sizeof(AnimBone));

    if (bones != NULL) {
        s32 i;

        memset(bones, 0, count * sizeof(AnimBone));
        for (bone = bones, i = 0; i < count; i++) {
            Mtx44Identity(bone->mtx);
            bone++;
        }
    }
    return bones;
}

/* Allocates `count` zeroed tracks with identity matrices (NULL if the heap
 * is full). */
static inline AnimBoneTrack *AllocAnimBoneTracks(s32 count) {
    AnimBoneTrack *track;
    AnimBoneTrack *tracks = Z_Malloc(count * sizeof(AnimBoneTrack));

    if (tracks != NULL) {
        s32 i;

        memset(tracks, 0, count * sizeof(AnimBoneTrack));
        for (track = tracks, i = 0; i < count; i++) {
            Mtx44Identity(track->mtx);
            track++;
        }
    }
    return tracks;
}

/* Interpolates between keyframes `a` and `b`: `pos` gets the position
 * lerped by `t`, `from` and `to` the two rotations (for QuatSlerp). One
 * helper with one set of registers and one destination pointer,
 * reassigned per store: that is how retail stores `from` straight through
 * r1 and keeps the rotations in the lerp's registers. */
static inline void LerpAnimKeyframes(Vec *pos, Quaternion *from, Quaternion *to, register AnimKeyframe *a, register AnimKeyframe *b, register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;
    register f32 *dst;

    dst = (f32 *) pos;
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
    dst = (f32 *) from;
    asm {
        psq_l  axy, 8(a), 0, ANIM_GQR_ROT
        psq_l  az, 12(a), 0, ANIM_GQR_ROT
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 0, 0
    }
    dst = (f32 *) to;
    asm {
        psq_l  axy, 8(b), 0, ANIM_GQR_ROT
        psq_l  az, 12(b), 0, ANIM_GQR_ROT
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 0, 0
    }
#else // clang-format on
    LerpAnimKeyPos(pos, a, b, t);
    GetAnimKeyRot(from, a);
    GetAnimKeyRot(to, b);
#endif
}

/* Indexing the bones through an inline call (not `&bones[i]` in place) is
 * what reproduces retail's register assignment. */
static inline AnimBone *GetAnimBone(AnimBone *bones, s32 index) {
    return bones + index;
}

/**
 * @note Address: 0x8012B138
 * @note Size: 0x470
 * @note Match: 99.79% (fuzzy) 11 (objcmp) 11 (rawdiff) equivalent
 *
 * Poses `bone` and every bone below it for animation `anim` at frame
 * `time`: from `time` = `duration` on, each bone holds its last keyframe
 * at or before `time`; before that, its track is sampled between
 * keyframes (SampleAnimBoneTrack). The rotation fills the bone's matrix
 * and the position its translation row. MWCC inlines this function into
 * itself two levels deep.
 *
 * With SampleAnimBoneTrack inline (and its lerp written out), every level
 * has retail's calls and inline loads.
 *
 * NonMatching: register numbering only.
 */
void SampleAnimBoneTree(AnimBone *bone, s32 anim, u32 time, u32 duration) {
    Vec pos;
    AlignedQuaternion rot;
    s32 i;

    if (time >= duration) {
        AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

        LOAD_ANIM_KEY_POS(&pos, key);
        LOAD_ANIM_KEY_ROT(&rot, key);
    } else {
        SampleAnimBoneTrack(bone, anim, time, &pos, &rot);
    }
    QuatToMtx44(bone->mtx, &rot);
    bone->mtx[3][0] = pos.x;
    bone->mtx[3][1] = pos.y;
    bone->mtx[3][2] = pos.z;
    for (i = 0; i < GetAnimBoneChildCount(bone); i++) {
        SampleAnimBoneTree(GetAnimBoneChild(bone, i), anim, time, duration);
    }
}

/**
 * @note Address: 0x8012AE94
 * @note Size: 0x2A4
 * @note Match: 100%
 *
 * Poses `bone` and every bone below it for animation `anim` at frame
 * `time`, like SampleAnimBoneTree, but also applies each bone's
 * `adjustMtx` (conjugated into its parent's space when there is a parent)
 * and concatenates each bone's matrix with its parent's, so the bones end
 * up in model space. `parentMtx` is NULL for the root. The sampling is
 * written out as in EvaluateAnimChannel; calling SampleAnimBoneTrack makes
 * the function small enough for MWCC to inline it into itself, which
 * retail doesn't.
 */
void PoseAnimBoneTree(AnimBone *bone, s32 anim, u32 time, u32 duration, Mtx44Ptr parentMtx) {
    Vec pos;
    AlignedQuaternion rot;
    AlignedMtx44 adjust;
    AlignedMtx44 parentInv;
    s32 i;

    if (time >= duration) {
        AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

        GetAnimKeyPos(&pos, key);
        GetAnimKeyRot(&rot, key);
    } else {
        AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

        if (key != NULL) {
            f32 t = (time - key->time) / (f32) (key[1].time - key->time);
            AlignedQuaternion to;
            AlignedQuaternion from;

            LerpAnimKeyframes(&pos, &from, &to, key, &key[1], t);
            QuatSlerp(&rot, &from, &to, t);
        } else {
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            rot.w = 0.0f;
            rot.z = 0.0f;
            rot.y = 0.0f;
            rot.x = 0.0f;
        }
    }
    QuatToMtx44(bone->mtx, &rot);
    if (bone->adjustMtx != NULL) {
        if (parentMtx != NULL) {
            InverseAffineMtx44(parentInv.m, parentMtx);
            ConcatMtx44(adjust.m, parentMtx, bone->adjustMtx);
            ConcatMtx44(adjust.m, adjust.m, parentInv.m);
            ConcatMtx44(bone->mtx, bone->mtx, adjust.m);
        } else {
            ConcatMtx44(bone->mtx, bone->adjustMtx, bone->mtx);
        }
    }
    bone->mtx[3][0] = pos.x;
    bone->mtx[3][1] = pos.y;
    bone->mtx[3][2] = pos.z;
    if (parentMtx != NULL) {
        ConcatMtx44(bone->mtx, bone->mtx, parentMtx);
    }
    for (i = 0; i < GetAnimBoneChildCount(bone); i++) {
        PoseAnimBoneTree(GetAnimBoneChild(bone, i), anim, time, duration, bone->mtx);
    }
}

/* LerpAnimKeyframes written out as statements, for SampleAnimBoneTrack: as
 * the inline call its registers come out in another order, and at the
 * second level SampleAnimBoneTree inlines it at, it is still a call. */
#ifdef __MWERKS__ // clang-format off
#define LERP_ANIM_KEYFRAMES(pos, from, to, keyA, keyB, tv)               \
    do {                                                                \
        register AnimKeyframe *a_ = (keyA);                             \
        register AnimKeyframe *b_ = (keyB);                             \
        register f32 t_ = (tv);                                         \
        register f32 axy;                                               \
        register f32 az;                                                \
        register f32 bxy;                                               \
        register f32 bz;                                                \
        register f32 *dst_;                                             \
        dst_ = (f32 *) (pos);                                           \
        asm { psq_l axy, 0(a_), 0, ANIM_GQR_POS;                        \
              psq_l az, 4(a_), 1, ANIM_GQR_POS;                         \
              psq_l bxy, 0(b_), 0, ANIM_GQR_POS;                        \
              psq_l bz, 4(b_), 1, ANIM_GQR_POS;                         \
              ps_sub bxy, bxy, axy;                                     \
              ps_sub bz, bz, az;                                        \
              ps_madds0 bxy, bxy, t_, axy;                              \
              ps_madds0 bz, bz, t_, az;                                 \
              psq_st bxy, 0(dst_), 0, 0;                                \
              psq_st bz, 8(dst_), 1, 0 }                                \
        dst_ = (f32 *) (from);                                          \
        asm { psq_l axy, 8(a_), 0, ANIM_GQR_ROT;                        \
              psq_l az, 12(a_), 0, ANIM_GQR_ROT;                        \
              psq_st axy, 0(dst_), 0, 0;                                \
              psq_st az, 8(dst_), 0, 0 }                                \
        dst_ = (f32 *) (to);                                            \
        asm { psq_l axy, 8(b_), 0, ANIM_GQR_ROT;                        \
              psq_l az, 12(b_), 0, ANIM_GQR_ROT;                        \
              psq_st axy, 0(dst_), 0, 0;                                \
              psq_st az, 8(dst_), 0, 0 }                                \
    } while (0)
#else // clang-format on
#define LERP_ANIM_KEYFRAMES(pos, from, to, keyA, keyB, tv) LerpAnimKeyframes(pos, from, to, keyA, keyB, tv)
#endif

/**
 * @note Address: 0x8012AD58
 * @note Size: 0x13C
 * @note Match: 100%
 *
 * Samples `bone`'s track for animation `anim` at frame `time`: the
 * position lerped and the rotation slerped between the keyframe at or
 * before `time` and the next one, or both zero when the track has no
 * keyframes.
 *
 * The lerp is written out (LERP_ANIM_KEYFRAMES), which gives retail's
 * registers; that makes the function too big for -inline auto, and the
 * explicit `inline` keeps it inlined into SampleAnimBoneTree, as retail is.
 */
inline void SampleAnimBoneTrack(AnimBone *bone, s32 anim, u32 time, Vec *pos, Quaternion *rot) {
    AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

    if (key != NULL) {
        f32 t = (time - key->time) / (f32) (key[1].time - key->time);
        AlignedQuaternion from;
        AlignedQuaternion to;

        LERP_ANIM_KEYFRAMES(pos, &from, &to, key, &key[1], t);
        QuatSlerp(rot, &from, &to, t);
    } else {
        /* Inline copy of SplatVec: calling it changes this function's code. */
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        rot->w = 0.0f;
        rot->z = 0.0f;
        rot->y = 0.0f;
        rot->x = 0.0f;
    }
}

/**
 * @note Address: 0x8012AD28
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Returns animation `anim`'s duration in frames, or 0 when `skeleton` has
 * no such animation.
 */
s32 GetAnimChannelDuration(AnimSkeleton *skeleton, s32 anim) {
    if (anim < 0 || anim >= skeleton->animCount) {
        return 0;
    }
    return skeleton->anims[anim].duration;
}

/**
 * @note Address: 0x8012AC68
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Tears down a skeleton BuildAnimSkeleton built: clears every bone and
 * frees the heap-owned bone and track arrays, then zeroes the counts and
 * the pointers into the skeleton data. `tracks` is cleared twice per bone
 * in retail.
 */
void FreeAnimSkeleton(AnimSkeleton *skeleton) {
    AnimBone *bone;
    s32 i;

    if (skeleton->bones != NULL) {
        for (i = 0; i < skeleton->boneCount; i++) {
            bone = GetAnimBone(skeleton->bones, i);
            bone->trackCount = 0;
            bone->tracks = NULL;
            bone->childCount = 0;
            bone->parent = NULL;
            bone->children = NULL;
            bone->tracks = NULL;
        }
        Z_Free(skeleton->bones);
    }

    FREE_IF_USED(skeleton->tracks);

    skeleton->boneCount = 0;
    skeleton->bones = NULL;
    skeleton->animCount = 0;
    skeleton->anims = NULL;
}

/**
 * @note Address: 0x8012ABA0
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Poses `skeleton`'s bones for animation `anim` at frame `time`, unless
 * that pose is the cached one. Sets up the GQRs the keyframe loads
 * dequantize through.
 */
void PoseAnimSkeleton(AnimSkeleton *skeleton, s32 anim, u32 time) {
    u32 duration;
    u32 flags;

    SetGQR7(PSVEC_GQR7_FIXED10);
    SetGQR6(PSVEC_GQR6_FIXED14);
    if (skeleton->cachedAnim != anim || skeleton->cachedTime != time) {
        if (anim < 0 || anim >= skeleton->animCount) {
            duration = 0;
        } else {
            duration = skeleton->anims[anim].duration;
        }
        skeleton->cachedAnim = anim;
        skeleton->cachedTime = time;
        if (anim < 0 || anim >= skeleton->animCount) {
            flags = 0;
        } else {
            flags = skeleton->anims[anim].flags;
        }
        if (flags & 1) {
            PoseAnimBoneTree(skeleton->root, anim, time, duration, NULL);
        } else {
            SampleAnimBoneTree(skeleton->root, anim, time, duration);
        }
    }
}

/**
 * @note Address: 0x8012AB2C
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Returns the position of the root bone's last keyframe at frame 0 of
 * animation `anim` (the loop's start), kept in g_animChannelOrigin.
 */
Vec *CacheAnimChannelOrigin(AnimSkeleton *skeleton, s32 anim) {
    AnimKeyframe *key = FindAnimKeyframe(&skeleton->root->tracks[anim], 0);
    Vec *origin = &g_animChannelOrigin;

    SetGQR7(PSVEC_GQR7_FIXED10);
    GetAnimKeyPos(origin, key);
    return origin;
}

/**
 * @note Address: 0x8012A8F0
 * @note Size: 0x23C
 * @note Match: 100%
 *
 * Poses only `skeleton`'s root bone for animation `anim` at frame `time`,
 * unless that pose is the cached one: the same sampling as
 * SampleAnimBoneTree, without the children. Callers read the root's
 * translation back as the animation's root motion. The sampling is written
 * out here rather than calling SampleAnimBoneTrack, which comes later in
 * the file.
 */
void EvaluateAnimChannel(AnimSkeleton *skeleton, s32 anim, u32 time) {
    AnimBone *bone = skeleton->root;
    Vec pos;
    AlignedQuaternion rot;
    u32 duration;
    u32 gqr;

    if (skeleton->cachedAnim != anim || skeleton->cachedTime != time) {
        if (anim < 0 || anim >= skeleton->animCount) {
            duration = 0;
        } else {
            duration = skeleton->anims[anim].duration;
        }
        gqr = PSVEC_GQR7_FIXED10;
        SetGQR7(gqr);
        gqr = PSVEC_GQR6_FIXED14;
        SetGQR6(gqr);
        if (time >= duration) {
            AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

            GetAnimKeyPos(&pos, key);
            GetAnimKeyRot(&rot, key);
        } else {
            AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

            if (key != NULL) {
                f32 t = (time - key->time) / (f32) (key[1].time - key->time);
                AlignedQuaternion to;
                AlignedQuaternion from;

                LerpAnimKeyframes(&pos, &from, &to, key, &key[1], t);
                QuatSlerp(&rot, &from, &to, t);
            } else {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                rot.w = 0.0f;
                rot.z = 0.0f;
                rot.y = 0.0f;
                rot.x = 0.0f;
            }
        }
        QuatToMtx44(bone->mtx, &rot);
        bone->mtx[3][0] = pos.x;
        bone->mtx[3][1] = pos.y;
        bone->mtx[3][2] = pos.z;
    }
}

/* The root is the last bone with no parent. */
static inline void FindAnimSkeletonRoot(AnimSkeleton *skeleton) {
    s32 i;

    for (i = 0; i < skeleton->boneCount; i++) {
        if (skeleton->bones[i].parent == NULL) {
            skeleton->root = &skeleton->bones[i];
        }
    }
}

/**
 * @note Address: 0x8012A628
 * @note Size: 0x2C8
 * @note Match: 99.38% (fuzzy) 18 (objcmp) 18 (rawdiff) equivalent
 *
 * Builds `skeleton` from the skeleton data `data`: allocates its bones and
 * a track per bone per animation (each matrix starting as identity), links
 * each bone to its parent and children (turning the data's child indices
 * into bone pointers in place), gives each track its keyframes and its base
 * matrix with the Y and Z axes swapped, and counts the root bones, keeping
 * the last one as `root`. Returns `data`, which the skeleton points into.
 *
 * NonMatching: register numbering only.
 */
void *BuildAnimSkeleton(AnimSkeleton *skeleton, AnimSkeletonData *data) {
    AlignedMtx44 axisSwap;
    AnimBone *bones;
    AnimBoneTrack *tracks;
    s32 j;
    s32 i;
    u8 *cursor;

    Mtx44Identity(axisSwap.m);
    axisSwap.m[1][1] = axisSwap.m[2][2] = 0.0f;
    axisSwap.m[1][2] = axisSwap.m[2][1] = 1.0f;

    skeleton->animCount = data->animCount;
    skeleton->anims = data->anims;
    skeleton->boneCount = data->boneCount;

    bones = AllocAnimBones(skeleton->boneCount);
    skeleton->bones = bones;
    tracks = AllocAnimBoneTracks(skeleton->boneCount * skeleton->animCount);
    skeleton->tracks = tracks;

    skeleton->rootCount = 0;
    cursor = (u8 *) &skeleton->anims[skeleton->animCount];
    for (i = 0; i < skeleton->boneCount; i++) {
        AnimBone *bone = &skeleton->bones[i];
        AnimBoneDesc *boneDesc = (AnimBoneDesc *) cursor;

        bone->childCount = boneDesc->childCount;
        if (boneDesc->parentIndex >= 0 && boneDesc->parentIndex < skeleton->boneCount) {
            bone->parent = &skeleton->bones[boneDesc->parentIndex];
        } else {
            bone->parent = NULL;
            skeleton->rootCount++;
        }
        if (bone->childCount > 0) {
            bone->children = boneDesc->children;
        }
        cursor += (offsetof(AnimBoneDesc, children) + bone->childCount * sizeof(AnimBone *) + 0xF) & ~0xF;

        for (j = 0; j < bone->childCount; j++) {
            bone->children[j] = &skeleton->bones[(s32) bone->children[j]];
        }

        bone->tracks = &skeleton->tracks[i * skeleton->animCount];
        bone->trackCount = skeleton->animCount;
        for (j = 0; j < skeleton->animCount; j++) {
            AnimBoneTrack *track = &bone->tracks[j];
            AnimTrackDesc *trackDesc = (AnimTrackDesc *) cursor;

            ConcatMtx44(track->mtx, axisSwap.m, trackDesc->mtx);
            if ((track->keyCount = trackDesc->keyCount) > 0) {
                track->keys = (AnimKeyframe *) (trackDesc + 1);
            }
            cursor += trackDesc->keyCount * sizeof(AnimKeyframe);
            cursor += sizeof(AnimTrackDesc);
        }
    }

    FindAnimSkeletonRoot(skeleton);

    skeleton->cachedTime = -1;
    skeleton->cachedAnim = -1;
    skeleton->unk8 = 1;
    return data;
}
