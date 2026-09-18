#include <dolphin/types.h>

/* Real backing storage for this global is game/PersistentGameState.c's own
 * `u8 lbl_802975A8[0x18]` (a generic, structurally-unconfirmed .bss scratch
 * blob) - only this function's own 0xC-byte use of its first 3 floats is
 * confirmed here. */
extern u8 lbl_802975A8[0x18];

/**
 * @note Address: 0x8012AB2C
 * @note Size: 0x74
 * @note Match: 10% (6/58 instructions, rough instruction-diff measure -
 * see NonMatching note below for why raw byte-percent isn't meaningful
 * here)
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
 * NonMatching (116 vs our 204 bytes): retail decodes all 3 fixed-point
 * fields with a single 2-wide `psq_l ...,qr7`/1-wide `psq_l ...,qr7`
 * pair (the GQR7 quantized-load hardware doing the s16-to-float
 * fixed-point conversion AND the 1/1024 scale in the load itself, then
 * `psq_st`s the result straight into `lbl_802975A8`) instead of the 3
 * separate scalar magic-constant int-to-float conversions this C
 * produces - confirmed via direct disasm diff, not guessed. Not
 * rewritten as hand-transcribed asm this pass: no existing precedent in
 * this codebase uses a genuinely non-zero-type quantized `psq_l` (every
 * other `psq_l`/`psq_st` asm block in the project uses plain qr0/type-0,
 * i.e. no quantization) to crib the exact GQR-type-7/scale-10 register
 * semantics from, and the 3-value decode is small enough that the
 * value-correctness here is not in doubt - a real future lead, not
 * chased further this pass per this project's "don't chase the last %
 * without new understanding" rule.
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

    *(f32 *) (lbl_802975A8 + 0x0) = (f32) *(s16 *) (found + 0x0) * (1.0f / 1024.0f);
    *(f32 *) (lbl_802975A8 + 0x4) = (f32) *(s16 *) (found + 0x2) * (1.0f / 1024.0f);
    *(f32 *) (lbl_802975A8 + 0x8) = (f32) *(s16 *) (found + 0x4) * (1.0f / 1024.0f);
    return (f32 *) lbl_802975A8;
}
