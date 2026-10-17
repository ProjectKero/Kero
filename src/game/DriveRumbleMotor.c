#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <stddef.h>

#include "game/VibrationWaveformChannel.h"
#include "game/DriveRumbleMotor.h"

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
