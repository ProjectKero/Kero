#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"
#include "game/QuatSlerp.h"

extern const f32 lbl_8029FD50; /* 0.0f */

/**
 * @note Address: 0x8012AD58
 * @note Size: 0x13C
 * @note Match: 97.32% (fuzzy)
 *
 * Samples `bone`'s track for animation `anim` at frame `time`: the
 * position lerped and the rotation slerped between the keyframe at or
 * before `time` and the next one, or both zero when the track has no
 * keyframes.
 *
 * NonMatching: retail compiles this in one TU with SampleAnimBoneTree
 * (0x8012AD58-0x8012B604, .sdata2 pool at 0x8029FD50), so its two
 * int-to-float bias constants are that pool's lbl_8029FD58/lbl_8029FD60
 * rather than this file's own; and retail stores `from` straight through
 * r1 where this build first puts its address in r4.
 */
void SampleAnimBoneTrack(AnimBone *bone, s32 anim, u32 time, Vec *pos, Quaternion *rot) {
    AnimKeyframe *key = FindAnimKeyframe(&bone->tracks[anim], time);

    if (key != NULL) {
        f32 t = (f32) (time - key->time) / (f32) (key[1].time - key->time);
        AlignedQuaternion from;
        AlignedQuaternion to;

        LerpAnimKeyPos(pos, key, &key[1], t);
        GetAnimKeyRot(&from, key);
        GetAnimKeyRot(&to, &key[1]);
        QuatSlerp(&rot->x, &from.x, &to.x, t);
    } else {
        pos->x = lbl_8029FD50;
        pos->y = lbl_8029FD50;
        pos->z = lbl_8029FD50;
        rot->w = lbl_8029FD50;
        rot->z = lbl_8029FD50;
        rot->y = lbl_8029FD50;
        rot->x = lbl_8029FD50;
    }
}
