#include <dolphin/types.h>
#include <string.h>
#include <dolphin/pad.h>
#include "game/InitPadRumbleChannelTable.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x8013FCA0
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zeroes a 0x250-byte buffer holding 4 "pad-rumble
 * channel" records (the same 0x24-byte-stride channel struct game/
 * InitSmoothedRumbleValue.c's own top comment documents - see also game/
 * InitRumbleChannelPattern.h's own `array base`/`channel index` writeup), seeding
 * each channel's own +0x0 "mode/slot" byte to its own index (0-3) - the
 * array itself starts 5 bytes into the buffer (buffer+5, +0x29, +0x4D,
 * +0x71). Returns the buffer (later cached by game/GameBoot.c's own
 * caller into `lbl_8029C068`, the array-base global every
 * InitRumbleChannelPattern/DriveRumbleMotor/fn_8013F894/fn_8013FC14/fn_8013FC1C call site
 * project-wide already uses). Also zeroes a local 4-word command buffer
 * and calls PADControlAllMotors(command) to stop all 4 controllers'
 * rumble motors - real boot-time pad-rumble subsystem init.
 */
void *InitPadRumbleChannelTable(void) {
    void *buf = GameHeapAlloc(0x250);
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
