#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include "game/AlignedMtx44.h"
#include "game/AnimSkeleton.h"
#include "game/GameHeap.h"
#include "game/GetAnimChannelDuration.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PsVec.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


extern const f32 lbl_8029FD50; /* 0.0f */
extern const f32 lbl_8029FD54; /* 1.0f */

/* Real backing storage for this global is game/PersistentGameState.c's own
 * `u8 lbl_802975A8[0x18]` (a generic, structurally-unconfirmed .bss scratch
 * blob) - only this function's own 0xC-byte use of its first 3 floats is
 * confirmed here. */
extern u8 lbl_802975A8[0x18];

/**
 * @note Address: 0x8012A628
 * @note Size: 0x2C8
 * @note Match: 98.96% (fuzzy)
 *
 * Builds `skeleton` from the skeleton data `data`: allocates its bones and
 * a track per bone per animation (each matrix starting as identity), links
 * each bone to its parent and children (turning the data's child indices
 * into bone pointers in place), gives each track its keyframes and its base
 * matrix with the Y and Z axes swapped, and counts the root bones, keeping
 * the last one as `root`. Returns `data`, which the skeleton points into.
 *
 * NonMatching: register numbering only. Retail keeps the track count and
 * the track array in the same registers as the bone count and bone array,
 * and numbers the bone and track loop counters the other way round.
 */
void *BuildAnimSkeleton(AnimSkeleton *skeleton, AnimSkeletonData *data) {
    AlignedMtx44 axisSwap;
    AnimBone *bones;
    AnimBoneTrack *tracks;
    u8 *cursor;
    s32 count;
    s32 j;
    s32 i;

    Mtx44Identity(axisSwap.m);
    axisSwap.m[1][1] = axisSwap.m[2][2] = lbl_8029FD50;
    axisSwap.m[1][2] = axisSwap.m[2][1] = lbl_8029FD54;

    skeleton->animCount = data->animCount;
    skeleton->anims = data->anims;
    skeleton->boneCount = data->boneCount;

    count = skeleton->boneCount;
    bones = GameHeapAlloc(count * sizeof(AnimBone));
    if (bones != NULL) {
        AnimBone *bone;

        memset(bones, 0, count * sizeof(AnimBone));
        for (bone = bones, i = 0; i < count; i++) {
            Mtx44Identity(bone->mtx);
            bone++;
        }
    }
    skeleton->bones = bones;

    count = skeleton->boneCount * skeleton->animCount;
    tracks = GameHeapAlloc(count * sizeof(AnimBoneTrack));
    if (tracks != NULL) {
        AnimBoneTrack *track;

        memset(tracks, 0, count * sizeof(AnimBoneTrack));
        for (track = tracks, i = 0; i < count; i++) {
            Mtx44Identity(track->mtx);
            track++;
        }
    }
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

    for (i = 0; i < skeleton->boneCount; i++) {
        if (skeleton->bones[i].parent == NULL) {
            skeleton->root = &skeleton->bones[i];
        }
    }

    skeleton->cachedTime = -1;
    skeleton->cachedAnim = -1;
    skeleton->unk8 = 1;
    return data;
}

/**
 * @note Address: 0x8012A8F0
 * @note Size: 0x23C
 * @note Match: 2% (7/325 instructions, rough instruction-diff measure -
 * see the "not proven byte-identical" paragraph below for why: a
 * deliberate scalar-C-for-paired-single-SIMD rewrite, same accepted
 * tradeoff as game/ShopMenuGrid.c's own inline blend and game/
 * BlendVertexSkinningWeights.c's own sibling situation)
 *
 * Evaluates channel `channelIndex` of `channelSet` (the same object
 * GetAnimChannelDuration/CacheAnimChannelOrigin index into) at
 * time `time`, writing the result into the channel's own SHARED
 * trackData object (`*(channelSet+4)`, NOT a per-call output parameter -
 * confirmed via direct disasm: nothing is returned or written through a
 * caller-supplied pointer). `channelSet`'s own +0x18/+0x1C hold a
 * (channelIndex,time) memoization key: if they already match this call's
 * arguments, the function returns immediately without recomputing
 * anything - but neither field is ever WRITTEN anywhere in this
 * function's own body, so that cache is maintained by a caller (see
 * AdvanceAnimTimerAndEvaluate, game/AdvanceAnimTimerAndEvaluate.c, which resets `channelSet->0x1C` to -1
 * itself right after switching to a new channel).
 *
 * Each channel's keyframe track (`trackData->0x50 + channelIndex*0x50`,
 * `->0x40` keyframe count, `->0x44` keyframe array, stride 0x10) holds
 * per-keyframe records of the form `{ s16 pos[3]; u16 time; s16 rot[4]; }`
 * - CONFIRMED via the real retail disasm at this function's own 2 call
 * sites (0x8012aa9c-0x8012aac4: `psq_l ..., 0xc(r6), 0, 6` loads rot.z AND
 * rot.w as one paired-single, GQR6-quantized load) - NOT `s16 rot[3]; s16
 * pad;` as an earlier pass assumed; there is no padding, the 4th `s16` is
 * the quaternion's own `w`. `pos` fixed-point scale 1/1024 (Gekko GQR
 * type 7, scale 10), `rot` scale 1/16384 (GQR type 7^H6, scale 14), both
 * confirmed via the real `mtspr GQR7/GQR6, 0x0A070A07/0x0E070E07` setup
 * and the matching psq_l scale fields in direct disasm.
 *
 * `GetAnimChannelDuration(channelSet, channelIndex)`'s result (here
 * inlined directly by MWCC rather than reached via `bl` - confirmed
 * instruction-for-instruction identical to that function's own body) is
 * compared against `time`:
 *  - `time >= duration`: "past the end" / hold case. Backward-scans the
 *    keyframe array for the last keyframe whose own time is `<= time`
 *    (clamping to keyframe 0 if none qualifies) and copies its raw
 *    pos/rot straight through, unpacked to floats but NOT interpolated,
 *    then forwards the full `rot` quaternion to QuatToMtx44.
 *  - `time < duration`: normal case. Same backward search for the
 *    bracketing "from" keyframe; if the channel has no keyframe array at
 *    all, both `pos`/`rot` fall back to the shared constant
 *    `lbl_8029FD50`. Otherwise `pos` is linearly interpolated in-line
 *    (the real ps_sub/ps_madds0 lerp, reproduced here as equivalent
 *    plain scalar math - not proven byte-identical, same convention as
 *    game/ShopMenuGrid.c's own inline blend) between the found keyframe
 *    and the next one; `rot` is NOT lerped component-wise here - the
 *    found/next raw quaternions are forwarded BY POINTER to QuatSlerp
 *    (was fn_80142A94, see game/QuatSlerp.c - a real spherical linear
 *    interpolation, confirmed via direct disasm of its own body), whose
 *    blended result is what actually reaches QuatToMtx44.
 *
 * Finally `QuatToMtx44(trackData+0x10, rot)` (was fn_8014323C, see
 * game/QuatToMtx44.c - a real quaternion-to-rotation-matrix conversion,
 * confirmed via direct disasm of its own straight-line formula) is
 * called, and `pos` is stored straight into `trackData`'s own
 * +0x40/+0x44/+0x48 fields - the same 3 fields AdvanceAnimTimerAndEvaluate reads back out
 * as this channel's current blended position.
 */
void EvaluateAnimChannel(void *channelSet, s32 channelIndex, u32 time) {
    u8 *trackData;
    s32 duration;
    u8 *tracksBase;
    u8 *track;
    s32 count;
    u8 *keyframes;
    f32 pos[3];
    f32 rot[4];
    u8 *found;
    s32 i;

    if (*(s32 *) ((u8 *) channelSet + 0x18) == channelIndex &&
        *(u32 *) ((u8 *) channelSet + 0x1C) == time) {
        return;
    }

    trackData = *(u8 **) ((u8 *) channelSet + 4);
    duration = GetAnimChannelDuration(channelSet, channelIndex);
    tracksBase = *(u8 **) (trackData + 0x50);
    track = tracksBase + channelIndex * 0x50;
    count = *(s32 *) (track + 0x40);
    keyframes = *(u8 **) (track + 0x44);

    found = keyframes;
    for (i = count - 1; i >= 0; i--) {
        u8 *kf = keyframes + i * 0x10;
        if (time >= *(u16 *) (kf + 6)) {
            found = kf;
            break;
        }
    }

    if (time >= (u32) duration) {
        /* hold case: direct copy, no interpolation */
        pos[0] = (f32) *(s16 *) (found + 0x0) * (1.0f / 1024.0f);
        pos[1] = (f32) *(s16 *) (found + 0x2) * (1.0f / 1024.0f);
        pos[2] = (f32) *(s16 *) (found + 0x4) * (1.0f / 1024.0f);
        rot[0] = (f32) *(s16 *) (found + 0x8) * (1.0f / 16384.0f);
        rot[1] = (f32) *(s16 *) (found + 0xA) * (1.0f / 16384.0f);
        rot[2] = (f32) *(s16 *) (found + 0xC) * (1.0f / 16384.0f);
        rot[3] = (f32) *(s16 *) (found + 0xE) * (1.0f / 16384.0f);
    } else if (keyframes == NULL) {
        /* no keyframe data at all - default identity-ish fallback */
        pos[0] = pos[1] = pos[2] = lbl_8029FD50;
        rot[0] = rot[1] = rot[2] = rot[3] = lbl_8029FD50;
    } else {
        u8 *next = found + 0x10;
        u16 foundTime = *(u16 *) (found + 6);
        u16 nextTime = *(u16 *) (next + 6);
        f32 ratio = (f32) (time - foundTime) / (f32) (nextTime - foundTime);
        f32 foundPos[3], nextPos[3], foundRot[4], nextRot[4];
        s32 j;

        for (j = 0; j < 3; j++) {
            foundPos[j] = (f32) *(s16 *) (found + j * 2) * (1.0f / 1024.0f);
            nextPos[j] = (f32) *(s16 *) (next + j * 2) * (1.0f / 1024.0f);
            pos[j] = (nextPos[j] - foundPos[j]) * ratio + foundPos[j];
        }

        for (j = 0; j < 4; j++) {
            foundRot[j] = (f32) *(s16 *) (found + 0x8 + j * 2) * (1.0f / 16384.0f);
            nextRot[j] = (f32) *(s16 *) (next + 0x8 + j * 2) * (1.0f / 16384.0f);
        }

        QuatSlerp(rot, foundRot, nextRot, ratio);
    }

    QuatToMtx44((f32 (*)[4]) (trackData + 0x10), rot);
    *(f32 *) (trackData + 0x40) = pos[0];
    *(f32 *) (trackData + 0x44) = pos[1];
    *(f32 *) (trackData + 0x48) = pos[2];
}

/**
 * @note Address: 0x8012AB2C
 * @note Size: 0x74
 * @note Match: 98.62% (fuzzy)
 *
 * Scans channel `channelIndex`'s own keyframe array (same track layout as
 * EvaluateAnimChannel, fn_8012A8F0 - `*(channelSet+4)` is the shared
 * trackData pointer, `trackData->0x50 + channelIndex*0x50` the per-channel
 * track record, `track->0x40`/`track->0x44` its keyframe count/array)
 * BACKWARD from the last keyframe looking for the first (highest-index)
 * one whose own time field is exactly 0 - i.e. a loop-segment boundary
 * marker, since real keyframe times only reach 0 at the start of an
 * animation loop segment. Falls back to keyframes[0] if none is found
 * (or the channel has no keyframes at all).
 *
 * Unpacks that keyframe's raw fixed-point position (the same 3 x s16,
 * scale 1/1024 fields EvaluateAnimChannel reads at its own
 * keyframe's +0x0/+0x2/+0x4 - Gekko GQR type 7 scale 10, confirmed via
 * the identical `mtspr GQR7, 0x0A070A07` setup) into 3 floats, caches
 * them into the shared global `lbl_802975A8`, and returns a pointer to
 * that cache.
 *
 * Sole confirmed caller is AdvanceAnimTimerAndEvaluate (game/AdvanceAnimTimerAndEvaluate.c), on the
 * "current segment looped/wrapped" path - it copies this function's
 * 3-float result into its own anim state's +0x94/+0x98/+0x9C "last
 * evaluated position" fields, i.e. re-anchoring the per-frame position-
 * delta tracker to the new loop's start position. Consistent with a
 * root-motion-style looping animation, but not independently proven
 * beyond that one call site. Real struct/field names unconfirmed beyond
 * what's documented above.
 *
 * NonMatching, 91.72% (was 72.24%) - the fixed-point decode/cache tail
 * (the GQR7 quantized `psq_l`/`psq_st` block above) is byte-identical to
 * retail's own instruction sequence. The backward keyframe-scan loop
 * above it now reproduces retail's real shape (a genuine `mtctr`/`bdnz`
 * counted loop walking backward via a running BYTE offset seeded from
 * `(count-1)*0x10`, re-deriving the keyframes base pointer fresh from
 * `track+0x44` every iteration, and falling through to the SAME
 * fresh-reload instruction on both "count was 0" and "loop exhausted
 * without a match" exits - only a genuine mid-loop match skips it,
 * matching retail's real control flow, which was the key structural
 * fix). Small remaining residual is a register-role tiebreak in the
 * trip-count/byte-offset setup (retail reuses one `subic.` instruction's
 * flags for both the loop-entry test and re-deriving the `mtctr` count;
 * this compile computes the `mtctr` count as a separate `addic.` off the
 * same trip-count value) - tried several equivalent loop-guard
 * formulations, this was the closest; not chased further this pass.
 */
f32 *CacheAnimChannelOrigin(void *channelSet, s32 channelIndex) {
    u8 *trackData = *(u8 **) ((u8 *) channelSet + 4);
    u8 *tracksBase = *(u8 **) (trackData + 0x50);
    u8 *track = tracksBase + channelIndex * 0x50;
    s32 count = *(s32 *) (track + 0x40);
    u8 *found;
    s32 i;

    for (i = count - 1; i >= 0; i--) {
        u8 *kf = *(u8 **) (track + 0x44) + i * 0x10;

        if (*(u16 *) (kf + 6) == 0) {
            found = kf;
            goto haveFound;
        }
    }
    found = *(u8 **) (track + 0x44);
haveFound:

    {
        register void *src = found;
        register void *dst = lbl_802975A8;
        register s32 gqr7 = 0xa070a07;
        register f32 ps0, ps1;

#ifdef __MWERKS__ // clang-format off
        ASM {
            mtspr GQR7, gqr7
            psq_l ps0, 0x0(src), 0, 7
            psq_l ps1, 0x4(src), 1, 7
            psq_st ps0, 0x0(dst), 0, 0
            psq_st ps1, 0x8(dst), 1, 0
        }
#endif // clang-format on
    }

    return (f32 *) lbl_802975A8;
}

/**
 * @note Address: 0x8012ABA0
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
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
