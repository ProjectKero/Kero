#include <dolphin/types.h>
#include <string.h>
#include <dolphin/pad.h>
#include "game/InitPadRumbleChannelTable.h"
#include "doom/z_zone.h"
#include <stddef.h>
#include "game/StepPadRumbleChannels.h"
#include "game/SetRumbleEnabled.h"
#include "game/RumbleWaveforms.h"
#include "game/TrigPoly.h"
#include "game/VibrationWaveformChannel.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/DriveRumbleMotor.h"
#include "game/InitRumbleChannelPattern.h"

/**
 * @note Address: 0x8013FCA0
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Allocates and zeroes a 0x250-byte buffer holding 4 "pad-rumble
 * channel" records (0x24-byte stride, see game/InitRumbleChannelPattern.h),
 * seeding
 * each channel's own +0x0 "mode/slot" byte to its own index (0-3) - the
 * array itself starts 5 bytes into the buffer (buffer+5, +0x29, +0x4D,
 * +0x71). Returns the buffer (later cached by GameBoot's own
 * caller into `g_padRumbleChannels`, the array-base global every
 * InitRumbleChannelPattern/DriveRumbleMotor/AdvanceRumbleWaveforms/SetRumbleEnabled/StepPadRumbleChannels call site
 * project-wide already uses). Also zeroes a local 4-word command buffer
 * and calls PADControlAllMotors(command) to stop all 4 controllers'
 * rumble motors - real boot-time pad-rumble subsystem init.
 */
void *InitPadRumbleChannelTable(void) {
    void *buf = Z_Malloc(0x250);
    u32 command[4];

    if (buf != NULL) {
        memset(buf, 0, 0x250);
        *((u8 *) buf + 5) = 0;
        *((u8 *) buf + 0x29) = 1;
        *((u8 *) buf + 0x4D) = 2;
        *((u8 *) buf + 0x71) = 3;
    }

    memset(command, 0, sizeof(command));
    PADControlAllMotors(command);

    return buf;
}

/* Retail's real codegen for this byte's 2 writes below uses `rlwimi`
 * with a materialized 0 register (an INSERT, not a mask-with-`&=`) -
 * the tell for a real C bitfield write, not manual bit twiddling. */
typedef struct RumbleChannelFlags {
    u8 reserved : 7; /* +0x4, bits 0x02-0x80 - real meaning unconfirmed */
    u8 active : 1;   /* +0x4, bit 0x01 - gates the PADStopMotorHard call below */
} RumbleChannelFlags;

/**
 * @note Address: 0x8013FC1C
 * @note Size: 0x84
 * @note Match: 100%
 *
 * No-op if `channels` is NULL. Otherwise walks the 4-entry, 0x24-byte-stride
 * pad-rumble channel array `channels` (g_padRumbleChannels) and, for each channel `i`: if the channel's own
 * `+0x4` byte has bit 0 set, clears just that bit and calls
 * `PADStopMotorHard(i)`; then unconditionally clears the channel's own
 * `+0x4` byte down to just bit 0.
 */
void StepPadRumbleChannels(void *channels) {
    if (channels != NULL) {
        void *p = channels;
        s32 i;

        for (i = 0; i < 4; i++, p = (u8 *) p + 0x24) {
            RumbleChannelFlags *flags = (RumbleChannelFlags *) ((u8 *) p + 4);

            if (flags->active) {
                flags->active = 0;
                PADStopMotorHard(i);
            }
            flags = (RumbleChannelFlags *) ((u8 *) p + 4);
            flags->reserved = 0;
        }
    }
}

/**
 * @note Address: 0x8013FC14
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Stores `enabled` into `*dest`. Confirmed caller is
 * PicwickState's ExitPicwickState, which passes
 * g_padRumbleChannels's own value as `enabledFlag` (that global is declared `s32`
 * elsewhere in the project but is evidently used as a pointer-valued
 * handle here) and a 1-bit sound-mode flag as `enabled`.
 */
void SetRumbleEnabled(s32 *enabledFlag, s32 enabled) {
    *enabledFlag = enabled;
}

/* The waveform step of each channel kind (VibrationWaveformFlags.kind - 1). */
void (*g_rumbleWaveformSteps[4])(VibrationWaveformChannel *channel, f32 dt) = {
    RumbleWaveformRamp,
    RumbleWaveformPulse,
    RumbleWaveformDecay,
    RumbleWaveformSine,
};

/**
 * @note Address: 0x8013FB74
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Vibration-waveform table entry 0 of 4 (g_rumbleWaveformSteps[0]). Ramps +0x10
 * toward a bound: if the "direction" flag (+0x2) is clear, ramps up by
 * rate +0x14 toward max +0x20 (setting the flag once reached); if set,
 * ramps down by rate +0x18 toward the +0x1C bound, clearing the
 * "active" bit and pinning +0x10 to zero once reached. Quantizes the
 * final +0x10 value to the output byte (+0x3).
 */
void RumbleWaveformRamp(VibrationWaveformChannel *channel, f32 dt) {
    if (channel->direction == 0) {
        channel->value = channel->rateUp * dt + channel->value;
        if (channel->value >= channel->max) {
            channel->direction = 1U;
            channel->value = channel->max;
        }
    } else {
        channel->value = channel->value - channel->rateDown * dt;
        if (channel->value <= channel->bound) {
            channel->flags.kind = 0;
            channel->value = 0.0f;
        }
    }
    channel->output = channel->value;
}

 /* 0.0f */

/**
 * @note Address: 0x8013FAC8
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Vibration-waveform table entry 1 of 4 (g_rumbleWaveformSteps[1]). Ramps +0x10
 * down by rate +0x18 each call; once it drops to/below zero, clears
 * the "active" bit and pins both +0x10 and +0x14 to zero. Otherwise
 * decrements the level (+0x4) by `dt`, and once THAT drops to/below
 * zero, flips a 2-state toggle (+0x2, 0/1) and re-seeds +0x4/+0x14 from
 * one of 2 fixed alternate sub-records at `channel + toggle*4` (+0x8/
 * +0x1C respectively). Quantizes the final +0x14 value to the output
 * byte (+0x3).
 *
 * Residual: a register-preference tie on which register holds
 * `0.0f`, plus an indexed-`lwzx`-vs-immediate-offset-`lfs`
 * addressing-mode difference on the toggle-indexed re-seed reads (a
 * struct-subscript rewrite of that access regressed further, reverted).
 */
void RumbleWaveformPulse(VibrationWaveformChannel *channel, f32 dt) {
    f32 newValue;
    f32 newLevel;

    newValue = channel->value - channel->rateDown * dt;
    channel->value = newValue;
    if (newValue <= 0.0f) {
        channel->value = 0.0f;
        channel->flags.kind = 0;
        channel->rateUp = 0.0f;
    } else {
        newLevel = channel->level - dt;
        channel->level = newLevel;
        if (newLevel <= 0.0f) {
            channel->direction = (channel->direction == 0);
            /* Variable-offset loads (channel + direction*4 + 8 / +0x1C) - not fixed
             * fields, so they stay raw. */
            channel->level = ((f32 *) ((u8 *) channel + 8))[channel->direction];
            channel->rateUp = ((f32 *) ((u8 *) channel + 0x1C))[channel->direction];
        }
    }
    channel->output = channel->rateUp;
}

 /* 0.0f */

/**
 * @note Address: 0x8013F9E8
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Vibration-waveform table entry 2 of 4 (g_rumbleWaveformSteps[2] - see
 * game/AdvanceRumbleWaveforms.c's own doc comment for the table). Decrements the
 * channel's own level (+0x4) by `dt`; once it drops to/below zero, clears the
 * "active" bit and pins +0x10 to zero. Otherwise ramps +0x10 toward a bound:
 * if the "direction" flag (+0x2) is clear, ramps up by rate +0x14 toward max
 * +0x20 (setting the flag once reached); if set, ramps down by rate +0x18
 * toward zero (clearing the flag once reached). Quantizes the final +0x10
 * value to the output byte (+0x3), with an explicit zero short-circuit when
 * it's at/below the +0x1C bound.
 */
void RumbleWaveformDecay(VibrationWaveformChannel *channel, f32 dt) {
    f32 newLevel;
    f32 value2;

    newLevel = channel->level - dt;
    channel->level = newLevel;
    if (newLevel <= 0.0f) {
        channel->flags.kind = 0;
        channel->value = 0.0f;
    } else if (channel->direction == 0) {
        channel->value = channel->rateUp * dt + channel->value;
        if (channel->value >= channel->max) {
            channel->direction = 1U;
            channel->value = channel->max;
        }
    } else {
        channel->value = channel->value - channel->rateDown * dt;
        if (channel->value <= 0.0f) {
            channel->direction = 0U;
            channel->value = 0.0f;
        }
    }
    value2 = channel->value;
    if (value2 <= channel->bound) {
        channel->output = 0;
        return;
    }
    channel->output = value2;
}

 /* 0.0f */

/**
 * @note Address: 0x8013F924
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Vibration-waveform table entry 3 of 4 (g_rumbleWaveformSteps[3]). Advances the
 * channel's own smoothed level (+0x4, rate +0x14) and a 2nd tracked
 * value (+0x10, rate +0x18, decreasing). Once +0x10 drops to/below
 * zero, clears the "active" bit; otherwise calls
 * `SinPoly(level)`, scales/clamps the result against the
 * min/max bounds (+0x1C/+0x20), and combines it with the +0x10 value
 * via a fixed 255.0f scale to produce the final quantized output byte
 * (+0x3). A finished waveform outputs 0.
 */
void RumbleWaveformSine(VibrationWaveformChannel *channel, f32 dt) {
    f32 result = 0.0f;

    channel->level += channel->rateUp * dt;
    channel->value = channel->value - channel->rateDown * dt;
    if (channel->value <= 0.0f) {
        channel->flags.kind = 0;
    } else {
        result = 0.5f * SinPoly(channel->level) + 0.5f;
        if (result < channel->bound) {
            result = 0.0f;
        } else if (result > channel->max) {
            result = channel->max;
        }
        result = 255.0f * (result * channel->value);
    }
    channel->output = result;
}

/**
 * @note Address: 0x8013F894
 * @note Size: 0x90
 * @note Match: 100%
 *
 * Per-frame "advance the vibration waveform" driver: for each of the 4
 * channels in `table` (game/InitRumbleChannelPattern.c's own array), if a
 * waveform is selected (+0x4 bits 1-7 non-zero), calls the matching table
 * entry with `(channel+4, dt)` - the channel struct's OWN +0x4 origin, one
 * word past the "flags" byte the index itself came from (`addi r3, r30, 0x4`
 * is computed unconditionally before the `beq` test).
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

/**
 * @note Address: 0x8013F7B8
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Starts or stops each pad's rumble motor to follow its channel: a channel
 * with a waveform whose output is nonzero starts the motor once (only while
 * the rumble option is enabled), and one with no waveform or a zero output
 * stops it. `vibration` (the save slot's vibration bit) is unused.
 */
void DriveRumbleMotor(PadRumbleTable *rumble, s32 vibration) {
    s32 i;
    s32 command;

    if (rumble != NULL) {
        i = 0;
        do {
            command = -1;
            if (rumble->channels[i].flags.kind) {
                if (rumble->channels[i].output != 0) {
                    if (!rumble->channels[i].flags.active) {
                        rumble->channels[i].flags.active = 1;
                        if (rumble->enabled != 0) {
                            command = 1;
                        }
                    }
                } else if (rumble->channels[i].flags.active) {
                    command = 0;
                    rumble->channels[i].flags.active = 0;
                }
            } else if (rumble->channels[i].flags.active) {
                command = 0;
                rumble->channels[i].flags.active = 0;
            }
            if (command >= 0) {
                PADControlMotor(i, command);
            }
            i++;
        } while (i < 4);
    }
}

/**
 * @note Address: 0x8013F764
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Starts channel `index` of the pad rumble table (g_padRumbleChannels; its
 * channels follow a 4-byte header) on waveform 1, inactive and ramping
 * up from `bound` at `rateUp` toward `max`, then down at `rateDown`.
 */
void InitRumbleChannelPattern(PadRumbleTable *table, s32 index, f32 rateUp, f32 rateDown, f32 max, f32 bound) {
    VibrationWaveformChannel *channel;

    if (table == NULL) {
        return;
    }
    channel = &table->channels[index];
    channel->flags.kind = 1;
    channel->flags.active = 0;
    channel->direction = 0;
    channel->rateUp = rateUp;
    channel->rateDown = rateDown;
    channel->max = max;
    channel->bound = bound;
    channel->value = bound;
    channel->output = 0;
}
