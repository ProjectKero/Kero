#include <dolphin/types.h>
#include "game/fn_8005ADF4.h"
#include "game/fn_8006DE18.h"

extern TimedEventLog3C lbl_80263B28; /* real backing storage: game/DolphinRuntimeState.c's own `TimedEventLog3C lbl_80263B28` - see game/fn_8005ADB8.c. This is the append caller that file's own comment noted wasn't found yet. */

/**
 * @note Address: 0x8005ADF4
 * @note Size: 0x34
 *
 * First-time decompile of a previously fully-unclaimed gap. Thin
 * forwarder: passes `b`/`c` plus the fixed `lbl_80263B28` base pointer
 * and `a` straight through to fn_8006DE18 - the exact mirror of
 * game/fn_80060EC8.c's own identical forwarder for `g_timedEventLog`
 * (same real parameter order/signature shape, TRUE 100% there).
 */
void fn_8005ADF4(f32 a, s32 b, s32 c) {
    fn_8006DE18(&lbl_80263B28, b, c, a);
}
