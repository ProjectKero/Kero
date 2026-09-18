#include <dolphin/types.h>
#include "game/MaybeGetAnimChannelDuration.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


extern f32 lbl_8029FD50; /* .sdata2 float constant - default/identity fallback value used when a channel has no keyframe data at all */

/* Real backing storage for this global is game/PersistentGameState.c's own
 * `u8 lbl_802975A8[0x18]` (a generic, structurally-unconfirmed .bss scratch
 * blob) - only this function's own 0xC-byte use of its first 3 floats is
 * confirmed here. */
extern u8 lbl_802975A8[0x18];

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
 * MaybeGetAnimChannelDuration/MaybeCacheAnimChannelOrigin index into) at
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
 * `MaybeGetAnimChannelDuration(channelSet, channelIndex)`'s result (here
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
void MaybeEvaluateAnimChannel(void *channelSet, s32 channelIndex, u32 time) {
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
    duration = MaybeGetAnimChannelDuration(channelSet, channelIndex);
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
 * @note Match: 72.24% (fuzzy)
 *
 * Scans channel `channelIndex`'s own keyframe array (same track layout as
 * MaybeEvaluateAnimChannel, fn_8012A8F0 - `*(channelSet+4)` is the shared
 * trackData pointer, `trackData->0x50 + channelIndex*0x50` the per-channel
 * track record, `track->0x40`/`track->0x44` its keyframe count/array)
 * BACKWARD from the last keyframe looking for the first (highest-index)
 * one whose own time field is exactly 0 - i.e. a loop-segment boundary
 * marker, since real keyframe times only reach 0 at the start of an
 * animation loop segment. Falls back to keyframes[0] if none is found
 * (or the channel has no keyframes at all).
 *
 * Unpacks that keyframe's raw fixed-point position (the same 3 x s16,
 * scale 1/1024 fields MaybeEvaluateAnimChannel reads at its own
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
 * NonMatching, 72.24% - the fixed-point decode/cache tail (the GQR7
 * quantized `psq_l`/`psq_st` block above) is now hand-transcribed as
 * inline asm and byte-identical to retail's own instruction sequence
 * (confirmed via full instruction diff - not one mismatch in that
 * block). This was previously left as 3 separate scalar magic-constant
 * int-to-float conversions with no precedent in this codebase for a
 * genuinely non-zero-type quantized `psq_l`/`mtspr GQR7` pair (every
 * other `psq_l` asm block in the project uses plain qr0/type-0) -
 * game/ActorEventHandlerCluster_8002772C.c's own
 * OpAllocTaskAndApplySpawnTemplateInlineQuantized1 (GQR2) supplied the
 * real syntax precedent (plain numeric GQR index, not a named `qrN`
 * register) once found.
 *
 * Remaining gap is entirely in the BACKWARD keyframe-scan loop above
 * the decode (a separate, not-yet-investigated residual): retail
 * builds a `mtctr`/`bdnz` counted loop walking backward through
 * keyframe memory by a running BYTE offset (starting at
 * `(count-1)*0x10`, decrementing by `0x10` each iteration) rather than
 * this code's own `for (i = count-1; i >= 0; i--)` index-based scan,
 * and re-derives the keyframes base pointer fresh from `track+0x44`
 * inside the loop-entry block rather than reusing the already-cached
 * `keyframes` local. Not chased further this pass.
 */
f32 *MaybeCacheAnimChannelOrigin(void *channelSet, s32 channelIndex) {
    u8 *trackData = *(u8 **) ((u8 *) channelSet + 4);
    u8 *tracksBase = *(u8 **) (trackData + 0x50);
    u8 *track = tracksBase + channelIndex * 0x50;
    s32 count = *(s32 *) (track + 0x40);
    u8 *keyframes = *(u8 **) (track + 0x44);
    u8 *found = keyframes;
    s32 i;

    for (i = count - 1; i >= 0; i--) {
        u8 *kf = keyframes + i * 0x10;
        if (*(u16 *) (kf + 6) == 0) {
            found = kf;
            break;
        }
    }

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
