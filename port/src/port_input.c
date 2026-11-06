/* Scripted input for unattended runs: with ?autopress=A in the page URL,
 * controller 1 is plugged in and A is pulsed every half second, which is
 * enough to walk the menus. Wraps Aurora's PADRead (-Wl,--wrap=PADRead). */
#include <dolphin/pad.h>
#include <emscripten.h>
#include <string.h>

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

u32 __wrap_PADRead(PADStatus *status) {
    static int sButtons = -1;
    static u32 sReads;
    u32 result = __real_PADRead(status);

    if (sButtons < 0) {
        sButtons = PortAutopressButtons();
        if (sButtons != 0) {
            PortLog("autopress: buttons 0x%x", sButtons);
        }
    }
    if (sButtons != 0) {
        if (status[0].err == PAD_ERR_NO_CONTROLLER) {
            memset(&status[0], 0, sizeof(status[0]));
        }
        if (sReads % AUTOPRESS_PERIOD < AUTOPRESS_HOLD) {
            status[0].button |= sButtons;
        }
        sReads++;
    }
    return result;
}
