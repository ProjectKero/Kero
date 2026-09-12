#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>

extern u32 EnabledBits;
extern u32 Spec;
extern u32 AnalogMode;
extern u8 GameChoice AT_ADDRESS(0x800030E3);

/**
 * @note Address: 0x800DEB68
 * @note Size: 0xCC
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), confirmed against
 * pikmin2's own PADControlAllMotors (same SDK build, see this
 * project's own kero_pikmin2_sdk_match memory) - found by searching
 * this previously fully-unclaimed gap (bounded by the already-landed
 * dolphin/pad/Pad_4.c/dolphin/pad/PADControlMotor.c) for a real
 * frsqrte-free SDK match via disasm structure. Kero-specific: adds
 * the same `GameChoice & 0x20` override PADControlMotor.c's own
 * comment already documents (pikmin2's own real source doesn't have
 * this check in PADControlAllMotors, only in PADControlMotor - Kero's
 * retail SDK build applies it to both).
 */
void PADControlAllMotors(u32 *commandArray) {
    BOOL enabled;
    s32 chan;
    u32 command;
    BOOL commit;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    commit = FALSE;
    for (chan = 0; chan < SI_MAX_CHAN; chan++, commandArray++) {
        chanBit = PAD_CHAN0_BIT >> chan;
        if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
            command = *commandArray;
            if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
                command = PAD_MOTOR_STOP;
            }
            if (GameChoice & 0x20) {
                command = PAD_MOTOR_STOP;
            }
            SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
            commit = TRUE;
        }
    }
    if (commit) {
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}
