#include <dolphin/types.h>
#include "game/AdvanceRumbleWaveforms.h"
#include "game/RumbleWaveforms.h"

/**
 * @note Address: 0x8013F894
 * @note Size: 0x90
 * @note Match: 100.00% (fuzzy)
 *
 * Per-frame "advance the vibration waveform" driver: for each of the 4
 * channels in `a` (game/InitRumbleChannelPattern.c's own array), if a
 * waveform is selected (+0x4 bits 1-7 non-zero), calls the matching table
 * entry with `(channel+4, dt)` - the channel struct's OWN +0x4 origin, one
 * word past the "flags" byte the index itself came from (matches ground-truth
 * disasm: `addi r3, r30, 0x4` computed unconditionally before the `beq` test,
 * not the table-lookup pointer `temp_r4` m2c's own first-cut guessed).
 * `idx` is declared `u8`, not `u32` - even though it's already masked to
 * 0-127 via `& 0x7F` so the VALUE is identical either way, MWCC only emits
 * retail's real `clrlslwi` (clear-then-shift) instead of a plain `slwi` when
 * the local is declared byte-width.
 */
void AdvanceRumbleWaveforms(PadRumbleTable *table, f32 dt) {
    s32 i;
    u8 kind;

    if (table) {
        i = 0;
        do {
            VibrationWaveformChannel *channel = &table->channels[i];

            kind = channel->flags.kind;
            if (kind != 0) {
                g_rumbleWaveformSteps[kind - 1](channel, dt);
            }
            i += 1;
        } while (i < 4);
    }
}
