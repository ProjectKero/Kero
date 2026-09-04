#include <dolphin/types.h>
#include "game/MaybeGetAnimChannelDuration.h"

extern f32 lbl_8029FD50; /* .sdata2 float constant - default/identity fallback value used when a channel has no keyframe data at all */

/* fn_80142A94/fn_8014323C are 2 more still-completely-unclaimed helpers
 * (0x178/0x104 bytes respectively) this pass did not chase - out of scope
 * for the 3 keyframe helpers this pass targeted. Their real signatures
 * are NOT independently confirmed: this is a best-effort reconstruction
 * from the 3-4 register/stack values clearly live at each real call site
 * in direct disasm (build/GKREB2/asm/auto_01_8012A628_text.s,
 * 0x8012aac8/0x8012aaf8) - a few MORE registers (a raw keyframe pointer,
 * its raw time) are also live there but not proven to be real trailing
 * parameters rather than incidental leftovers, so they're omitted here. */
extern void fn_80142A94(f32 *outRot, f32 *fromRot, f32 *toRot, f32 ratio);
extern void fn_8014323C(void *dst, f32 *rot);

/**
 * @note Address: 0x8012A8F0
 * @note Size: 0x23C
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
 * fn_8012BF64, game/fn_8012BF64.c, which resets `channelSet->0x1C` to -1
 * itself right after switching to a new channel).
 *
 * Each channel's keyframe track (`trackData->0x50 + channelIndex*0x50`,
 * `->0x40` keyframe count, `->0x44` keyframe array, stride 0x10) holds
 * per-keyframe records of the form `{ s16 pos[3]; u16 time; s16 rot[3];
 * s16 pad; }` - `pos` fixed-point scale 1/1024 (Gekko GQR type 7 scale
 * 10), `rot` scale 1/16384 (GQR type 7 scale 14), both confirmed via the
 * real `mtspr GQR7/GQR6, 0x0A070A07/0x0E070E07` setup and the matching
 * psq_l scale fields in direct disasm.
 *
 * `MaybeGetAnimChannelDuration(channelSet, channelIndex)`'s result (here
 * inlined directly by MWCC rather than reached via `bl` - confirmed
 * instruction-for-instruction identical to that function's own body) is
 * compared against `time`:
 *  - `time >= duration`: "past the end" / hold case. Backward-scans the
 *    keyframe array for the last keyframe whose own time is `<= time`
 *    (clamping to keyframe 0 if none qualifies) and copies its raw
 *    pos/rot straight through, unpacked to floats but NOT interpolated,
 *    then forwards `rot` to fn_8014323C.
 *  - `time < duration`: normal case. Same backward search for the
 *    bracketing "from" keyframe; if the channel has no keyframe array at
 *    all, both `pos`/`rot` fall back to the shared constant
 *    `lbl_8029FD50`. Otherwise `pos` is linearly interpolated in-line
 *    (the real ps_sub/ps_madds0 lerp, reproduced here as equivalent
 *    plain scalar math - not proven byte-identical, same convention as
 *    game/ShopMenuGrid.c's own inline blend) between the found keyframe
 *    and the next one; `rot` is NOT interpolated here - the found/next
 *    raw rot triples are forwarded BY POINTER to fn_80142A94 (see that
 *    extern's own comment above), whose result is what actually reaches
 *    fn_8014323C.
 *
 * Finally `fn_8014323C(trackData+0x10, rot)` is called (real 2nd
 * argument/purpose unconfirmed - presumably a rot-to-matrix-or-quaternion
 * conversion, out of scope this pass), and `pos` is stored straight into
 * `trackData`'s own +0x40/+0x44/+0x48 fields - the same 3 fields
 * fn_8012BF64 reads back out as this channel's current blended position.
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
    } else if (keyframes == NULL) {
        /* no keyframe data at all - default identity-ish fallback */
        pos[0] = pos[1] = pos[2] = lbl_8029FD50;
        rot[0] = rot[1] = rot[2] = rot[3] = lbl_8029FD50;
    } else {
        u8 *next = found + 0x10;
        u16 foundTime = *(u16 *) (found + 6);
        u16 nextTime = *(u16 *) (next + 6);
        f32 ratio = (f32) (time - foundTime) / (f32) (nextTime - foundTime);
        f32 foundPos[3], nextPos[3], foundRot[3], nextRot[3];
        s32 j;

        for (j = 0; j < 3; j++) {
            foundPos[j] = (f32) *(s16 *) (found + j * 2) * (1.0f / 1024.0f);
            nextPos[j] = (f32) *(s16 *) (next + j * 2) * (1.0f / 1024.0f);
            pos[j] = (nextPos[j] - foundPos[j]) * ratio + foundPos[j];

            foundRot[j] = (f32) *(s16 *) (found + 0x8 + j * 2) * (1.0f / 16384.0f);
            nextRot[j] = (f32) *(s16 *) (next + 0x8 + j * 2) * (1.0f / 16384.0f);
        }

        fn_80142A94(rot, foundRot, nextRot, ratio);
    }

    fn_8014323C(trackData + 0x10, rot);
    *(f32 *) (trackData + 0x40) = pos[0];
    *(f32 *) (trackData + 0x44) = pos[1];
    *(f32 *) (trackData + 0x48) = pos[2];
}
