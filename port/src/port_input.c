/* Scripted input for unattended runs: with ?autopress=A in the page URL,
 * controller 1 is plugged in and A is pulsed every half second, which is
 * enough to walk the menus. ?autopressreads=N stops it after N pad reads
 * (60 a second), e.g. to idle on the title screen into attract mode. Wraps Aurora's PADRead (-Wl,--wrap=PADRead). */
#include <dolphin/pad.h>
#include <emscripten.h>
#include <string.h>

#include <SDL3/SDL_keyboard.h>

#include "port.h"

u32 __real_PADRead(PADStatus *status);

EM_JS(int, PortAutopressButtons, (void), {
    const want = new URLSearchParams(location.search).get('autopress');
    if (!want) {
        return 0;
    }
    const buttons = { A: 0x100, B: 0x200, X: 0x400, Y: 0x800, START: 0x1000 };
    let mask = 0;
    for (const name of want.toUpperCase().split(',')) {
        mask |= buttons[name] || 0;
    }
    return mask;
});

#define AUTOPRESS_PERIOD 30 /* reads between presses */
#define AUTOPRESS_HOLD 4    /* reads each press is held */

/* Keyboard play on controller 1, on top of any gamepad: arrows are the
 * control stick, IJKL the C stick, TFGH the d-pad, X/Space A, Z B, C X, V Y,
 * Enter START, Q/W the L/R triggers, E Z. */
static void ReadKeyboard(PADStatus *pad) {
    static const struct {
        SDL_Scancode key;
        u16 button;
    } kButtons[] = {
        {SDL_SCANCODE_X, PAD_BUTTON_A},      {SDL_SCANCODE_SPACE, PAD_BUTTON_A},
        {SDL_SCANCODE_Z, PAD_BUTTON_B},      {SDL_SCANCODE_C, PAD_BUTTON_X},
        {SDL_SCANCODE_V, PAD_BUTTON_Y},      {SDL_SCANCODE_RETURN, PAD_BUTTON_START},
        {SDL_SCANCODE_Q, PAD_TRIGGER_L},     {SDL_SCANCODE_W, PAD_TRIGGER_R},
        {SDL_SCANCODE_E, PAD_TRIGGER_Z},
        {SDL_SCANCODE_T, PAD_BUTTON_UP},     {SDL_SCANCODE_G, PAD_BUTTON_DOWN},
        {SDL_SCANCODE_F, PAD_BUTTON_LEFT},   {SDL_SCANCODE_H, PAD_BUTTON_RIGHT},
    };
    const bool *keys = SDL_GetKeyboardState(NULL);
    u16 buttons = 0;
    s32 stickX = 0;
    s32 stickY = 0;
    s32 substickX = 0;
    s32 substickY = 0;
    u32 i;

    if (keys == NULL) {
        return;
    }
    for (i = 0; i < sizeof(kButtons) / sizeof(kButtons[0]); i++) {
        if (keys[kButtons[i].key]) {
            buttons |= kButtons[i].button;
        }
    }
    stickX = (keys[SDL_SCANCODE_RIGHT] ? 100 : 0) - (keys[SDL_SCANCODE_LEFT] ? 100 : 0);
    stickY = (keys[SDL_SCANCODE_UP] ? 100 : 0) - (keys[SDL_SCANCODE_DOWN] ? 100 : 0);
    substickX = (keys[SDL_SCANCODE_L] ? 100 : 0) - (keys[SDL_SCANCODE_J] ? 100 : 0);
    substickY = (keys[SDL_SCANCODE_I] ? 100 : 0) - (keys[SDL_SCANCODE_K] ? 100 : 0);
    /* The keyboard is always plugged in, so with no gamepad on port 1 it is
     * an idle controller there, not a missing one. */
    if (pad->err == PAD_ERR_NO_CONTROLLER) {
        memset(pad, 0, sizeof(*pad));
    }
    pad->button |= buttons;
    if (buttons & PAD_TRIGGER_L) {
        pad->triggerLeft = 255;
    }
    if (buttons & PAD_TRIGGER_R) {
        pad->triggerRight = 255;
    }
    if (stickX != 0 || stickY != 0) {
        pad->stickX = (s8) stickX;
        pad->stickY = (s8) stickY;
    }
    if (substickX != 0 || substickY != 0) {
        pad->substickX = (s8) substickX;
        pad->substickY = (s8) substickY;
    }
}

u32 __wrap_PADRead(PADStatus *status) {
    static int sButtons = -1;
    static u32 sReads;
    static u32 sStopAfter;
    u32 result = __real_PADRead(status);

    ReadKeyboard(&status[0]);

    if (sButtons < 0) {
        sButtons = PortAutopressButtons();
        sStopAfter = (u32) PortQueryNumber("autopressreads", 0.0);
        if (sButtons != 0) {
            PortLog("autopress: buttons 0x%x", sButtons);
        }
    }
    if (sButtons != 0) {
        if (status[0].err == PAD_ERR_NO_CONTROLLER) {
            memset(&status[0], 0, sizeof(status[0]));
        }
        if (sReads % AUTOPRESS_PERIOD < AUTOPRESS_HOLD && (sStopAfter == 0 || sReads < sStopAfter)) {
            status[0].button |= sButtons;
        }
        sReads++;
    }
    return result;
}
