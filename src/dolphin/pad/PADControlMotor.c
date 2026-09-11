#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>

extern u32 EnabledBits;
extern u32 Spec;
extern u32 AnalogMode;
extern u8 GameChoice AT_ADDRESS(0x800030E3);

/**
 * @note Address: 0x800DEC34
 * @note Size: 0xB8
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), verbatim port confirmed
 * against pikmin2's own PADControlMotor (same SDK build, see this
 * project's own kero_pikmin2_sdk_match memory). Kero-specific: this
 * exact function is called via the PADStartMotor/PADStopMotorHard/
 * PADStopMotor macros (include/dolphin/pad.h).
 *
 * TRUE 100% via raw_bytes_match (m2c's own first-cut, unmodified, was
 * already correct - only needed real names for 3 previously-anonymous
 * globals: EnabledBits/Spec already existed as externs elsewhere in
 * this project's dolphin/pad cluster; AnalogMode (was lbl_8029BE94, an
 * unclaimed .sdata float this project hadn't named yet - real value
 * 0x300 matches pikmin2's own static initializer exactly) renamed via
 * symbols.txt).
 */
void PADControlMotor(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
        if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
            command = PAD_MOTOR_STOP;
        }
        if (GameChoice & 0x20) {
            command = PAD_MOTOR_STOP;
        }
        SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}
