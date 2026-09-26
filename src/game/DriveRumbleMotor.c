#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/DriveRumbleMotor.h"

void PADControlMotor(s32 chan, u32 command);

/**
 * @note Address: 0x8013F7B8
 * @note Size: 0xDC
 * @note Match: 84.73% (fuzzy)
 *
 * Per-frame pad-rumble motor driver: for each of the 4 channels in `a`
 * (game/InitRumbleChannelPattern.c's own array, entry size 0x24), reads the waveform-
 * index field at +0x4 bits 1-7; if a waveform is selected, checks the
 * "one-shot vs loop" flag at +0x7 - if set and the channel isn't
 * already active (+0x4 bit 0), activates it and (gated on `a`'s own
 * +0x0 word being non-zero - a master-enable check reusing element 0's
 * own flag word, not the current loop element) issues
 * `PADControlMotor(chan, PAD_MOTOR_RUMBLE)`; if already active,
 * deactivates and issues `PAD_MOTOR_STOP`. If no waveform is selected
 * but the channel's still marked active, also deactivates+stops. `b`
 * (2nd param) is loaded into a register at entry but never read again -
 * confirmed dead via disasm, not a bug. Called from
 * game/LevelStateUpdate.c/LevelStateUpdateAttractMode.c/
 * LevelStateUpdateStrokePlay.c with `a=g_padRumbleChannels`,
 * `b=(save-slot flags bit 2)` - very likely the GameSettings
 * "Vibration On/Off" toggle (see include/game/GameSettings.h's own
 * note), though `b` being unused here means the actual gating for that
 * toggle must live somewhere else (InitRumbleChannelPattern's own hardcoded
 * activation, or upstream of this function).
 *
 * NonMatching, 40 real diffs - the "TRUE 100%" claim here was never
 * actually rawdiff-verified and was false; corrected 2026-09-10, same
 * audit/false-claim class as InitRumbleChannelPattern.c's own comment. The field-
 * offset/argument analysis above (including the `M2C_FIELD(a, s32*, 0)`
 * master-enable read reusing the ORIGINAL array base) is still believed
 * correct; real residual not yet characterized.
 */
void DriveRumbleMotor(void *a, s32 b) {
    void *base = a;
    void *elem;
    s32 i;
    s32 command;
    u8 flags;

    if (base) {
        elem = base;
        i = 0;
        do {
            flags = M2C_FIELD(elem, u8 *, 4);
            command = -1;
            if ((flags >> 1U) & 0x7F) {
                if (M2C_FIELD(elem, u8 *, 7) != 0) {
                    if (!(flags & 1)) {
                        M2C_FIELD(elem, u8 *, 4) = (u8) (flags | 1);
                        if (M2C_FIELD(base, s32 *, 0) != 0) {
                            command = 1;
                        }
                    }
                } else if (flags & 1) {
                    command = 0;
                    M2C_FIELD(elem, u8 *, 4) = (u8) (flags & ~1);
                }
            } else if (flags & 1) {
                command = 0;
                M2C_FIELD(elem, u8 *, 4) = (u8) (flags & ~1);
            }
            if (command >= 0) {
                PADControlMotor(i, (u32) command);
            }
            i += 1;
            elem = (u8 *) elem + 0x24;
        } while (i < 4);
    }
}
