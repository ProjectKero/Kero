#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"
#include "game/QuatToMtx44.h"

/**
 * @note Address: 0x8012B138
 * @note Size: 0x470
 * @note Match: 45.37% (fuzzy)
 *
 * Poses `bone` and every bone below it for animation `anim` at frame
 * `time`: from `time` = `duration` on, each bone holds its last keyframe
 * at or before `time`; before that, its track is sampled between
 * keyframes (SampleAnimBoneTrack). The rotation fills the bone's matrix
 * and the position its translation row.
 *
 * NonMatching: retail compiles this in one TU with SampleAnimBoneTrack and
 * fn_8012AE94 (0x8012AD58-0x8012B604). There MWCC inlines the recursion
 * two levels deep and, inside those levels, SampleAnimBoneTrack and the
 * keyframe search; the out-of-line copies of the inlined helpers are the
 * functions right after this one (fn_8012B5A8, GetIndirectArrayWord,
 * FindThresholdBucket). With SampleAnimBoneTrack in a file of its own it
 * can only be called. Compiled in one file with SampleAnimBoneTrack, this
 * same body reproduces retail's shape, the second level's extra search
 * counter included.
 */
void SampleAnimBoneTree(AnimBone *bone, s32 anim, u32 time, u32 duration) {
    Vec pos;
    AlignedQuaternion rot;
    s32 i;

    if (time >= duration) {
        AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

        GetAnimKeyPos(&pos, key);
        GetAnimKeyRot(&rot, key);
    } else {
        SampleAnimBoneTrack(bone, anim, time, &pos, &rot);
    }
    QuatToMtx44(bone->mtx, &rot.x);
    bone->mtx[3][0] = pos.x;
    bone->mtx[3][1] = pos.y;
    bone->mtx[3][2] = pos.z;
    for (i = 0; i < bone->childCount; i++) {
        SampleAnimBoneTree(bone->children[i], anim, time, duration);
    }
}
