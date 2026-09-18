#include <dolphin/types.h>

/**
 * @note Address: 0x80115824
 * @note Size: 0x48
 * @note Match: 100%
 *
 * TRUE 100% (raw_bytes_match confirmed). Snaps `*current` toward `target`
 * in one shot by 160-unit steps, no bookkeeping/changed-flag (unlike
 * MaybeAccumulateRampFieldChangedBit's 32-unit incremental version) -
 * called from dsp/BuildDspCommandBuffer.c only when a specific per-field
 * "snap" bit (task+0x24, bits 1/2/4) is set, instead of the usual
 * incremental MaybeAccumulateRampFieldChangedBit path. Graduated out of
 * the sweep pile.
 */
void MaybeSnapRampFieldToTarget(u16 *outStep, u16 *current, s16 target) {
    *outStep = (target - (s16) *current) / 160;
    *current += (s16) *outStep * 0xA0;
}
