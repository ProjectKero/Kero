/* The SDK's PAD library for the Wii build: GameCube controllers, or a Wii
 * Remote (with a Classic Controller or Nunchuk) on a port with no GameCube
 * controller in it (wii_sys.c). The Wii Remote's HOME button goes back to
 * the Homebrew Channel. */
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "port.h"
#include "wii_sys.h"

/* --- Scripted input ------------------------------------------------------------
 * For unattended test runs: input.txt in the game's folder plays presses on
 * controller 1, counted in pad reads (60 a second), so a run takes the same
 * path however fast it goes. Each line is `<read> <button>` for one press,
 * or `<first>-<last> <button>` for a press every half second between.
 * Buttons: A B X Y Z START UP DOWN LEFT RIGHT (the last four on the stick). */

#define SCRIPT_MAX 64
#define SCRIPT_HOLD 6
#define SCRIPT_PERIOD 30

typedef struct ScriptPress {
    u32 first;
    u32 last;
    char button[8];
} ScriptPress;

static ScriptPress sScript[SCRIPT_MAX];
static s32 sScriptCount = -1;
static u32 sReads;

static void LoadScript(void) {
    const char *folder = WiiSysAppFolder();
    char path[512];
    char line[64];
    FILE *file;

    sScriptCount = 0;
    if (folder == NULL) {
        return;
    }
    snprintf(path, sizeof(path), "%s/input.txt", folder);
    file = fopen(path, "r");
    if (file == NULL) {
        return;
    }
    while (sScriptCount < SCRIPT_MAX && fgets(line, sizeof(line), file) != NULL) {
        ScriptPress *press = &sScript[sScriptCount];
        unsigned int first;
        unsigned int last;

        if (sscanf(line, "%u-%u %7s", &first, &last, press->button) == 3 ||
            (sscanf(line, "%u %7s", &first, press->button) == 2 && (last = first, 1))) {
            press->first = first;
            press->last = last;
            sScriptCount++;
        }
    }
    fclose(file);
    PortLog("input: %d scripted presses", (int) sScriptCount);
}

static void PlayScript(PADStatus *pad) {
    s32 i;

    for (i = 0; i < sScriptCount; i++) {
        const ScriptPress *press = &sScript[i];
        const char *name = press->button;

        if (sReads < press->first || sReads > press->last + SCRIPT_HOLD ||
            (sReads - press->first) % SCRIPT_PERIOD >= SCRIPT_HOLD) {
            continue;
        }
        if (pad->err == PAD_ERR_NO_CONTROLLER) {
            memset(pad, 0, sizeof(*pad));
        }
        if (strcasecmp(name, "A") == 0) {
            pad->button |= PAD_BUTTON_A;
        } else if (strcasecmp(name, "B") == 0) {
            pad->button |= PAD_BUTTON_B;
        } else if (strcasecmp(name, "X") == 0) {
            pad->button |= PAD_BUTTON_X;
        } else if (strcasecmp(name, "Y") == 0) {
            pad->button |= PAD_BUTTON_Y;
        } else if (strcasecmp(name, "Z") == 0) {
            pad->button |= PAD_TRIGGER_Z;
        } else if (strcasecmp(name, "START") == 0) {
            pad->button |= PAD_BUTTON_START;
        } else if (strcasecmp(name, "UP") == 0) {
            pad->stickY = 100;
        } else if (strcasecmp(name, "DOWN") == 0) {
            pad->stickY = -100;
        } else if (strcasecmp(name, "LEFT") == 0) {
            pad->stickX = -100;
        } else if (strcasecmp(name, "RIGHT") == 0) {
            pad->stickX = 100;
        }
    }
}

BOOL PADInit(void) { return TRUE; }

u32 PADRead(PADStatus *status) {
    u32 connected = 0;
    s32 chan;

    if (WiiHomePressed() || WiiPowerPressed()) {
        WiiSysExit();
    }
    WiiPadRead(status);
    if (sScriptCount < 0) {
        LoadScript();
    }
    if (sScriptCount > 0) {
        PlayScript(&status[0]);
        sReads++;
    }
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
