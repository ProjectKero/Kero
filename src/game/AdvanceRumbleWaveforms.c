#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/AdvanceRumbleWaveforms.h"

/* 4-entry "vibration waveform" callback table, hard-confirmed against
 * orig/GKREB2's real DOL bytes at 0x80261AE8 (still living in an
 * unclaimed auto .data blob - not independently landed as its own
 * object here, only referenced by address): table[0]=RumbleWaveformRamp,
 * table[1]=ComputeVibrationWaveformEntry1, table[2]=RumbleWaveformDecay, table[3]=ComputeVibrationWaveformEntry3.
 * The waveform-index field (channel +0x4 bits 1-7) is 1-based - index
 * N selects table[N-1] - matching this function's own `idx*4 - 4`
 * byte-offset addressing below (m2c's original guess, later confirmed
 * correct via the DOL read). game/InitRumbleChannelPattern.c hardcodes index 1
 * (table[0] = RumbleWaveformRamp) as its one fixed startup pattern. */
extern void (*g_rumbleWaveformSteps[4])(void *, f32);

/**
 * @note Address: 0x8013F894
 * @note Size: 0x90
 * @note Match: 100% (fuzzy)
 *
 * Per-frame "advance the vibration waveform" driver: for each of the 4
 * channels in `a` (game/InitRumbleChannelPattern.c's own array), if a
 * waveform is selected (+0x4 bits 1-7 non-zero), calls the matching table
 * entry with `(channel+4, dt)` - the channel struct's OWN +0x4 origin, one
 * word past the "flags" byte the index itself came from (matches ground-truth
 * disasm: `addi r3, r30, 0x4` computed unconditionally before the `beq` test,
 * not the table-lookup pointer `temp_r4` m2c's own first-cut guessed). See
 * g_rumbleWaveformSteps's own comment above for the table contents/indexing scheme.
 *
 * `idx` is declared `u8`, not `u32` - even though it's already masked to
 * 0-127 via `& 0x7F` so the VALUE is identical either way, MWCC only emits
 * retail's real `clrlslwi` (clear-then-shift) instead of a plain `slwi` when
 * the local is declared byte-width.
 */
void AdvanceRumbleWaveforms(void *a, f32 dt) {
    void *elem;
    s32 i;
    u8 idx;

    if (a) {
        elem = a;
        i = 0;
        do {
            idx = (M2C_FIELD(elem, u8 *, 4) >> 1U) & 0x7F;
            if (idx != 0) {
                M2C_FIELD((u8 *) g_rumbleWaveformSteps + idx * 4, void (**)(void *, f32), -4)((u8 *) elem + 4, dt);
            }
            i += 1;
            elem = (u8 *) elem + 0x24;
        } while (i < 4);
    }
}
