/* The SDK's PAD library for the Wii build: GameCube controllers, or a Wii
 * Remote (with a Classic Controller or Nunchuk) on a port with no GameCube
 * controller in it (wii_sys.c). The Wii Remote's HOME button goes back to
 * the Homebrew Channel. */
#include <dolphin/pad.h>

#include "wii_sys.h"

BOOL PADInit(void) { return TRUE; }

u32 PADRead(PADStatus *status) {
    u32 connected = 0;
    s32 chan;

    if (WiiHomePressed() || WiiPowerPressed()) {
        WiiSysExit();
    }
    WiiPadRead(status);
    for (chan = 0; chan < PAD_MAX_CONTROLLERS; chan++) {
        if (status[chan].err != PAD_ERR_NO_CONTROLLER) {
            connected |= PAD_CHAN0_BIT >> chan;
        }
    }
    return connected;
}

int PADReset(u32 mask) {
    WiiPadReset(mask);
    return TRUE;
}

void PADControlMotor(s32 chan, u32 command) { WiiPadMotor(chan, command); }

void PADControlAllMotors(const u32 *commandArray) {
    s32 chan;

    for (chan = 0; chan < PAD_MAX_CONTROLLERS; chan++) {
        WiiPadMotor(chan, commandArray[chan]);
    }
}
