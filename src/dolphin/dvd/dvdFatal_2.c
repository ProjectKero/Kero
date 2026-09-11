#include <dolphin/dvd/dvdstate.h>
#include <dolphin/os.h>
#include "dolphin/dvd/fn_800DB564.h"

/* real backing storage: game/OSInternalStateGap4a.c's own
 * `u8 lbl_8029C358[0x8]` (opaque byte blob there) - extern'd here with the
 * function-pointer type this file's call sites actually need, name-only
 * linkage (same pattern as OdemuExi2's DBGCallback). */
extern void (*lbl_8029C358)(void);

/* real ShowMessage equivalent, own file (dvdFatal.c) - NonMatching, real address only here */

/* SetDVDCallback (was DVDSetAutoFatalMessaging in tww's real dvdFatal.c):
 * TRUE 100% (raw_bytes_match confirmed) - its only external dependency,
 * lbl_8029C358 (FatalFunc), already has real backing storage in
 * game/OSInternalStateGap4a.c. */
BOOL SetDVDCallback(BOOL enable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = lbl_8029C358 != NULL ? TRUE : FALSE;
    lbl_8029C358 = enable ? fn_800DB564 : NULL;
    OSRestoreInterrupts(enabled);
    return prev;
}

/* Maybe__DVDPrintFatalMessage (was __DVDPrintFatalMessage in tww's real
 * dvdFatal.c): TRUE 100% (raw_bytes_match confirmed) - same
 * already-claimed lbl_8029C358 dependency as SetDVDCallback. */
void Maybe__DVDPrintFatalMessage(void) {
    if (lbl_8029C358) {
        lbl_8029C358();
    }
}
